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
    if((CanTp_Initialized != TRUE) || (CanTpTxInfoPtr == NULL) || (CanTpTxSduId > CANTP_NUM_TX_SDUS))
    {
        return E_NOT_OK;
    }

    CanTp_TxStateType* txPtr = &TxState[CanTpTxSduId];

    if(txPtr->State != CANTP_IDLE)
    {
        return E_NOT_OK;
    }

    // Lưu thông tin data cần gửi
    txPtr->TotalLength = CanTpTxInfoPtr->SduDataPtr;
    txPtr->SentLength = 0;
    txPtr->SN = 1;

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