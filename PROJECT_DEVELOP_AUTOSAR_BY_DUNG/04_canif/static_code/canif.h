/**
 *      Tầng ECU Abstraction trừu tượng hóa CAN Driver (MCAL)              
 *      cho các module phía trên (PduR/COM).                               
 *      Vị trí trong kiến trúc AUTOSAR:                                    
 *      
 *      ┌────────────────────┐                                             
 *      │  COM / PduR        │  ← Tầng Service                             
 *      ├────────────────────┤                                             
 *      │  CanIf (file này)  │  ← Tầng ECU Abstraction                     
 *      ├────────────────────┤                                             
 *      │  CAN Driver (bxCAN)│  ← Tầng MCAL                                
 *      └────────────────────┘                                             
 *      
 *      Chức năng chính:                                                   
 *        - CanIf_Transmit()       : PduR gọi xuống → chuyển cho CAN Driver
 *        - CanIf_TxConfirmation() : CAN Driver gọi lên → chuyển cho PduR  
 *        - CanIf_TriggerTransmit(): CAN Driver yêu cầu data → hỏi PduR    
 */

#include "Std_Types.h"
#include "ComStack_Types.h"
#include "Can_GeneralTypes.h"
#include "canif_cfg.h"

void CanIf_Init(void);

Std_ReturnType CanIf_Transmit(PduIdType CanIfTxPduId, const PduInfoType* PduInfoPtr);

void CanIf_TxConfirmation(PduIdType CanTxPduId);

Std_ReturnType CanIf_TriggerTransmit(PduIdType CanTxPduId, PduInfoType* PduInfoPtr);

void CanIf_RxIndication(Can_IdType canId, const PduInfoType* PduInfoPtr);
