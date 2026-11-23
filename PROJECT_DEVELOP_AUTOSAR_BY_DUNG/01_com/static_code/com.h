#include "com_cfg.h"
#include "ComStack_Types.h"

#define COM_SERVICE_NOT_AVAILABLE   ((uint8)0x80u)
#define COM_BUSY                    ((uint8)0x81u)

// khai bao prototypes
void Com_Init (void);

uint8 Com_SendSignal(Com_SignalIdType SignalId, const void* SignalDataPtr);

Std_ReturnType Com_TriggerIPDUSend(PduIdType PduId);