#include "com.h"
#include "PduR.h"
#include "PduR_Cfg.h"
#include <stddef.h>

PduR_PBConfigType* PduR_ConfigPtr = NULL;
PduR_StateType PduR_State = PDUR_UNINIT;
boolean PduR_RoutingEnabled = FALSE;

void PduR_Init(const PduR_PBConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL)
    {
        PduR_State = PDUR_UNINIT;
        PduR_ConfigPtr = NULL;
    }
    else
    {
        PduR_ConfigPtr = ConfigPtr;
        PduR_State = PDUR_ONLINE;
    }
}

PduR_PBConfigIdType PduR_GetConfigurationId(void)
{
    PduR_PBConfigIdType configId = 0u;

    if((PduR_State == PDUR_ONLINE) && (PduR_ConfigPtr != NULL))
    {
        configId = PduR_ConfigPtr->ConfigId;
    }
    else
    {
        configId = 0u;
    }
    return configId;
}

Std_ReturnType PduR_ComTransmit(PduIdType ComTxPduId, const PduInfoType* PduInfoPtr)
{

    if(PduR_State == PDUR_UNINIT)
    {
        return E_NOT_OK;
    }
    if((PduInfoPtr == NULL) || (PduInfoPtr->SduDataPtr == NULL))
    {
        return E_NOT_OK;
    }
    if(PduR_RoutingEnabled != TRUE)
    {
        return E_NOT_OK;
    }


    int32 idx = -1;
    const PduR_Route1to1Type *pdurDataPtr = NULL;
    pdurDataPtr = (const PduR_Route1to1Type *)PduR_ConfigPtr->ComTxRoutingTable;


    for(uint16 i = 0; i < PDUR_NUM_COM_TX_ROUTES; i++)
    {
        if(ComTxPduId == pdurDataPtr[i].SrcPduId)
        {
            idx = (int32)i;
            break;
        }
    }

    if (idx < 0)
    {
        return E_NOT_OK;
    }

    PduIdType dstPduId = pdurDataPtr[idx].DstPduId;
    PduR_DestModuleType destModule = pdurDataPtr[idx].DestModule;

    switch(destModule)
    {
        case PDUR_DEST_CANIF:
            return CanIf_Transmit(dstPduId, PduInfoPtr);

        case PDUR_DEST_LINIF:
            return LinIf_Transmit(dstPduId, PduInfoPtr);

        case PDUR_DEST_CANTP:
            return CanTp_Transmit(dstPduId, PduInfoPtr);

        default:
            return E_NOT_OK;
    }
}


void PduR_CanIfRxIndication(PduIdType CanIfRxPduId, const PduInfoType* PduInfoPtr)
{
    int32 idx = -1;
    const PduR_CallbackRouteType *pdurDataPtr = NULL;
    pdurDataPtr = (const PduR_CallbackRouteType *)PduR_ConfigPtr->CanIfRxRoutingTable;

    for(uint16 i = 0; i < PDUR_NUM_CANIF_RX_ROUTES; i++)
    {
        if(CanIfRxPduId == pdurDataPtr[i].SrcPduId)
        {
            idx = (int32)i;
            break;
        }
    }

    if(idx >= 0)
    {
        ComRxIndication(pdurDataPtr[idx].DstPduId, PduInfoPtr);
    }else{
        return;
    }
}


void PduR_CanIfTxConfirmation(PduIdType CanIfTxPduId)
{
    int32 idx = -1;
    const PduR_CallbackRouteType *pdurDataPtr = NULL;

    // // Demo có CanTP
    // if((CanIfTxPduId == 3) || (CanIfTxPduId == 4))
    // {
    //     //Xử lý CanTP
    //     return;
    // }

    pdurDataPtr = (const PduR_CallbackRouteType*)PduR_ConfigPtr->CanIfTxConfRoutingTable;

    for(uint16 i = 0; i < PDUR_NUM_CANIF_TXCONF_ROUTES; i++)
    {
        if(CanIfTxPduId == pdurDataPtr[i].SrcPduId)
        {
            idx = (int32)i;
            break;
        }
    }

    // Nếu tìm thấy thì báo xác nhận lên tầng COM
    if(idx >= 0)
    {
        Com_TxConfirmation(PduR_CanIfTxConfRoutes[idx].DstPduId);
    }
}


Std_ReturnType PduR_CanIfTriggerTransmit(PduIdType CanIfTxPduId, PduInfoType* PduInfoPtr)
{
    if((PduInfoPtr == NULL) || (PduInfoPtr->SduDataPtr = NULL))
    {
        return;
    }

    int32 idx = -1;
    const PduR_CallbackRouteType *pdurDataPtr = NULL;
    pdurDataPtr = (const PduR_CallbackRouteType*)PduR_ConfigPtr->CanIfTrigTxRoutingTable;

    for(int16 i = 0; i < PDUR_NUM_CANIF_TRIGTX_ROUTES; i++)
    {
        if(CanIfTxPduId == pdurDataPtr[i].SrcPduId)
        {
            idx = (int32)i;
            break;
        }
    }

    // Nếu tìm thấy tuyến hợp lệ thì gọi xuống tầng COM để lấy dữ liệu
    if(idx >= 0)
    {
        Com_TriggerTransmit(PduR_CanIfTrigTxRoutes[idx].DstPduId, PduInfoPtr);
    }
}

