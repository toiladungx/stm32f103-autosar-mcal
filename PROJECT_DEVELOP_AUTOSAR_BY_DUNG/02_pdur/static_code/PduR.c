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

    
}