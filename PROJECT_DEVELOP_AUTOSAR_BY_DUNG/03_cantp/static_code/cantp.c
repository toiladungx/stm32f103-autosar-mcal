#include "cantp.h"
#include <stddef.h>
#include <string.h>

CanTp_TxStateType TxState[CANTP_NUM_TX_SDUS];
CanTp_RxStateType RxState;

boolean CanTp_Initialized = FALSE;

void CanTp_Init(void)
{
    for(uint16 i = 0; i < CANTP_NUM_TX_SDUS; i++)
    {
        TxState[i].State = CANTP_IDLE;
        TxState[i].SduId = i;
        TxState[i].Timer_N_Bs = 0;
        TxState[i].Timer_N_Cs = 0;
    }

    RxState.State = CANTP_IDLE;

    CanTp_Initialized = TRUE;
}



Std_ReturnType CanTp_Transmit(PduIdType CanTpTxSduId, const PduInfoType* CanTpTxInfoPtr)
{
    if((CanTp_Initialized != TRUE) || (CanTpTxInfoPtr == NULL) || (CanTpTxSduId >= CANTP_NUM_TX_SDUS))
    {
        return E_NOT_OK;
    }

    CanTp_TxStateType* txPtr = &TxState[CanTpTxSduId];

    if(txPtr->State != CANTP_IDLE)
    {
        return E_NOT_OK;
    }

    // Lưu thông tin data cần gửi
    txPtr->TotalLength = CanTpTxInfoPtr->SduLength;
    txPtr->SentLength = 0;
    txPtr->SN = 1; //khởi tạo số SN cho gói tin tiếp theo

    // Copy data vào buffer
    if(txPtr->TotalLength <= CANTP_MAX_BUFFER_SIZE)
    {
        memcpy(txPtr->TxBuffer, CanTpTxInfoPtr->SduDataPtr, txPtr->TotalLength);
    }else{
        return E_NOT_OK;
    }

    //Chuẩn bị gửi xuống canif
    PduInfoType CanIfTxInfo;
    uint8 canPayload[8];
    CanIfTxInfo.SduDataPtr = canPayload;

    if(txPtr->TotalLength <= 7)
    {
        // Single Frame (SF): [PCI + Length] [data1] ... [dataN]

        // byte 0 = pci + length
        canPayload[0] = (uint8)(0x00 | txPtr->TotalLength);

        // copy data vào 7 byte tiếp theo
        memcpy(&canPayload[1], txPtr->TxBuffer, txPtr->TotalLength);

        // độ dài frame = byte0 + data
        CanIfTxInfo.SduLength = 1 + txPtr->TotalLength;

        // gửi frame xuống canif
        CanIf_Transmit(CanTp_TxSduCfg[CanTpTxSduId].CanIfTxPduId, &CanIfTxInfo);
        
        // báo lên tầng trên (pdur) đã gửi thành công
        PduR_CanTpTxConfirmation(CanTp_TxSduCfg[CanTpTxSduId].PduRTxSduId, NTFRSLT_OK);

        txPtr->State = CANTP_IDLE;
    }
    else //Dữ liệu > 7 byte
    {
        // First Frame(FF): [pci + length_msb] [length_lsb] [data1] ... [dataN]

        // byte 0 = pci + length_msb
        canPayload[0] = (uint8)(0x10 | ((txPtr->TotalLength >> 8) & 0x0F));
        
        //byte 1 = length_lsb
        canPayload[1] = (uint8)(txPtr->TotalLength & 0xFF);

        // copy data 6 byte data tiếp theo
        memcpy(&canPayload[2], txPtr->TxBuffer, 6);

        CanIfTxInfo.SduLength = 8;
        txPtr->SentLength = 6;
        txPtr->State = CANTP_TX_WAIT_FC; //đợi flow control từ node nhận
        txPtr->Timer_N_Bs = CanTp_TxSduCfg[CanTpTxSduId].N_Bs; //thgian tối đa đợi FC
        
        // gửi FF xuống canif
        CanIf_Transmit(CanTp_TxSduCfg[CanTpTxSduId].CanIfTxPduId, &CanIfTxInfo);
    }
    return E_OK;
}



void CanTp_RxIndication(PduIdType CanTpRxPduId, const PduInfoType* CanTpRxPduPtr)
{   
    (void)CanTpRxPduId;

    //1. Kiểm tra thông số đầu vào
    if((CanTp_Initialized == FALSE) || (CanTpRxPduPtr == NULL) || (CanTpRxPduPtr->SduLength == 0) || (CanTpRxPduPtr->MetaDataPtr == NULL))
    {
        return;
    }

    //2. Lấy loại frame từ 4 bit cao của Byte 0 (PCI Type)
    uint8 pciType = (CanTpRxPduPtr->SduDataPtr[0] & 0xF0) >> 4;
    
    switch(pciType)
    {
        case 0x00u: //SF: Msg < 7 bytes
        {
            uint8 sfLen = CanTpRxPduPtr->SduDataPtr[0] & 0x0F;
            
            if((sfLen == 0) || (sfLen > 7) || ((uint16)(sfLen+1) > CanTpRxPduPtr->SduLength))
            {
                return;
            }

            PduLengthType bufferSize = 0;
            PduInfoType rxDataInfo;
            rxDataInfo.SduDataPtr = (uint8*)(&CanTpRxPduPtr->SduDataPtr[1]);
            rxDataInfo.SduLength = sfLen;

            // Báo tầng trên (PduR) bắt đầu nhận -> copy data -> báo hoàn tất
            PduR_CanTpStartOfReception(CanTp_RxSduCfg[0].PduRRxSduId, NULL, sfLen, &bufferSize);
            PduR_CanTpCopyRxData(CanTp_RxSduCfg[0].PduRRxSduId, &rxDataInfo, &bufferSize);
            PduR_CanTpRxIndication(CanTp_RxSduCfg[0].PduRRxSduId, NTFRSLT_OK);
            break;
        }

        case 0x01u: //FF: mở đầu msg > 7 bytes
        {
            if(CanTpRxPduPtr->SduLength < 8)
            {
                return;
            }

            // Xử lý 12 bit của byte0-1 (trừ đi 4 bit pci đầu)
            uint16 lenMSB = (uint16)(CanTpRxPduPtr->SduDataPtr[0] & 0x0F);
            uint16 lenLSB = (uint16)(CanTpRxPduPtr->SduDataPtr[1]);
            uint16 totalLen = (lenMSB << 8) | lenLSB;

            if(totalLen <= 7)
            {
                return;    
            }

            //Cập nhật trạng thái kênh RX
            RxState.State = CANTP_RX_WAIT_CF;
            RxState.TotalLength = totalLen;
            RxState.ReceivedLength = 6;
            RxState.SN = 1; 

            //Báo PduR bắt đầu phiên nhận và đẩy 6 bytes data đầu tiên lên
            PduLengthType bufferSize = 0;
            PduInfoType rxDataInfo;
            rxDataInfo.SduDataPtr = (uint8*)(&CanTpRxPduPtr->SduDataPtr[2]);
            rxDataInfo.SduLength = 6;

            PduR_CanTpStartOfReception(CanTp_RxSduCfg[0].PduRRxSduId, NULL, totalLen, &bufferSize);
            PduR_CanTpCopyRxData(CanTp_RxSduCfg[0].PduRRxSduId, &rxDataInfo, &bufferSize);

            //Đóng gói và gửi ngược Flow Control (FC) cho node gửi
            PduInfoType fcDataInfo;
            uint8 fcPayload[3];
            fcPayload[0] = 0x30;        //pci = 0x3 (FC), FS = 0x0 (CTS - Continue to Send)
            fcPayload[1] = CanTp_RxSduCfg[0].BlockSize;
            fcPayload[2] = CanTp_RxSduCfg[0].STmin;

            fcDataInfo.SduDataPtr = fcPayload;
            fcDataInfo.SduLength = 3;

            CanIf_Transmit(CanTp_RxSduCfg[0].CanIfTxFcPduId, &fcDataInfo);
            break;
        }

        case 0x02u: //CF: các gói data nối tiếp
        {
            if(RxState.State != CANTP_RX_WAIT_CF)
            {
                return;
            }

            //Kiểm tra SN có đúng thứ tự?
            uint8 rxSN = CanTpRxPduPtr->SduDataPtr[0] & 0x0F;
            if(rxSN != RxState.SN)
            {
                //Sai SN -> hủy phiên và báo lỗi lên PduR
                RxState.State = CANTP_IDLE;
                PduR_CanTpRxIndication(CanTp_RxSduCfg[0].PduRRxSduId, NTFRSLT_E_WRONG_SN);
                return;
            }

            RxState.SN++;
            if(RxState.SN > 15) //Xoay vòng 0 -> 15 -> 0
            {
                RxState.SN = 0;
            }

            //Tính số byte data hợp lệ trong CF này
            uint16 copyLen = CanTpRxPduPtr->SduLength - 1;
            uint32 remainRx = RxState.TotalLength - RxState.ReceivedLength;
            if(copyLen > remainRx)
            {
                copyLen = (uint16)remainRx;
            }

            //Đẩy data vừa nhận lên PduR
            PduLengthType bufferSize = 0;
            PduInfoType rxDataInfo;
            rxDataInfo.SduDataPtr = (uint8*)&CanTpRxPduPtr->SduDataPtr[1];
            rxDataInfo.SduLength = copyLen;

            PduR_CanTpCopyRxData(CanTp_RxSduCfg[0].PduRRxSduId, &rxDataInfo, &bufferSize);
            RxState.ReceivedLength += copyLen;

            //Kiểm tra đã ghép toàn bộ msg chưa
            if(RxState.ReceivedLength >= RxState.TotalLength)
            {
                RxState.State = CANTP_IDLE;
                PduR_CanTpRxIndication(CanTp_RxSduCfg[0].PduRRxSduId, NTFRSLT_OK);
            }
            break;
        }

        case 0x03u: //FC: phản hồi flow control cho bên TX
        {
            CanTp_TxStateType* txPtr = &TxState[0];

            if(txPtr->State == CANTP_TX_WAIT_FC)
            {
                uint8 flowStatus = CanTpRxPduPtr->SduDataPtr[0] & 0x0F;

                if(flowStatus == 0x00) //CTS
                {
                    txPtr->BlockSize = CanTpRxPduPtr->SduDataPtr[1];
                    txPtr->STmin = CanTpRxPduPtr->SduDataPtr[2];

                    //Chuyển sang trạng thái ss gửi CF để CanTp_MainFunction xử lý
                    txPtr->State = CANTP_TX_SEND_CF;
                }
                else if(flowStatus == 0x01) //WAIT: Bên nhận đang bận, nạp lại timer đợi FC tiếp
                {
                    txPtr->Timer_N_Bs = CanTp_TxSduCfg[0].N_Bs;   
                }
                else //OVFLW (0x02) hoặc mã không hợp lệ -> Hủy phiên truyền
                {
                    txPtr->State = CANTP_IDLE;
                    PduR_CanTpTxConfirmation(CanTp_TxSduCfg[0].PduRTxSduId, NTFRSLT_E_NO_BUFFER);
                }
            }
            break;
        }

        default:
        {
            break;
        }
    }
}



void CanTp_TxConfirmation(PduIdType CanTpTxPduId)
{
    (void)CanTpTxPduId;
    
    if(CanTp_Initialized != TRUE)
    {
        return;
    }

    CanTp_TxStateType* txPtr = &TxState[0];

    if(txPtr->State == CANTP_TX_WAIT_CF_CONF)
    {
        if(txPtr->SentLength < txPtr->TotalLength)
        {
            //Vẫn còn data -> chuyển trạng thái để MainFunction gửi CF tiếp theo
            txPtr->Timer_N_Cs = CanTp_TxSduCfg[0].N_Cs;
            txPtr->State = CANTP_TX_SEND_CF;
        }
        else
        {
            //Đã gửi xong CF cuối cùng -> hoàn tất phiên
            txPtr->Timer_N_Cs = 0;
            txPtr->State = CANTP_IDLE;
            PduR_CanTpTxConfirmation(CanTp_TxSduCfg[0].PduRTxSduId, NTFRSLT_OK);
        }
    }
}



void CanTp_MainFunction(void)
{
    CanTp_TxStateType* TxPtr = &TxState[0];

    if(TxPtr->State == CANTP_TX_SEND_CF)
    {
        PduInfoType CanIfTxInfo;
        uint8 canPayLoad[8];
        CanIfTxInfo.SduDataPtr = canPayLoad;

        canPayLoad[0] = (uint8)(0x20 | (TxPtr->SN & 0x0F));

        uint32 remainData = (TxPtr->TotalLength) - (TxPtr->SentLength);
        uint8 length = 0;
        
        if(remainData > 7)
        {
            length = 7;
        }else{
            length = (uint8)remainData;
        }

        memcpy(&canPayLoad[1], &TxPtr->TxBuffer[TxPtr->SentLength], length);
        CanIfTxInfo.SduLength = 1 + length;

        TxPtr->SentLength = TxPtr->SentLength + length;
        TxPtr->SN++;

        TxPtr->State = CANTP_TX_WAIT_CF_CONF;
        CanIf_Transmit(CanTp_TxSduCfg[0].CanIfTxPduId, &CanIfTxInfo);

        if(TxPtr->SentLength >= TxPtr->TotalLength)
        {
            // Báo kết quả lên tầng PduR đã gửi thành công
            PduR_CanTpTxConfirmation(CanTp_TxSduCfg[0].PduRTxSduId, NTFRSLT_OK);
        }
    }
}
