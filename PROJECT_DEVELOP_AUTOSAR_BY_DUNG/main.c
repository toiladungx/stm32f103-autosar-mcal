#include "com.h"

main(){
    Com_Init();
    
    uint8 torqueLimit = 200u;
    Com_SendSignal(ComSig_Engine_TorqueLimit, &torqueLimit);

    /* Gửi I-PDU */
    Com_TriggerIPDUSend(ComSig_Engine_Throttle);
}
