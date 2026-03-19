// ipc_driver2.h
// basic functions for IPC on CPU2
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

//
// functions
//

// calls a simple HAL function that syncronises the processors
static inline void ipc_syncProcessors(){
    IPC_clearFlagLtoR(IPC_CPU2_L_CPU1_R, IPC_FLAG_ALL);
    IPC_sync(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_SYNC);
}

// sends the motor info from CPU2 to CPU1
static inline void ipc_sendMotorInfo(uint32_t whichVariables, void *motorVars_struct){
    if(IPC_isFlagBusyLtoR(IPC_CPU2_L_CPU1_R,IPC_DRIVER_FLAG_INFO)){
        return;
    }
    // accessing info in struct should occur here

}

// reads the motor infromation from CPU1 to CPU2
static inline void ipc_readMotorInfo(){
    if(IPC_isFlagBusyRtoL(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_INFO)){
        uint32_t command, addr, numVars;
        IPC_readCommand(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_INFO, IPC_ADDR_CORRECTION_ENABLE, &command, &addr, &numVars);
        switch(command){
            case IPC_DRIVER_CMD_UPDATED_ALL:{
                int i = 0;
                for(i = 0; i<numVars; i++){
                    //we should have some way of defining what each element is in this array
                        // PACKAGE/SEND OVER UART addr[i]
                }
            }
            case IPC_DRIVER_CMD_UPDATED_CURRENTS:{
                int i = 0;
                for(i = 0; i<numVars; i++){
                    //we should have some way of defining what each element is in this array
                    // PACKAGE/SEND OVER UART addr[i]
                }
                break;
            }
            case IPC_DRIVER_CMD_UPDATED_CONTROLS:{
                int i = 0;
                for(i = 0; i<numVars; i++){
                    //we should have some way of defining what each element is in this array
                    // PACKAGE/SEND OVER UART addr[i]
                }
                break;
            }
        }
        IPC_ackFlagRtoL(IPC_CPU2_L_CPU1_R,IPC_DRIVER_FLAG_INFO);
    }
}

// sends the current detent postion from CPU2 to CPU1, this will wait until CPU1 has read that last detent to update
static inline void ipc_sendCurrentDetent(uint32_t currentDetent){
    if(IPC_isFlagBusyLtoR(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_DETENT)){
        return;
    }
    IPC_sendCommand(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_DETENT, IPC_ADDR_CORRECTION_ENABLE, 0, 0, currentDetent);
}

// gets the current detent position from CPU2 to CPU1, returns 1 if there is, 0 if there is not
static inline uint8_t ipc_readCurrentDetent(uint32_t *newDetentToSet){
    if(IPC_isFlagBusyRtoL(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_DETENT)){
        uint32_t command, addr, newDetent;
        IPC_readCommand(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_DETENT, IPC_ADDR_CORRECTION_ENABLE, &command, &addr, &newDetent);
        IPC_ackFlagRtoL(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_DETENT);
        *newDetentToSet = newDetent;
        return 1;
    }
    return 0;
}

// sends what limit switch has been hit (or unhit), 0 for none, 1 for  one direction, 2 for antoher direction
static inline void ipc_sendLimitSwitch(uint32_t hitSwitch){
    if(IPC_isFlagBusyLtoR(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_LIMIT_SW)){
        IPC_clearFlagLtoR(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_LIMIT_SW);
    }
    IPC_sendCommand(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_LIMIT_SW, IPC_ADDR_CORRECTION_ENABLE, 0, 0, hitSwitch);
}

// checks if there is a limit switch, returns 1 if there has, 0 if there has not, and changes the passed value to the current state
static inline uint8_t ipc_readLimitSwitch(uint8_t *currentHitSwitch){
    if(IPC_isFlagBusyRtoL(IPC_CPU2_L_CPU1_R,IPC_DRIVER_FLAG_LIMIT_SW)){
        uint32_t command, addr, hitSwitch;
        IPC_readCommand(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_LIMIT_SW, IPC_ADDR_CORRECTION_ENABLE, &command, &addr, &hitSwitch);
        IPC_ackFlagRtoL(IPC_CPU2_L_CPU1_R, IPC_DRIVER_FLAG_LIMIT_SW);
        *currentHitSwitch = hitSwitch;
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
