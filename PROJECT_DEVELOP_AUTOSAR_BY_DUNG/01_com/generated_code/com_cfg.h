#include "Std_Types.h"
#include "ComStack_Types.h"

#define COM_NUM_IPDUS   7u
#define COM_NUM_SIGNALS 21u
#define COM_PDU_LENGTH  8u

typedef uint16 Com_SignalIdType;

/* IPDU IDS*/
enum{
    Com_IPdu_EngineCmd,
    Com_IPdu_BrakeCmd,
    Com_IPdu_BodyCmd,
    Com_IPdu_EngineStatus,
    Com_IPdu_LightCtrl,
    Com_IPdu_HVACCtrl,
    Com_IPdu_TempSensor
};

/* SIGNAL IDS*/
enum{
    ComSig_Engine_Throttle,
    ComSig_Engine_Start,
    ComSig_Engine_TorqueLimit,
    ComSig_Engine_Alive,
    ComSig_Engine_CRC,

    ComSig_Brake_BrakeReq,
    ComSig_Brake_RegenReq,
    ComSig_Brake_Alive,
    ComSig_Brake_CRC,

    ComSig_Body_HeadLamp,
    ComSig_Body_TurnL,
    ComSig_Body_TurnR,
    ComSig_Body_DoorLock,

    ComSig_Light_HeadLamp,
    ComSig_Light_DRL,
    ComSig_Light_Brightness,

    ComSig_HVAC_FanSpeed,

    ComSig_Engine_RPM,
    ComSig_Engine_Temp,

    ComSig_Temp_Value,
    ComSig_Temp_Status
};


typedef enum
{
    COM_BOOLEAN,
    COM_UINT8,
    COM_UINT16,
    COM_UINT32,
    COM_UINT64,
    COM_SINT8,
    COM_SINT16,
    COM_SINT32,
    COM_SINT64,
    COM_FLOAT32,
    COM_FLOAT64,
    COM_UINT8_N,
    COM_UINT8_DYN
} Com_SignalType;

typedef enum
{
    COM_PDU_DIR_SEND,
    COM_PDU_DIR_RECEIVE
} Com_DirectionType;

typedef struct
{
    uint16 pduId;
    PduLengthType pduLength;
    Com_DirectionType pduDirection;
} Com_IPduConfigType;

typedef struct
{
    uint16 pduId;
    Com_SignalIdType signalId;
    uint32 bitPosition;
    uint8  bitSize;
    Com_SignalType signalType;
} Com_SignalConfigType;

const Com_SignalConfigType signalList[COM_NUM_SIGNALS];
const Com_IPduConfigType IPduList[COM_NUM_IPDUS];

/*
IPDU
ShortName:ComIPdu_EngineCmd
ComIPduHandleId:0
ComIPduDirection:SEND
ComIPduSignalProcessing:IMMEDIATE
ComIPduType:NORMAL

Signal
ShortName:ComSig_Engine_Throttle
ComHandleId:0
ComBitPosition:0
ComBitSize:8
ComSignalType:UINT8
ComSignalEndianness:LITTLE_ENDIAN
ComSignalInitValue:0
ComTransferProperty:PENDING
*/