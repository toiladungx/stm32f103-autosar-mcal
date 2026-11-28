#include "Std_Types.h"
#include "ComStack_Types.h"
#include "cantp_cfg.h" 

typedef enum
{
    CANTP_IDLE,              /* Trạng thái rảnh rỗi, sẵn sàng truyền/nhận */
    CANTP_TX_WAIT_FF_CONF,   /* Đang đợi xác nhận SF đã gửi thành công */
    CANTP_TX_WAIT_FC,        /* Đã gửi FF, đang đợi Flow Control từ node nhận */
    CANTP_TX_WAIT_CF_CONF,   /* Đang đợi xác nhận CF đã gửi thành công */
    CANTP_TX_SEND_CF,        /* Đang trong quá trình gửi các CF liên tiếp */
    CANTP_RX_WAIT_CF         /* Đã nhận FF, đang đợi các CF từ node gửi */
}CanTp_StateType;

/* ===== Cấu trúc quản lý trạng thái cho mỗi kênh truyền (TX) =====
 * Mỗi N-SDU (Network Service Data Unit) TX có một trạng thái riêng
 */
typedef struct {
    CanTp_StateType State;       /* Trạng thái hiện tại của máy trạng thái TX */
    PduIdType       SduId;       /* Định danh của PDU đang được gửi */
    uint32          TotalLength; /* Tổng độ dài dữ liệu cần gửi (bytes) */
    uint32          SentLength;  /* Số bytes đã gửi thành công */
    uint8           SN;          /* Sequence Number - số thứ tự CF (1-15, quay vòng) */
    uint16          BlockSize;   /* Số CF tối đa gửi trước khi đợi FC mới */
    uint8           STmin;       /* Thời gian tối thiểu giữa 2 CF liên tiếp */
    uint16          Timer_N_Bs;  /* Timeout đợi Flow Control (đếm ngược) */
    uint16          Timer_N_Cs;  /* Timeout giữa các CF liên tiếp (đếm ngược) */
    uint8           TxBuffer[64];/* Buffer lưu dữ liệu cần gửi (tối đa 64 bytes) */
} CanTp_TxStateType;

/* ===== Cấu trúc quản lý trạng thái cho kênh nhận (RX) =====
 * Đơn giản hóa: chỉ hỗ trợ 1 kênh nhận tại một thời điểm
 */
typedef struct {
    CanTp_StateType State;       /* Trạng thái hiện tại của máy trạng thái RX */
    uint32          TotalLength; /* Tổng độ dài dữ liệu mong đợi (bytes) - lấy từ FF */
    uint32          ReceivedLength; /* Số bytes đã nhận được tính đến hiện tại */
    uint8           SN;          /* Sequence Number kỳ vọng của CF tiếp theo */
    uint8           RxBuffer[64];/* Buffer lưu dữ liệu đang lắp ráp */
} CanTp_RxStateType;


void CanTp_Init(void);

void CanTp_MainFunction(void);

Std_ReturnType CanTp_Transmit(PduIdType CanTpTxSduId, const PduInfoType* CanTpTxInfoPtr);

void CanTp_RxIndication(PduIdType CanTpRxPduId, const PduInfoType* CanTpRxPduPtr);

void CanTp_TxConfirmation(PduIdType CanTpTxPduId);

