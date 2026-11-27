#include "Std_Types.h"
#include "ComStack_Types.h"
#include "PduR.h"


// Com Tx Source Handles
#define PduRSrcPdu_EngineCmd_Tx        ((PduIdType)0u)
#define PduRSrcPdu_BrakeCmd_Tx         ((PduIdType)1u)
#define PduRSrcPdu_BodyCmd_Tx          ((PduIdType)2u)
#define PduRSrcPdu_LightCtrl_Tx        ((PduIdType)3u)
#define PduRSrcPdu_HVACCtrl_Tx         ((PduIdType)4u)
#define PduRSrcPdu_EngineStatus_Tx     ((PduIdType)5u)

// CanIf/LinIf Rx Source Handles
#define PduRSrcPdu_EngineCmd_Rx        ((PduIdType)0u)
#define PduRSrcPdu_EngineStatus_Rx     ((PduIdType)5u)
#define PduRSrcPdu_TempSensor_Rx       ((PduIdType)2u)
#define PduRSrcPdu_DiagRx              ((PduIdType)0u)



typedef enum {
    PDUR_DEST_CANIF = 0u,
    PDUR_DEST_LINIF = 1u,
    PDUR_DEST_CANTP = 2u,
    PDUR_DEST_DCM   = 3u
} PduR_DestModuleType;


typedef struct {
    PduIdType            SrcPduId;
    PduIdType            DstPduId;
    PduR_DestModuleType  DestModule;
}PduR_Route1to1Type;

typedef struct {
    PduIdType SrcPduId;
    PduIdType DstPduId;
} PduR_CallbackRouteType;
