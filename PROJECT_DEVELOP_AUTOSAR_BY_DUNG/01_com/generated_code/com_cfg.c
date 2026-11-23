#include "com_cfg.h"

const Com_SignalConfigType signalList[COM_NUM_SIGNALS] = 
{
    {Com_IPdu_EngineCmd, 0, 0, 8, COM_UINT8},
    {Com_IPdu_EngineCmd, 1, 8, 1, COM_BOOLEAN},
    {Com_IPdu_EngineCmd, 2, 16, 8, COM_UINT8},
    {Com_IPdu_EngineCmd, 3, 24, 4, COM_UINT8},
    {Com_IPdu_EngineCmd, 4, 28, 4, COM_UINT8},
    {Com_IPdu_BrakeCmd, 5, 0, 8, COM_UINT8},
    {Com_IPdu_BrakeCmd, 6, 8, 8, COM_UINT8},
    {Com_IPdu_BrakeCmd, 7, 16, 4, COM_UINT8},
    {Com_IPdu_BrakeCmd, 8, 20, 4, COM_UINT8},
    {Com_IPdu_BodyCmd, 9, 0, 1, COM_BOOLEAN},
    {Com_IPdu_BodyCmd, 10, 1, 1, COM_BOOLEAN},
    {Com_IPdu_BodyCmd, 11, 2, 1, COM_BOOLEAN},
    {Com_IPdu_BodyCmd, 12, 3, 1, COM_BOOLEAN},
    {Com_IPdu_LightCtrl, 13, 0, 1, COM_BOOLEAN},
    {Com_IPdu_LightCtrl, 14, 1, 1, COM_BOOLEAN},
    {Com_IPdu_LightCtrl, 15, 8, 8, COM_UINT8},
    {Com_IPdu_HVACCtrl, 16, 0, 8, COM_UINT8},
    // {Com_IPdu_EngineCmd, 17, 8, 8, COM_UINT8},
    // {Com_IPdu_EngineCmd, 18, 16, 8, COM_UINT8},
    {Com_IPdu_TempSensor, 19, 0, 8, COM_UINT8},
    {Com_IPdu_TempSensor, 20, 8, 8, COM_UINT8}
};

const Com_IPduConfigType IPduList[COM_NUM_IPDUS] =
{
    {Com_IPdu_EngineCmd, 5, COM_PDU_DIR_SEND},
    {Com_IPdu_BrakeCmd, 3, COM_PDU_DIR_SEND},
    {Com_IPdu_BodyCmd, 4, COM_PDU_DIR_SEND},
    {Com_IPdu_EngineStatus, 3, COM_PDU_DIR_SEND},
    {Com_IPdu_LightCtrl, 4, COM_PDU_DIR_SEND},
    {Com_IPdu_HVACCtrl, 3, COM_PDU_DIR_SEND},
    {Com_IPdu_TempSensor, 2, COM_PDU_DIR_RECEIVE}
};
