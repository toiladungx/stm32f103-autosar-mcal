#include "Std_Types.h"
#include "ComStack_Types.h"

typedef struct
{
/* implementation-specific: trỏ đến bảng route COM→CanIf, CanIf→COM, v.v. */
    const void* ComTxRoutingTable;
    const void* CanIfRxRoutingTable;
    const void* LinIfRxRoutingTable;
    const void* CanIfTxConfRoutingTable;
    const void* CanIfTrigTxRoutingTable;
    uint32       ConfigId;   /* id duy nhất (Enable/DisableRouting dùng) */
}PduR_PBConfigType;

typedef uint16 PduR_PBConfigIdType;

typedef uint16 PduR_RoutingPathGroupIdType;

typedef enum {
    PDUR_UNINIT = 0,
    PDUR_ONLINE = 1
} PduR_StateType;

void PduR_Init(const PduR_PBConfigType* ConfigPtr);

//void PduR_GetVersionInfo(Std_VersionInfoType* versionInfo);

PduR_PBConfigIdType PduR_GetConfigurationId(void);

void PduR_EnableRouting(PduR_RoutingPathGroupIdType id);

void PduR_DisableRouting(PduR_RoutingPathGroupIdType id, boolean initialize);

Std_ReturnType PduR_ComTransmit(PduIdType ComTxPduId, const PduInfoType* PduInfoPtr);

void PduR_CanIfRxIndication(PduIdType CanIfRxPduId, const PduInfoType* PduInfoPtr);

void PduR_CanIfTxConfirmation(PduIdType CanIfTxPduId);

Std_ReturnType PduR_CanIfTriggerTransmit(PduIdType CanIfTxPduId, PduInfoType* PduInfoPtr);


