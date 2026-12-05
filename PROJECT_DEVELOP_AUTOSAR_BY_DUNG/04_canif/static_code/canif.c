#include "canif.h"
#include "can.h"
#include <stddef.h>



void CanIf_Init(void)
{
    CanIf_Initialized = TRUE;
}


Std_ReturnType CanIf_Transmit(PduIdType CanIfTxPduId, const PduInfoType* PduInfoPtr)
{
    if((CanIf_Initialized != TRUE) || (CanIfTxPduId > CANIF_NUM_TX_PDUS) || (PduInfoPtr == NULL))
    {
        return E_NOT_OK;
    }

    const CanIf_TxPduCfgType* txCfgPtr = NULL;
    
    for(uint16 i = 0; i < CANIF_NUM_TX_PDUS; i++)
    {
        if(CanIfTxPduId == CanIf_TxPduCfg[i].CanIfTxPduId)
        {
            txCfgPtr = &CanIf_TxPduCfg[i];
            break;
        }
    }

    if(txCfgPtr == NULL)
    {
        return E_NOT_OK;
    }

    if(PduInfoPtr->SduLength > txCfgPtr->DlcMax)
    {
        return E_NOT_OK;
    }

    // Đóng gói data sang chuẩn Can_PduType
    Can_PduType canFrame;
    canFrame.swPduHandle = CanIfTxPduId;                    // ID để callback ngược khi TX xong
    canFrame.id          = txCfgPtr->CanId;                 // CANID từ config
    canFrame.length      = (uint8)PduInfoPtr->SduLength;    // DLC
    canFrame.sdu         = (uint8*)PduInfoPtr->SduDataPtr;  // Payload

    // Đưa xuống CAN Driver
    if(Can_Write(txCfgPtr->Hth, &canFrame) == CAN_OK)
    {
        return E_OK;
    }   

    return E_NOT_OK;
}



void CanIf_TxConfirmation(PduIdType CanTxPduId)
{
    PduR_CanIfTxConfirmation(CanTxPduId);
}



Std_ReturnType CanIf_TriggerTransmit(PduIdType CanTxPduId, PduInfoType* PduInfoPtr)
{
    return PduR_CanIfTriggerTransmit(CanTxPduId, PduInfoPtr);
}



void CanIf_RxIndication(Can_IdType canId, const PduInfoType* PduInfoPtr)
{
    if((CanIf_Initialized != TRUE) || (PduInfoPtr == NULL) || (PduInfoPtr->SduDataPtr == NULL))
    {
        return E_NOT_OK;
    }

    
}

