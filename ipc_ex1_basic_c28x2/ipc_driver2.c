// ipc_driver2.c
// basic functions for IPC on CPU2
// Trevor Sribar

// inlcudes
#include ipc_driver2.h

//
// functions
//

// sends a command from CPU 2 to CPU 1
void ipc_sendCommand(){
    
}

// reads a command from CPU 1 to CPU 2
void ipc_readCommand(){
    // Send a message without message queue
    // Length of the data to be read is passed as data.
    IPC_sendCommand(IPC_CPU1_L_CPU2_R, IPC_FLAG0, IPC_ADDR_CORRECTION_ENABLE, IPC_CMD_READ_MEM, (uint32_t)readData, 10);
}

// checks if CPU 1 has acknoladged CPU 2's command
void ipc_checkAck(){
    
}