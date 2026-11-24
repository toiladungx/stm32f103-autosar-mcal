#include "Std_Types.h"
#include "ComStack_Types.h"
#include "com.h"
#include "PduR.h"
#include <stddef.h>

uint8 Com_TxPduBuf[COM_NUM_IPDUS][COM_PDU_LENGTH];
uint8 Com_RxPduBuf[COM_NUM_IPDUS][COM_PDU_LENGTH];

Std_ReturnType Com_SendSignal(Com_SignalIdType SignalId, const void* SignalDataPtr)
{

    const Com_SignalConfigType * signalConfigPtr = NULL;
    const Com_IPduConfigType * pduConfigPtr = NULL;
    uint8 pduIndex = 0;
    uint16 byteIndex = 0;
    uint8 bitOffset = 0;

    if(SignalId >= (Com_SignalIdType)COM_NUM_SIGNALS)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }

    if(SignalDataPtr == NULL)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }
 

    for(uint8 signalIdx = 0; signalIdx < COM_NUM_SIGNALS; signalIdx++)
    {
        if(SignalId == signalList[signalIdx].signalId)
        {
            signalConfigPtr = &signalList[signalIdx];
            break;
        }
    }

    if(signalConfigPtr == NULL)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }

    for(uint8 ipduIdx = 0; ipduIdx < COM_NUM_IPDUS; ipduIdx++)
    {
        if(signalConfigPtr->pduId == IPduList[ipduIdx].pduId)
        {
            pduConfigPtr = &IPduList[ipduIdx];
            pduIndex = ipduIdx;
            break;
        }
    }

    if(pduConfigPtr == NULL)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }

    if(pduConfigPtr->pduDirection != COM_PDU_DIR_SEND)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }

    byteIndex = signalConfigPtr->bitPosition / 8;
    bitOffset = signalConfigPtr->bitPosition % 8;
    
    switch(signalConfigPtr->bitSize)
    {
        case 1u:
            boolean value1 = *(boolean*)SignalDataPtr;
            uint8 mask1 = (uint8)(1 << bitOffset);
            if(value1 == 1)
            {
                Com_TxPduBuf[pduIndex][byteIndex] |= mask1;
            }else{
                Com_TxPduBuf[pduIndex][byteIndex] &= ~mask1;
            }
            break;

        case 4u:
            uint8 value4 = *(uint8*)SignalDataPtr;
            if(value4 > 0x0F)
            {
                return COM_SERVICE_NOT_AVAILABLE;
            }
            uint8 mask4 = (uint8)(0x0F << bitOffset);
            uint8 clearedBuf = (uint8)(Com_TxPduBuf[pduIndex][byteIndex] & (uint8)~(mask4));
            uint8 shiftedVal = (uint8)(value4 << bitOffset);
            Com_TxPduBuf[pduIndex][byteIndex] = (uint8)(clearedBuf | shiftedVal);
            break;

        case 8u:
            uint8 value8 = *(uint8*)SignalDataPtr;
            Com_TxPduBuf[pduIndex][byteIndex] = value8;
            break;

        case 16u:
            uint16 value16 = *(uint16*)SignalDataPtr;
            uint8 lowByte = (value16 & 0x00FF);
            uint8 highByte = ((value16 >> 8) & 0x00FF);
            Com_TxPduBuf[pduIndex][byteIndex] = lowByte;
            Com_TxPduBuf[pduIndex][byteIndex + 1] = highByte;
            break;

        default:
            return COM_SERVICE_NOT_AVAILABLE;
    }

    return E_OK;
}



Std_ReturnType Com_TriggerIPDUSend (PduIdType PduId)
{
    const Com_IPduConfigType * pduCfgPtr = NULL;
    uint8 pduIndex = 0;

    if(PduId >= COM_NUM_IPDUS)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }

    for(uint8 i = 0; i < COM_NUM_IPDUS; i++)
    {
        if(PduId == IPduList[i].pduId)
        {
            pduCfgPtr = &IPduList[i];
            pduIndex = i;
            break;
        }
    }

    if(pduCfgPtr == NULL)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }
    
    if(pduCfgPtr->pduDirection != COM_PDU_DIR_SEND)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }

    PduInfoType PduInfo;
    PduInfo.SduDataPtr = Com_TxPduBuf[pduIndex];
    PduInfo.SduLength = pduCfgPtr->pduLength;

    return PduR_ComTransmit(PduId, &PduInfo);
}


Std_ReturnType Com_ReceiveSignal(Com_SignalIdType SignalId, void* SignalDataPtr)
{
    const Com_SignalConfigType * signalCfgPtr = NULL;
    const Com_IPduConfigType * ipduCfgPtr = NULL;
    uint8 pduIndex = 0;
    uint16 byteIndex = 0;
    uint8 bitOffset = 0;

    if(SignalId >= COM_NUM_SIGNALS)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }
    if(SignalDataPtr == NULL)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }

    for(uint8 i = 0; i < COM_NUM_SIGNALS; i++)
    {
        if(SignalId == signalList[i].signalId)
        {
            signalCfgPtr = &signalList[i];
            break;
        }
    }

    if(signalCfgPtr == NULL)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }

    for(uint8 j = 0; j < COM_NUM_IPDUS; j++)
    {
        if(signalCfgPtr->pduId == IPduList[j].pduId)
        {
            ipduCfgPtr = &IPduList[j];
            pduIndex = j;
            break;
        }
    }

    if(ipduCfgPtr == NULL)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }

    if(ipduCfgPtr->pduDirection != COM_PDU_DIR_RECEIVE)
    {
        return COM_SERVICE_NOT_AVAILABLE;
    }

    byteIndex = (uint16)(signalCfgPtr->bitPosition / 8);
    bitOffset = (uint16)(signalCfgPtr->bitPosition % 8);
    
    switch(signalCfgPtr->bitSize)
    {
        case 1u:
            uint8 value1 = Com_RxPduBuf[pduIndex][byteIndex];
            value1 = (uint8)(value1 >> bitOffset); //dịch về bit 0
            value1 = (uint8)(value1 & 0x01);
            if(value1 == 1)
            {
                *(boolean*)SignalDataPtr = TRUE;
            }else{
                *(boolean*)SignalDataPtr = FALSE;
            }
            break;

        case 4u:
            uint8 value4 = Com_RxPduBuf[pduIndex][byteIndex];
            value4 = (uint8)(value4 >> bitOffset);
            value4 = (uint8)(value4 & 0x0F);
            *(uint8*)SignalDataPtr = value4;
            break;

        case 8u:
            uint8 value8 = Com_RxPduBuf[pduIndex][byteIndex];
            *(uint8*)SignalDataPtr = value8;
            break;

        case 16u:
            uint8 lowByte = Com_RxPduBuf[pduIndex][byteIndex];
            uint8 highByte = Com_RxPduBuf[pduIndex][byteIndex + 1];
            uint16 value16 = (uint16)(((uint16)highByte << 8) | lowByte);
            *(uint16*)SignalDataPtr = value16;
            break;
            
        default:
            return COM_SERVICE_NOT_AVAILABLE;
    }

    return E_OK;
}