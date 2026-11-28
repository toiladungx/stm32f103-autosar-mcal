#include "cantp_cfg.h"

const CanTp_TxNSduCfgType CanTp_TxSduCfg[CANTP_NUM_TX_SDUS] = {
    {
        .CanTpTxSduId = CanTpConf_CanTpTxNSdu_DiagTx,
        .CanIfTxPduId = 3u,          /* Index PDU truyền của CanIf = 3 (= DiagTx) (CAN ID 0x7E0) */
        .PduRTxSduId  = 0u,          /* Index PDU xác nhận của PduR */
        .N_As         = 1000u,       /* 1000 ms */     
        .N_Bs         = 1000u,       /* 1000 ms */     
        .N_Cs         = 90u          /* 90 ms */ 
    }
};

const CanTp_RxNSduCfgType CanTp_RxSduCfg[CANTP_NUM_RX_SDUS] = {
    {
        .CanTpRxSduId   = CanTpConf_CanTpRxNSdu_DiagRx,
        .CanIfTxFcPduId = 4u,       /* Index PDU gửi Flow Control của CanIf, index 4 = DiagRx_FC (CAN ID 0x7E0) */
        .PduRRxSduId    = 0u,       /* Index PDU nhận dữ liệu của PduR */
        .N_Ar           = 1000u,    /* 1000 ms */            
        .N_Br           = 1000u,    /* 1000 ms */        
        .N_Cr           = 1000u,    /* 1000 ms */        
        .BlockSize      = 8u,       /* Nhận tối đa 8 CF rồi gửi lại FC */
        .STmin          = 20u       /* Yêu cầu bên gửi nghỉ 20 ms giữa mỗi CF */
    }
};
