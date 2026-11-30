#include "Std_Types.h"
#include "ComStack_Types.h"
#include "cantp_cfg.h" 

// 4 bit cao của byte 0 (loại frame)
#define CANTP_SF            0x00U   // Single Frame
#define CANTP_FF            0x10U   // First Frame
#define CANTP_CF            0x20U   // Consecutive Frame
#define CANTP_FC            0x30U   // Flow Control

// 4 bit thấp của byte 0 (mã trạng thái luồng flow status trong FC)
#define CANTP_FC_FS_CTS     0x00U   // Continue To Send
#define CANTP_FC_FS_WAIT    0x01U   // Wait
#define CANTP_FC_FS_OVFLW   0x02U   // Overflow

// Trạng thái hoạt động của từng kênh TX/RX
typedef enum
{
    CANTP_IDLE = 0,             // Rảnh rỗi, sẵn sàng truyền/nhận
    CANTP_TX_WAIT_FF_CONF,      // Đã gửi FF, chờ CanIf xác nhận
    CANTP_TX_WAIT_FC,           // Đã gửi xong FF, chờ FC từ node nhận
    CANTP_TX_WAIT_CF_CONF,      // Đã gửi CF, chờ CanIf xác nhận
    CANTP_TX_SEND_CF,           // Sẵn sàng gửi gói CF tiếp theo
    CANTP_RX_WAIT_CF            // Đang chờ nhận các gói CF tiếp theo từ node gửi
}CanTp_ChannelStateType;

// Cấu trúc quản lý trạng thái cho mỗi kênh truyền (TX)
typedef struct
{
    CanTp_ChannelStateType  State;          // Trạng thái hiện tại của máy trạng thái TX
    PduIdType               SduId;          // Định danh của PDU đang được gửi
    uint32                  TotalLength;    // Tổng độ dài dữ liệu cần gửi (bytes)
    uint32                  SentLength;     // Số bytes đã gửi thành công
    uint8                   SN;             // Sequence Number - số thứ tự CF (1-15, quay vòng)
    uint16                  BlockSize;      // Số CF tối đa gửi trước khi đợi FC mới
    uint8                   STmin;          // Thời gian tối thiểu giữa 2 CF liên tiếp
    uint16                  Timer_N_Bs;     // Timeout đợi Flow Control (đếm ngược)
    uint16                  Timer_N_Cs;     // Timeout giữa các CF liên tiếp (đếm ngược)
    uint8                   TxBuffer[64];   // Buffer lưu dữ liệu cần gửi (tối đa 64 bytes)
}CanTp_TxStateType;

// Cấu trúc quản lý trạng thái cho kênh nhận (RX)
typedef struct
{
    CanTp_ChannelStateType  State;          // Trạng thái hiện tại của máy trạng thái RX
    uint32                  TotalLength;    // Tổng độ dài dữ liệu mong đợi (bytes) - lấy từ FF
    uint32                  ReceivedLength; // Số bytes đã nhận được tính đến hiện tại
    uint8                   SN;             // Sequence Number kỳ vọng của CF tiếp theo
    uint8                   RxBuffer[64];   // Buffer lưu dữ liệu đang lắp ráp
}CanTp_RxStateType;


void CanTp_Init(void);

void CanTp_MainFunction(void);

Std_ReturnType CanTp_Transmit(PduIdType CanTpTxSduId, const PduInfoType* CanTpTxInfoPtr);

void CanTp_RxIndication(PduIdType CanTpRxPduId, const PduInfoType* CanTpRxPduPtr);

void CanTp_TxConfirmation(PduIdType CanTpTxPduId);

