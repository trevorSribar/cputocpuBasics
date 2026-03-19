// ipc_driver2.h
// basic functions for IPC on CPU2
// Trevor Sribar

#ifndef IPC_DRIVER_H
#define IPC_DRIVER_H

// inlcudes
#include "driverlib.h"
#include "device.h"

// defines
#define IPC_DRIVER_SYNC_FLAG IPC_FLAG31

//
// functions
//

// calls a simple HAL function that syncronises the processors
static inline void ipc_syncProcessors(){
    IPC_clearFlagLtoR(IPC_CPU1_L_CPU2_R, IPC_FLAG_ALL);
    IPC_sync(IPC_CPU2_L_CPU1_R, IPC_DRIVER_SYNC_FLAG);
}

// sends a command from CPU 2 to CPU 1
static inline void ipc_sendCommand(){
    
}

// reads a command from CPU 1 to CPU 2
static inline void ipc_readCommand();

// checks if CPU 1 has acknoladged CPU 2's command
static inline void ipc_checkAck();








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