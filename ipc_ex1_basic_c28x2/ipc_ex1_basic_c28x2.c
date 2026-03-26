//#############################################################################
//
// FILE:   ipc_ex1_basic_c28x2.c
//
// TITLE:  IPC example with interrupt
//
//! This example demonstrates how to configure IPC and pass information from
//! C28x1 to C28x2 core without message queues
//! It is recommended to run the C28x1 core first, followed by the C28x2 core.
//###########################################################################

// Included Files
#include "driverlib.h"
#include "device.h"
#include "ipc_driver2.h"

// Defines
#define IPC_CMD_READ_MEM   0x1001
#define IPC_CMD_RESP       0x2001

#define TEST_PASS          0x5555
#define TEST_FAIL          0xAAAA

// Function prototypes
__interrupt void IPC_ISR0();

// globals
uint8_t interrupt_run_2;
uint32_t whileLoop_incs;
float32_t readSpeed;

// Main
void main(void)
{
    interrupt_run_2 = 0;
    whileLoop_incs = 0;
    Device_init();
    Interrupt_initModule();
    Interrupt_initVectorTable();

    // Clear any IPC flags if set already
    IPC_clearFlagLtoR(IPC_CPU2_L_CPU1_R, IPC_FLAG_ALL);

    // Enable IPC interrupts
    IPC_registerInterrupt(IPC_CPU2_L_CPU1_R, IPC_INT0, IPC_ISR0);

    EINT;
    ERTM;

    // Synchronize both the cores.
    IPC_sync(IPC_CPU2_L_CPU1_R, IPC_FLAG31);

    //
    // Loop forever. Wait for IPC interrupt
    //
    while(1){
        whileLoop_incs++;
        ipc_readMotorInfo(&readSpeed);
    }
}

// IPC ISR for Flag 0.
// C28x core sends data without message queue using Flag 0
__interrupt void IPC_ISR0()
{
    int i;
    uint32_t command, addr, data;
    bool status = false;

    // Read the command
    IPC_readCommand(IPC_CPU2_L_CPU1_R, IPC_FLAG0, IPC_ADDR_CORRECTION_ENABLE, &command, &addr, &data);

    if(command == IPC_CMD_READ_MEM)
    {
        status = true;

        // Read and compare data
        for(i=0; i<data; i++)
        {
            if(*((uint32_t *)addr + i) != i)
                status = false;
        }
    }

    // Send response to C28x core
    if(status)
    {
        IPC_sendResponse(IPC_CPU2_L_CPU1_R, TEST_PASS);
    }
    else
    {
        IPC_sendResponse(IPC_CPU2_L_CPU1_R, TEST_FAIL);
    }

    // Acknowledge the flag
    IPC_ackFlagRtoL(IPC_CPU2_L_CPU1_R, IPC_FLAG0);

    // Acknowledge the PIE interrupt.
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1);
    interrupt_run_2 = 1;
}
//
// End of File
//
