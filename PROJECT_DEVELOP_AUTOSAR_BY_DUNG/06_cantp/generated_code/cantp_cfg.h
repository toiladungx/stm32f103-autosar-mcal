#include "Std_Types.h"
#include "ComStack_Types.h"

// Tổng số kênh truyền (TX) và kênh nhận (RX)
#define CANTP_NUM_TX_SDUS 1u
#define CANTP_NUM_RX_SDUS 1u

// ID N-SDU cho CanTp
#define CanTpConf_CanTpTxNSdu_DiagTx 0
#define CanTpConf_CanTpRxNSdu_DiagRx 0

// Chu kỳ gọi CanTp_MainFunction (đơn vị: ms)
#define CANTP_MAIN_FUNCTION_PERIOD_MS 100u

// Kích thước bộ đệm nội bộ cho mỗi kênh truyền/nhận (bytes)
#define CANTP_MAX_BUFFER_SIZE 64u


// Cấu trúc cấu hình cho 1 kênh truyền (TX N-SDU)
typedef struct
{
    PduIdType CanTpTxSduId;       /* ID của kênh TX trong CanTp (0, 1...) */
    PduIdType CanIfTxPduId;       /* PDU ID truyền xuống CanIf (SF, FF, CF) */
    PduIdType PduRTxSduId;        /* PDU ID báo xác nhận hoàn tất lên PduR */
    uint16    N_As;               /* Timeout chờ xác nhận gửi frame từ CanIf (ms) */
    uint16    N_Bs;               /* Timeout chờ nhận Flow Control từ bên nhận (ms) */
    uint16    N_Cs;               /* Timeout tối đa giữa 2 lần gửi CF liên tiếp (ms) */
}CanTp_TxNSduCfgType;

// Cấu trúc cấu hình cho 1 kênh nhận (RX N-SDU)
typedef struct
{
    PduIdType CanTpRxSduId;       /* ID của kênh RX trong CanTp */
    PduIdType CanIfTxFcPduId;     /* PDU ID dùng để gửi Flow Control xuống CanIf */
    PduIdType PduRRxSduId;        /* PDU ID đẩy dữ liệu lên PduR */
    uint16    N_Ar;               /* Timeout chờ xác nhận gửi xong FC từ CanIf (ms) */
    uint16    N_Br;               /* Thời gian chuẩn bị trước khi gửi FC (ms) */
    uint16    N_Cr;               /* Timeout chờ nhận gói CF tiếp theo từ bên gửi (ms) */
    uint8     BlockSize;          /* Số gói CF tối đa nhận liên tiếp trước khi cấp FC mới */
    uint8     STmin;              /* Thời gian nghỉ tối thiểu yêu cầu bên gửi giữa 2 CF (ms) */
}CanTp_RxNSduCfgType;

extern const CanTp_TxNSduCfgType CanTp_TxSduCfg[CANTP_NUM_TX_SDUS];
extern const CanTp_RxNSduCfgType CanTp_RxSduCfg[CANTP_NUM_RX_SDUS];
