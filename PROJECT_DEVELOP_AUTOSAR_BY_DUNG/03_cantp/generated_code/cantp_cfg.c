#include "cantp_cfg.h"

const CanTp_TxNSduCfgType CanTp_TxSduCfg[CANTP_NUM_TX_SDUS] =
{CanTpConf_CanTpTxNSdu_DiagTx, 3u, 0u, 1000u, 1000u, 90u};

const CanTp_RxNSduCfgType CanTp_RxSduCfg[CANTP_NUM_RX_SDUS] =
{CanTpConf_CanTpRxNSdu_DiagRx, 4u, 0u, 1000u, 1000u, 1000u, 8u, 20u};   