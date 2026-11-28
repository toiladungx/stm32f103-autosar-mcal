#include "pdur_cfg.h"
#include "com_cfg.h"
#include "canif_cfg.h"

/* ===== LinIf PDU IDs (phía LinIf) ===== */
enum {
    LinIfConf_Pdu_LightCtrl = 0u,
    LinIfConf_Pdu_HVACCtrl  = 1u,
    LinIfConf_Pdu_TempSensor = 2u
};

/* ===== COM TX Routes: COM → CanIf hoặc LinIf ===== */
const PduR_Route1to1Type PduR_ComTxRoutes[PDUR_NUM_COM_TX_ROUTES] = {
    /* CAN routes */
    { Com_IPdu_EngineCmd,  CanIfConf_Pdu_EngineCmd, PDUR_DEST_CANIF },
    { Com_IPdu_BrakeCmd,   CanIfConf_Pdu_BrakeCmd,  PDUR_DEST_CANIF },
    { Com_IPdu_BodyCmd,    CanIfConf_Pdu_BodyCmd,   PDUR_DEST_CANIF },
    /* LIN routes */
    { Com_IPdu_LightCtrl,  LinIfConf_Pdu_LightCtrl, PDUR_DEST_LINIF },
    { Com_IPdu_HVACCtrl,   LinIfConf_Pdu_HVACCtrl,  PDUR_DEST_LINIF },
    /* New: EngineStatus TX route */
    { Com_IPdu_EngineStatus, CanIfConf_Pdu_EngineStatus, PDUR_DEST_CANIF }
};

/* ===== CanIf → COM RX Routes: CanIf → COM ===== */
const PduR_CallbackRouteType PduR_CanIfRxRoutes[PDUR_NUM_CANIF_RX_ROUTES] = {
    { CanIfConf_Pdu_EngineStatus, Com_IPdu_EngineStatus },
    { CanIfConf_Pdu_EngineCmd, Com_IPdu_EngineCmd }
};

/* ===== LinIf → COM RX Routes: LinIf → COM ===== */
const PduR_CallbackRouteType PduR_LinIfRxRoutes[PDUR_NUM_LINIF_RX_ROUTES] = {
    { LinIfConf_Pdu_TempSensor, Com_IPdu_TempSensor }
};

/* ===== CanIf → COM callback routes (TxConfirmation) ===== */
const PduR_CallbackRouteType PduR_CanIfTxConfRoutes[PDUR_NUM_CANIF_TXCONF_ROUTES] = {
    { CanIfConf_Pdu_EngineCmd, Com_IPdu_EngineCmd },
    { CanIfConf_Pdu_BrakeCmd,  Com_IPdu_BrakeCmd  },
    { CanIfConf_Pdu_BodyCmd,   Com_IPdu_BodyCmd   },
    { CanIfConf_Pdu_EngineStatus, Com_IPdu_EngineStatus }
};

/* ===== CanIf → COM callback routes (TriggerTransmit) ===== */
const PduR_CallbackRouteType PduR_CanIfTrigTxRoutes[PDUR_NUM_CANIF_TRIGTX_ROUTES] = {
    { CanIfConf_Pdu_EngineCmd, Com_IPdu_EngineCmd },
    { CanIfConf_Pdu_BrakeCmd,  Com_IPdu_BrakeCmd  },
    { CanIfConf_Pdu_BodyCmd,   Com_IPdu_BodyCmd   },
    { CanIfConf_Pdu_EngineStatus, Com_IPdu_EngineStatus }
};

/* ===== LinIf → COM callback routes (TxConfirmation) ===== */
const PduR_CallbackRouteType PduR_LinIfTxConfRoutes[PDUR_NUM_LINIF_TXCONF_ROUTES] = {
    { LinIfConf_Pdu_LightCtrl, Com_IPdu_LightCtrl },
    { LinIfConf_Pdu_HVACCtrl,  Com_IPdu_HVACCtrl  }
};

/* ===== LinIf → COM callback routes (TriggerTransmit) ===== */
const PduR_CallbackRouteType PduR_LinIfTrigTxRoutes[PDUR_NUM_LINIF_TRIGTX_ROUTES] = {
    { LinIfConf_Pdu_LightCtrl, Com_IPdu_LightCtrl },
    { LinIfConf_Pdu_HVACCtrl,  Com_IPdu_HVACCtrl  }
};

/* ===== Post-Build Config ===== */
const PduR_PBConfigType PduR_ConfigPB = {
    .ComTxRoutingTable       = PduR_ComTxRoutes,
#if PDUR_NUM_CANIF_RX_ROUTES > 0
    .CanIfRxRoutingTable     = PduR_CanIfRxRoutes,
#else
    .CanIfRxRoutingTable     = NULL,
#endif
#if PDUR_NUM_LINIF_RX_ROUTES > 0
    .LinIfRxRoutingTable     = PduR_LinIfRxRoutes,
#else
    .LinIfRxRoutingTable     = NULL,
#endif
    .CanIfTxConfRoutingTable = PduR_CanIfTxConfRoutes,
    .CanIfTrigTxRoutingTable = PduR_CanIfTrigTxRoutes,
    .ConfigId                = 0u
};

PduR_Route1to1Type PduR_DCM_Routes[PDUR_NUM_DCM_ROUTES] = {
    /* DCM routes sẽ được thêm vào đây nếu cần */
};
