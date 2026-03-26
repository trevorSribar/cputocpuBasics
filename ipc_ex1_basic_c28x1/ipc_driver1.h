// ipc_driver1.h
// basic functions for IPC on CPU1
// Trevor Sribar

#ifndef IPC_DRIVER_H
#define IPC_DRIVER_H

// inlcudes
#include "driverlib.h"
#include "device.h"

// defines
#define IPC_DRIVER_FLAG_SYNC        IPC_FLAG31
#define IPC_DRIVER_FLAG_DETENT      IPC_FLAG1
#define IPC_DRIVER_FLAG_LIMIT_SW    IPC_FLAG2
#define IPC_DRIVER_FLAG_INFO        IPC_FLAG3
#define IPC_DRIVER_FLAG_JOYSTICK    IPC_FLAG4
// Flags are defined as "IPC_FLAGn" where n is from [0,31]
#define IPC_DRIVER_CMD_UPDATED_ALL 1
#define IPC_DRIVER_CMD_UPDATED_CURRENTS 2
#define IPC_DRIVER_CMD_UPDATED_CONTROLS 3

// temp
typedef struct _MOTOR_Vars_t_
{
    bool flagEnableRunAndIdentify;
    bool flagRunIdentAndOnLine;
    bool flagEnableRestart;
    bool flagEnableAlignment;
    bool flagEnableOffsetCalc;

    bool flagSetupController;
    bool flagEnableSpeedCtrl;
    bool flagEnableCurrentCtrl;

    bool flagEnableBraking;
    bool flagBrakeDone;

    bool flagEnableSSIPD;
    bool flagEnableFWC;
    bool flagEnableMTPA;
    bool flagUpdateMTPAParams;
    bool flagPhaseAdjustEnable;

    bool flagClearFaults;
    bool flagVIrmsCal;

    bool enableSpeedCtrl;
    bool enableCurrentCtrl;

    bool flagInitializeDone;

    bool flagCmdRpmOrHz;                // true-rpm, false-Hz
    bool flagEnableTuneController;      // true-enable, false-disable

    // FAULT_MTR_REG_t faultMtrNow;
    // FAULT_MTR_REG_t faultMtrUse;
    // FAULT_MTR_REG_t faultMtrMask;
    // FAULT_MTR_REG_t faultMtrPrev;

    // ESTIMATOR_Mode_e estimatorMode;
    // SAMPLE_Mode_e sampleMode;
    // MOTOR_Status_e motorState;

    // Braking_Mode_e brakingMode;
    // Operation_Mode_e operateMode;

    // SVM_Mode_e svmMode;
    // MotorNum_e motorNum;

    uint16_t overCurrentTimesCnt;
    uint16_t overVoltageTimeCnt;
    uint16_t underVoltageTimeCnt;

    uint16_t motorStallTimeCnt;
    uint16_t startupFailTimeCnt;

    uint16_t bootChargeTimeCnt;
    uint16_t stopWaitTimeCnt;
    uint16_t restartTimesCnt;
    uint16_t startSumTimesCnt;

    uint16_t overSpeedTimeCnt;
    uint16_t overLoadTimeCnt;
    uint16_t unbalanceTimeCnt;
    uint16_t lostPhaseTimeCnt;

    uint16_t VIrmsIsrSet;
    uint16_t VIrmsIsrCnt;

#ifdef BRAKE_ENABLE
    uint16_t brakingTimeDelay;
    uint16_t brakingTimeCnt;
#endif  // BRAKE_ENABLE

    uint16_t stateRunTimeCnt;

    uint16_t alignTimeDelay;
    uint16_t startupTimeDelay;
    uint16_t fwcTimeDelay;

    uint16_t counterSpeed;
    uint16_t counterTrajSpeed;

    uint32_t ISRCount;

    // HAL_SenseData_t senseData;
    // HAL_PWMData_t pwmData;

    float32_t debugData;

    float32_t direction;                    // 1.0f->forward, -1.0f->reserve

    float32_t speedRef_Hz;                  // Speed target value, Hz
    float32_t speed_int_Hz;                 // Speed reference value, Hz
    float32_t speed_Hz;                     // Speed feedback value, Hz
    float32_t speed_reg_Hz;                 // Speed feedback value, Hz
    float32_t speed_rps;

    float32_t speedStart_Hz;
    float32_t speedForce_Hz;
    float32_t speedAbs_Hz;
    float32_t speedFilter_Hz;

    float32_t accelerationMax_Hzps;
    float32_t accelerationStart_Hzps;

    float32_t angleFWC_rad;
    float32_t angleCurrent_rad;


    float32_t Is_A;
    float32_t Vs_V;
    float32_t VsRef_pu;
    float32_t VsRef_V;
    float32_t VsMax_V;              // The maximum stator voltage magnitude, V
    float32_t oneOverDcBus_invV;    // The DC Bus inverse, 1/V

#if(DMC_BUILDLEVEL <= DMC_LEVEL_3)
    //!< the reference current on d&q rotation axis
    // MATH_Vec2 Idq_set_A;
#endif // (DMC_BUILDLEVEL == DMC_LEVEL_3)

    float32_t IdRated_A;
    float32_t IsRef_A;
    float32_t IsSet_A;
    float32_t Is_ffwd_A;

    float32_t fluxCurrent_A;
    float32_t alignCurrent_A;
    float32_t startCurrent_A;
    float32_t maxCurrent_A;
    float32_t brakingCurrent_A;

    float32_t torque_Nm;

    // MATH_Vec2 Vab_out_V;             // the output control voltage on alpha&beta axis

    // MATH_Vec2 Vdq_out_V;            // the output control voltage on d&q axis

    // MATH_Vec2 Vdq_ffwd_V;           // the output offset voltage on d&q axis

    // MATH_Vec2 Iab_A;                // the alpha/beta current values, A

    // MATH_Vec2 Vab_V;                // the alpha/beta current values, V

    // MATH_Vec2 Eab_V;                // the alpha/beta back EMF voltage values, V

    // the d&q axis current are converter from 3-phase sampling input current of motor
    // MATH_Vec2 Idq_in_A;

    // the reference current on d&q rotation axis
    // MATH_Vec2 IdqRef_A;

    // the reference output current on d&q rotation axis
    // MATH_Vec2 Idq_out_A;

    // the rotor angle from Generator modules
    float32_t angleGen_rad;

    // the rotor angle from FOC modules
    float32_t angleFOC_rad;

    // the rotor angle from FOC modules
    float32_t angleFOCAdj_rad;

    // the rotor angle from FOC modules
    float32_t anglePhaseAdj_rad;

    // the rotor angle for braking
    float32_t angleBrake_rad;

    float32_t VIrmsIsrScale;
    float32_t IrmsCalSF;

    float32_t IrmsCalSum[3];
    float32_t IrmsPrdSum[3];
    float32_t Irms_A[3];

    float32_t unbalanceRatio;

    float32_t power_sf;
    float32_t powerReal_W;
    float32_t powerActive_W;

    float32_t powerInvertOut_W;
    float32_t powerMotorOut_W;

    // the handle for the hardware abstraction layer to motor control
    // HAL_MTR_Handle halMtrHandle;

    // MOTORSETS_Handle motorSetsHandle;

    // userParams_Handle   userParamsHandle;

    // the handle for the current Clarke transform
    // CLARKE_Handle clarkeHandle_I;

    // the handle for the inverse Park transform
    // IPARK_Handle  iparkHandle_V;

    // the handle for the Park object
    // PARK_Handle   parkHandle_I;

    // the handle for the Park object
    // PARK_Handle   parkHandle_V;

    // the handle for the speed PI controller
    // PI_Handle     piHandle_spd;

    // the handle for the Id PI controller
    // PI_Handle     piHandle_Id;

    // the handle for the Iq PI controller
    // PI_Handle     piHandle_Iq;

    // the handle for the speed reference trajectory
    // TRAJ_Handle  trajHandle_spd;

    // the handle for the space vector generator
    // SVGEN_Handle  svgenHandle;



#if defined(MOTOR1_FILTERIS)
    // the current filter pole location, rad/sec
    float32_t filterIsPole_rps;

    // first order current filter handle
    FILTER_FO_Handle filterHandle_Is[3];

    //!< the current values
    MATH_Vec3 adcIs_A;
#endif  // MOTOR1_FILTERIS

#if defined(MOTOR1_OVM)
    // the space vector generator current object
    SVGENCURRENT_Handle svgencurrentHandle;
    MATH_Vec3 adcDataPrev;
    MATH_Vec3 pwmDataPrev;
    SVGENCURRENT_IgnoreShunt_e ignoreShuntNextCycle;
    SVGENCURRENT_VmidShunt_e midVolShunt;
#endif  // MOTOR1_OVM

#if defined(MOTOR1_FWC)
    // the handle for the fwc PI controller
    PI_Handle    piHandle_fwc;
#endif  // MOTOR1_FWC || MOTOR2_FWC

#if defined(MOTOR1_ENC)
    // the rotor angle from Encoder modules
    float32_t angleENC_rad;

    // the speed from Encoder module
    float32_t speedENC_Hz;

    //!< the handle for the enc object
    ENC_Handle encHandle;

    //!< the handle for the speedcalc object
    SPDCALC_Handle spdcalcHandle;
#endif  // MOTOR1_ENC

#if (DMC_BUILDLEVEL <= DMC_LEVEL_3) || defined(MOTOR1_ENC)
    //!< the handles for Angle Generate for open loop control
    // ANGLE_GEN_Handle angleGenHandle;
#endif  // DMC_BUILDLEVEL <= DMC_LEVEL_3

#if defined(MOTOR1_MTPA)
    //!< the handle for the Maximum torque per ampere (MTPA)
    MTPA_Handle  mtpaHandle;

    float32_t angleMTPA_rad;
    float32_t mtpaKconst;
    float32_t LsOnline_d_H;
    float32_t LsOnline_q_H;
    float32_t fluxOnline_Wb;
#endif  // MOTOR1_MTPA

#if(DMC_BUILDLEVEL == DMC_LEVEL_2)
    //!< the handles for Vs per Freq for open loop control
    // VS_FREQ_Handle VsFreqHandle;
#endif // (DMC_BUILDLEVEL == DMC_LEVEL_2)

}MOTOR_Vars_t;

//
// functions
//

// calls a simple HAL function that syncronises the processors
static inline void ipc_syncProcessors(){
    IPC_clearFlagLtoR(IPC_CPU1_L_CPU2_R, IPC_FLAG_ALL);
    IPC_sync(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_SYNC);
}

static inline void ipc_sendMotorInfoHelper_ALLVARS(MOTOR_Vars_t *motorVars_struct, MOTOR_Vars_t *motorVarsToSend_struct){
    memcpy(motorVarsToSend_struct,motorVars_struct,sizeof(motorVars_struct));
}

// sends the motor info from CPU1 to CPU2 (might need to be struct for motorVars_struct)
static inline void ipc_sendMotorInfo(uint32_t whichVariables, MOTOR_Vars_t *motorVars_struct, MOTOR_Vars_t *motorVarsToSend_struct, uint32_t focNumber){
    if(IPC_isFlagBusyLtoR(IPC_CPU1_L_CPU2_R,IPC_DRIVER_FLAG_INFO)){
        return;
    }
    switch (whichVariables) {
        case (IPC_DRIVER_CMD_UPDATED_ALL) :{
            ipc_sendMotorInfoHelper_ALLVARS(motorVars_struct,motorVarsToSend_struct);
            break;
        }
    }
    IPC_sendCommand(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_INFO, IPC_ADDR_CORRECTION_ENABLE, whichVariables, (uint32_t) motorVarsToSend_struct, focNumber);
}

// reads the motor infromation from CPU2 to CPU1
static inline void ipc_readMotorInfo(){
    if(IPC_isFlagBusyRtoL(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_INFO)){
        uint32_t command, motorVars, data;
        // addr should be changes to motorVars_struct
        IPC_readCommand(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_INFO, IPC_ADDR_CORRECTION_ENABLE, &command, &motorVars, &data);
        MOTOR_Vars_t *sentVars = (MOTOR_Vars_t *) motorVars;
        switch(command){
            case IPC_DRIVER_CMD_UPDATED_ALL:{
                //we should have some way of defining what each element is in this array
                // PACKAGE/SEND OVER UART addr[i]
                break;
            }
            case IPC_DRIVER_CMD_UPDATED_CURRENTS:{
                //we should have some way of defining what each element is in this array
                // PACKAGE/SEND OVER UART addr[i]i]
                break;
            }
            case IPC_DRIVER_CMD_UPDATED_CONTROLS:{
                //we should have some way of defining what each element is in this array
                // PACKAGE/SEND OVER UART addr[i]
                break;
            }
        }
        if(sentVars->speed_Hz>20 && sentVars->speed_Hz<20000){
            //do something
        }
        IPC_ackFlagRtoL(IPC_CPU1_L_CPU2_R,IPC_DRIVER_FLAG_INFO);
    }
}

// sends the current detent postion from CPU1 to CPU2, this will wait until CPU1 has read that last detent to update
static inline void ipc_sendCurrentDetent(uint32_t currentDetent){
    if(IPC_isFlagBusyLtoR(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_DETENT)){
        return;
    }
    IPC_sendCommand(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_DETENT, IPC_ADDR_CORRECTION_ENABLE, 0, 0, currentDetent);
}

// gets the current detent position from CPU1 to CPU2, returns 1 if there is, 0 if there is not
static inline uint8_t ipc_readCurrentDetent(uint32_t *newDetentToSet){
    if(IPC_isFlagBusyRtoL(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_DETENT)){
        uint32_t command, addr, newDetent;
        IPC_readCommand(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_DETENT, IPC_ADDR_CORRECTION_ENABLE, &command, &addr, &newDetent);
        IPC_ackFlagRtoL(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_DETENT);
        *newDetentToSet = newDetent;
        return 1;
    }
    return 0;
}

// sends what limit switch has been hit (or unhit), 0 for none, 1 for  one direction, 2 for antoher direction
static inline void ipc_sendLimitSwitch(uint32_t hitSwitch){
    if(IPC_isFlagBusyLtoR(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_LIMIT_SW)){
        IPC_clearFlagLtoR(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_LIMIT_SW);
    }
    IPC_sendCommand(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_LIMIT_SW, IPC_ADDR_CORRECTION_ENABLE, 0, 0, hitSwitch);
}

// checks if there is a limit switch, returns 1 if there has, 0 if there has not, and changes the passed value to the current state
static inline uint8_t ipc_readLimitSwitch(uint8_t *currentHitSwitch){
    if(IPC_isFlagBusyRtoL(IPC_CPU1_L_CPU2_R,IPC_DRIVER_FLAG_LIMIT_SW)){
        uint32_t command, addr, hitSwitch;
        IPC_readCommand(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_LIMIT_SW, IPC_ADDR_CORRECTION_ENABLE, &command, &addr, &hitSwitch);
        IPC_ackFlagRtoL(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_LIMIT_SW);
        *currentHitSwitch = hitSwitch;
        return 1;
    }
    return 0;
}

// sends the current Joystick infromation in an uint16_t[2], transforms it into a uint32_t with the top 16 bits being y and the bottm 16 bits being z
static inline void ipc_sendJoystick(uint16_t *currentJoystickVals){
    uint32_t firstJoystickVal = currentJoystickVals[0];
    uint32_t secondJoystickVal = currentJoystickVals[1];
    if(IPC_isFlagBusyLtoR(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_JOYSTICK)){
        IPC_clearFlagLtoR(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_JOYSTICK);
    }
    IPC_sendCommand(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_JOYSTICK, IPC_ADDR_CORRECTION_ENABLE, firstJoystickVal, 0, secondJoystickVal);
}

// reads the current Joystick information, returns 1 if there was new infromation, 0 if there is not
static inline uint8_t ipc_readJoystick(){
    if(IPC_isFlagBusyRtoL(IPC_CPU1_L_CPU2_R,IPC_DRIVER_FLAG_JOYSTICK)){
        uint32_t firstJoystickVal, secondJoystickVal, addr;
        IPC_readCommand(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_JOYSTICK, IPC_ADDR_CORRECTION_ENABLE, &firstJoystickVal, &addr, &secondJoystickVal);
        // stuff to do with joystick info
        IPC_ackFlagRtoL(IPC_CPU1_L_CPU2_R, IPC_DRIVER_FLAG_JOYSTICK);
        return 1;
    }
    return 0;
}



#endif //IPC_DRIVER_H

// Warning: Code for CPU 1 may need this in the startup code
/* 
...
    Device_init();

    // Assign RAMs and Flash banks to CPU2.
    // In the default CPU2 linker cmd files, GS4, FLASH_BANK3 and FLASH_BANK4
    // are used for allocating various CPU2 sections.
    // In case CPU2 needs additional RAM or Flash regions, CPU1 needs to assign
    // its ownership to CPU2 using the following functions :
    //      - MemCfg_setGSRAMControllerSel for GSRAM
    //      - SysCtl_allocateDxRAM for DRAM
    //      - SysCtl_allocateFlashBank for Flash
    MemCfg_setGSRAMControllerSel(MEMCFG_SECT_GS4, MEMCFG_GSRAMCONTROLLER_CPU2);
    SysCtl_allocateFlashBank(SYSCTL_FLASH_BANK3, SYSCTL_CPUSEL_CPU2);
    SysCtl_allocateFlashBank(SYSCTL_FLASH_BANK4, SYSCTL_CPUSEL_CPU2);

    // Boot CPU2 core
#ifdef _FLASH
    Device_bootCPU2(BOOTMODE_BOOT_TO_FLASH_BANK3_SECTOR0);
#else
    Device_bootCPU2(BOOTMODE_BOOT_TO_M0RAM);
#endif

    Interrupt_initModule();
    Interrupt_initVectorTable();

    // Clear any IPC flags if set already
    IPC_clearFlagLtoR(IPC_CPU1_L_CPU2_R, IPC_FLAG_ALL);

    // Synchronize both the cores.
    IPC_sync(IPC_CPU1_L_CPU2_R, IPC_FLAG31);
...
*/
