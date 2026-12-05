#include "ComStack_Types.h"
#include "Can_GeneralTypes.h"
#include "Std_Types.h"

#define CANIF_NUM_TX_PDUS       6u

enum{
    CanIfConf_Pdu_EngineCmd    = 0u,
    CanIfConf_Pdu_BrakeCmd     = 1u,
    CanIfConf_Pdu_BodyCmd      = 2u,
    CanIfConf_Pdu_DiagTx       = 3u,
    CanIfConf_Pdu_DiagRx_FC    = 4u,
    CanIfConf_Pdu_EngineStatus = 5u
};

typedef struct{
    PduIdType        CanIfTxPduId;
    Can_HwHandleType Hth;
    Can_IdType       CanId;
    uint8            DlcMax;
}CanIf_TxPduCfgType;

extern const CanIf_TxPduCfgType CanIf_TxPduCfg[CANIF_NUM_TX_PDUS];
extern boolean CanIf_Initialized;
