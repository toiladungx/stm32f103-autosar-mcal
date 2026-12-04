#include <Std_Types.h>
#include "cantp.h"
#include <stddef.h>
#include <string.h>

boolean CanTp_Initialized = FALSE;
CanTp_TxStateType TxState[CANTP_NUM_TX_SDUS];
CanTp_RxStateType RxState;


Std_ReturnType CanTp_Transmit(PduIdType CanTpTxSduId, const PduInfoType* CanTpTxInfoPtr)
{
    if((CanTp_Initialized != TRUE) || (CanTpTxSduId > CANTP_NUM_TX_SDUS) || CanTpTxInfoPtr == NULL)
    {
        return E_NOT_OK;
    }

    CanTp_TxStateType* txPtr = &TxState[CanTpTxSduId];

    if(txPtr->State == CANTP_IDLE)
    {
        return;
    }

    txPtr->TotalLength = CanTpTxInfoPtr->SduLength;
    txPtr->SentLength  = 0;
    txPtr->SN          = 1;

    if(txPtr->TotalLength <= CANTP_MAX_BUFFER_SIZE)
    {
        memcpy(txPtr->TxBuffer, CanTpTxInfoPtr->SduDataPtr, txPtr->TotalLength);
    }else{
        return;
    }

    //Gửi data xuống CanIf
    PduInfoType CanIfTxInfo;
    uint8 canPayload[8];
    CanIfTxInfo.SduDataPtr = canPayload;

    if(txPtr->TotalLength <= 7) // Gửi SF
    {
        // [byte0 = pci+len] [byte1 = data1] ...
        canPayload[0] = (uint8)(0x00 | (txPtr->TotalLength));
        memcpy(&canPayload[1], txPtr->TxBuffer, txPtr->TotalLength);
        CanIfTxInfo.SduLength = 1 + txPtr->TotalLength;

    }
    else // Gửi FF
    {

    }


}