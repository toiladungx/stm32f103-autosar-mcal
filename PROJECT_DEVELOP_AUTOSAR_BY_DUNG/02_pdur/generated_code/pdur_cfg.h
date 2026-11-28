#include "Std_Types.h"
#include "ComStack_Types.h"
#include "PduR.h"

/* ===== Số lượng routes ===== */
#define PDUR_NUM_COM_TX_ROUTES          (6u)
#define PDUR_NUM_CANIF_RX_ROUTES        (2u)
#define PDUR_NUM_CANIF_TXCONF_ROUTES    (4u)
#define PDUR_NUM_CANIF_TRIGTX_ROUTES    (4u)
#define PDUR_NUM_LINIF_TXCONF_ROUTES    (2u)
#define PDUR_NUM_LINIF_TRIGTX_ROUTES    (2u)
#define PDUR_NUM_LINIF_RX_ROUTES        (1u)
#define PDUR_NUM_DCM_ROUTES             (0u)


typedef enum
{
    PDUR_DEST_CANIF = 0u,
    PDUR_DEST_LINIF = 1u,
    PDUR_DEST_CANTP = 2u,
    PDUR_DEST_DCM   = 3u
}PduR_DestModuleType;


typedef struct
{
    PduIdType            SrcPduId;
    PduIdType            DstPduId;
    PduR_DestModuleType  DestModule;
}PduR_Route1to1Type;

// CANIF callback routes (luôn lên COM nên không cần DestModule)
typedef struct
{
    PduIdType SrcPduId;
    PduIdType DstPduId;
}PduR_CallbackRouteType;


/* ===== Route Tables (extern) ===== */
extern const PduR_Route1to1Type PduR_ComTxRoutes[PDUR_NUM_COM_TX_ROUTES];

#if PDUR_NUM_CANIF_RX_ROUTES > 0
extern const PduR_CallbackRouteType PduR_CanIfRxRoutes[PDUR_NUM_CANIF_RX_ROUTES];
#endif

#if PDUR_NUM_LINIF_RX_ROUTES > 0
extern const PduR_CallbackRouteType PduR_LinIfRxRoutes[PDUR_NUM_LINIF_RX_ROUTES];
#endif

extern const PduR_CallbackRouteType PduR_CanIfTxConfRoutes[PDUR_NUM_CANIF_TXCONF_ROUTES];
extern const PduR_CallbackRouteType PduR_CanIfTrigTxRoutes[PDUR_NUM_CANIF_TRIGTX_ROUTES];
extern const PduR_CallbackRouteType PduR_LinIfTxConfRoutes[PDUR_NUM_LINIF_TXCONF_ROUTES];
extern const PduR_CallbackRouteType PduR_LinIfTrigTxRoutes[PDUR_NUM_LINIF_TRIGTX_ROUTES];

extern const PduR_PBConfigType PduR_ConfigPB;
