#include "Std_Types.h"
#include "ComStack_Types.h"

// Tổng số kênh truyền (TX) và kênh nhận (RX)
#define CANTP_NUM_TX_SDUS 1u
#define CANTP_NUM_RX_SDUS 1u

// ID N-SDU cho CanTp
#define CanTpConf_CanTpTxNSdu_DiagTx 0
#define CanTpConf_CanTpRxNSdu_DiagRx 0

// Chu kỳ gọi CanTp_MainFunction (ms)
#define CANTP_MAIN_FUNCTION_PERIOD_MS 100u

// Kích thước bộ đệm nội bộ cho mỗi kênh truyền/nhận (bytes)
#define CANTP_MAX_BUFFER_SIZE 64u


// Cấu trúc cấu hình cho 1 kênh truyền (TX N-SDU)
typedef struct
{
    PduIdType CanTpTxSduId;       /* ID của kênh TX trong CanTp (0, 1...) */
    PduIdType CanIfTxPduId;       /* PDU ID truyền xuống CanIf (SF, FF, CF) */
    PduIdType PduRTxSduId;        /* PDU ID báo xác nhận hoàn tất lên PduR */
    uint16    N_As;               /* Timeout tối đa để bên gửi truyền một frame xuống CanIf (ms) */
    uint16    N_Bs;               /* Timeout chờ nhận Flow Control từ bên nhận (ms) */
    uint16    N_Cs;               /* Timeout tối đa bên gửi chờ CanIf xác nhận truyền thành công một frame(ms) */
}CanTp_TxNSduCfgType;

// Cấu trúc cấu hình cho 1 kênh nhận (RX N-SDU)
typedef struct
{
    PduIdType CanTpRxSduId;       /* ID của kênh RX trong CanTp */
    PduIdType CanIfTxFcPduId;     /* PDU ID dùng để gửi Flow Control xuống CanIf */
    PduIdType PduRRxSduId;        /* PDU ID đẩy dữ liệu lên PduR */
    uint16    N_Ar;               /* Thời gian tối đa để bên nhận xử lý và gửi Flow Control xuống CanIf (ms) */
    uint16    N_Br;               /* Thời gian tối đa bên nhận chờ frame tiếp theo từ Sender. (ms) */
    uint16    N_Cr;               /* Thời gian tối đa bên nhận chờ CAN Interface xác nhận truyền thành công Flow Control (ms) */
    uint8     BlockSize;          /* Số gói CF tối đa nhận liên tiếp trước khi cấp FC mới */
    uint8     STmin;              /* Thời gian nghỉ tối thiểu yêu cầu bên gửi giữa 2 CF (ms) */
}CanTp_RxNSduCfgType;

extern const CanTp_TxNSduCfgType CanTp_TxSduCfg[CANTP_NUM_TX_SDUS];
extern const CanTp_RxNSduCfgType CanTp_RxSduCfg[CANTP_NUM_RX_SDUS];
