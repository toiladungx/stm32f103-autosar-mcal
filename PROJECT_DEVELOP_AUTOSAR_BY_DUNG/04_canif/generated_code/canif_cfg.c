#include "canif_cfg.h"

const CanIf_TxPduCfgType CanIf_TxPduCfg[CANIF_NUM_TX_PDUS] = {
    {CanIfConf_Pdu_EngineCmd   , (Can_HwHandleType)0u, (Can_IdType)0x180u, 5u},
    {CanIfConf_Pdu_BrakeCmd    , (Can_HwHandleType)1u, (Can_IdType)0x280u, 3u},
    {CanIfConf_Pdu_BodyCmd     , (Can_HwHandleType)2u, (Can_IdType)0x380u, 4u},
    {CanIfConf_Pdu_DiagTx      , (Can_HwHandleType)3u, (Can_IdType)0x7E0u, 8u},        
    {CanIfConf_Pdu_DiagRx_FC   , (Can_HwHandleType)4u, (Can_IdType)0x7E0u, 8u},    
    {CanIfConf_Pdu_EngineStatus, (Can_HwHandleType)5u, (Can_IdType)0x181u, 8u}        
};

boolean CanIf_Initialized = FALSE;
