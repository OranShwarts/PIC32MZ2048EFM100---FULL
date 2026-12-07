//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            PIC32MZ2048EFM100   -   I2C                                                   //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------------------***FUNCTIONS LIST***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/i2c/plib_i2c.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/int/plib_int.h"

/*
 * LIBRARY FUNCTIONS (more can be find in the PDF):
 * 
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * |                    FUNCTION                                                    |                           DESCRIPTION                         |
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * void PLIB_I2C_Disable(I2C_MODULE_ID index);              Disables the specified I2C module
 * void PLIB_I2C_Enable(I2C_MODULE_ID index);               Enables the specified I2C module
 * void PLIB_I2C_GeneralCallDisable(I2C_MODULE_ID index);   Disables the I2C module from recognizing the general call address
 * void PLIB_I2C_HighFrequencyEnable(I2C_MODULE_ID index);  Enables the I2C module to use high frequency (400 kHz or 1 MHz) signaling
 * void PLIB_I2C_IPMIDisable(I2C_MODULE_ID index);          Disables the I2C module's support for the IPMI specification
 * void PLIB_I2C_SMBDisable(I2C_MODULE_ID index);           Disable the I2C module support for SMBus electrical signaling levels
 * void PLIB_I2C_ArbitrationLossClear(I2C_MODULE_ID index); Clears the arbitration loss status flag
 * bool PLIB_I2C_ArbitrationLossHasOccurred(I2C_MODULE_ID index);   Identifies if bus arbitration has been lost
 * Example:    if(PLIB_I2C_ArbitrationLossHasOccurred(I2C_MODULE_ID index));                           
 * bool PLIB_I2C_BusIsIdle(I2C_MODULE_ID index);                                                     Returns the current status of the SPI receive buffer
 * Example:    while(!PLIB_I2C_BusIsIdle(I2C_MODULE_ID index));                                      - wait untill it is safe to start a master transfer
 * bool PLIB_I2C_StartWasDetected(I2C_MODULE_ID index);     Identifies when a Start condition has been detected
 * Example:    while(PLIB_I2C_StartWasDetected(I2C_MODULE_ID index));                                      - wait untill Start Condition complete
 * bool PLIB_I2C_StopWasDetected(I2C_MODULE_ID index);     Identifies when a Stop condition has been detected
 * Example:    while(PLIB_I2C_StopWasDetected(I2C_MODULE_ID index));                                      - wait untill Stop Condition complete 
 * void PLIB_I2C_BaudRateSet(I2C_MODULE_ID index,uint32_t clockFrequencyHz,I2C_BAUD_RATE baudRate);     Sets the desired baud rate
 * 
 * Master control:
 * void PLIB_I2C_MasterReceiverClock1Byte(I2C_MODULE_ID index); Drives the bus clock to receive 1 byte of data from a slave device
 * void PLIB_I2C_MasterStart(I2C_MODULE_ID index);              Sends an I2C Start condition on the I2C bus in Master mode
 * void PLIB_I2C_MasterStartRepeat(I2C_MODULE_ID index);        Sends a repeated Start condition during an ongoing transfer in Master mode
 * void PLIB_I2C_MasterStop(I2C_MODULE_ID index);               Sends an I2C Stop condition to terminate a transfer in Master mode
 * 
 * Transmitter Control:
 * bool PLIB_I2C_TransmitterByteHasCompleted(I2C_MODULE_ID index);  Detects whether the module has finished transmitting the most recent byte
 * Example:    while(!PLIB_I2C_TransmitterByteHasCompleted(I2C_MODULE_ID index));    - wait untill transmitter has completed sending the data byte
 * 
 * 
 * 
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*Lists the possible 'index':
I2C_ID_1,
I2C_ID_2,
I2C_ID_3,
I2C_ID_4,
I2C_ID_5
*/

////////////////////////////////////
//Actions:
#define I2C_action_START            1
#define I2C_action_RESTART          2
#define I2C_action_STOP             3
////////////////////////////////////
//Operation baud rates:
#define I2C_baud_rate_1Mhz          1000000
#define I2C_baud_rate_400Khz        400000
#define I2C_baud_rate_100Khz        100000      
////////////////////////////////////
#define I2C_WRITE                   0x00
#define I2C_READ                    0x01
////////////////////////////////////
#define I2C_NACK                    1
#define I2C_ACK                     0
////////////////////////////////////
unsigned char i2c_data[];
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_I2C_INITIAL(unsigned long module,unsigned long baud_rate);
void PIC32MZ2048EFM100_I2C_START(unsigned long module);                                         
void PIC32MZ2048EFM100_I2C_RESTART(unsigned long module);                                       
void PIC32MZ2048EFM100_I2C_STOP_with_250msec_DELAY(unsigned long module);   //For MCP7940N
void PIC32MZ2048EFM100_I2C_STOP_with_10msec_DELAY(unsigned long module);    //For 24FC1026
void PIC32MZ2048EFM100_I2C_WRITE(unsigned long module,unsigned char data);                           
void PIC32MZ2048EFM100_I2C_ADDRESS(unsigned long module,unsigned char address,unsigned char mode);  
unsigned char PIC32MZ2048EFM100_I2C_READ(unsigned long module,unsigned char ack);                   
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_I2C_INITIAL(unsigned long module,unsigned long baud_rate)
{    
    PLIB_INT_Disable(INT_ID_0); //Disable all interrupts to the CPU

    PLIB_I2C_Disable(module);
    
    PLIB_I2C_GeneralCallDisable(module);
    PLIB_I2C_IPMIDisable(module);
    PLIB_I2C_ReservedAddressProtectEnable(module);
    PLIB_I2C_SlaveClockStretchingDisable(module);
    PLIB_I2C_SMBDisable(module);
    
    PLIB_I2C_StartClear(module);
    PLIB_I2C_StopClear(module);       

    //Baud rate
    switch(baud_rate)
    {
        case I2C_baud_rate_100Khz:  PLIB_I2C_HighFrequencyDisable(module);  break;
        case I2C_baud_rate_400Khz:  PLIB_I2C_HighFrequencyEnable(module);   break;        
    }
       
    PLIB_I2C_BaudRateSet(module,PIC_PBCLK,baud_rate);
 
    PLIB_I2C_Enable(module);

    PLIB_INT_Enable(INT_ID_0); //Enable all interrupts to the CPU
    PLIB_INT_MultiVectorSelect(INT_ID_0);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***I2C 2 START***  ///////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_I2C_START(unsigned long module)
{
    while(!PLIB_I2C_BusIsIdle(module));

    PLIB_I2C_MasterStart(module);
    while(!PLIB_I2C_StartWasDetected(module));
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***I2C 2 RESTART***  /////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_I2C_RESTART(unsigned long module)
{
    while(!PLIB_I2C_BusIsIdle(module));
    
    PLIB_I2C_MasterStartRepeat(module);  
    while(!PLIB_I2C_StartWasDetected(module));  //Wait to RESTART finish
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***I2C 2 STOP***  ////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_I2C_STOP_with_250msec_DELAY(unsigned long module)
{
    while(!PLIB_I2C_BusIsIdle(module));
    
    PLIB_I2C_MasterStop(module);   
    while(!PLIB_I2C_StopWasDetected(module));

    PIC32MZ2048EFM100_delay_mSECONDS(250);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***I2C 2 STOP***  ////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_I2C_STOP_with_10msec_DELAY(unsigned long module)
{
    while(!PLIB_I2C_BusIsIdle(module));
    
    PLIB_I2C_MasterStop(module);   
    while(!PLIB_I2C_StopWasDetected(module));

    PIC32MZ2048EFM100_delay_mSECONDS(10);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***I2C 2 WRITE***  ///////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_I2C_WRITE(unsigned long module,unsigned char data)
{
    while(!PLIB_I2C_BusIsIdle(module));
    
    PLIB_I2C_TransmitterByteSend(module,data);
    while(!PLIB_I2C_TransmitterByteHasCompleted(module));  //Wait to transmit complete (8 bits data+ACK)
    if(PLIB_I2C_TransmitterByteWasAcknowledged(module))  //ACK - good
    {
        //printf("\rACK");
    }
    else   //NACK - error
    {
        //printf("\rNACK");
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***I2C 2 ADDRESS***  /////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_I2C_ADDRESS(unsigned long module,unsigned char address,unsigned char mode)
{
    unsigned char l_address;

    l_address=address<<1;
    l_address=address;
    l_address+=mode;
    PIC32MZ2048EFM100_I2C_WRITE(module,l_address);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***I2C 2 READ***  ////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char PIC32MZ2048EFM100_I2C_READ(unsigned long module,unsigned char ack)
{
    /*
     * Read data from slave:
     * 'ack' should be 1 if there is going to be more data read
     * 'ack' should be 0 if this is the last byte of data read
    */
    unsigned char data;

    while(!PLIB_I2C_BusIsIdle(module));

    PLIB_I2C_MasterReceiverClock1Byte(module);   
    while(!PLIB_I2C_ReceivedByteIsAvailable(module));
    data=PLIB_I2C_ReceivedByteGet(module);     
    if(ack==I2C_ACK)                         
    {
        PLIB_I2C_ReceivedByteAcknowledge(module,true);   //Ack + send acknowledge sequence
    }
    else
    {
        PLIB_I2C_ReceivedByteAcknowledge(module,false);  //NAck + send acknowledge sequence
    }
    
    while((!PLIB_I2C_ReceiverByteAcknowledgeHasCompleted(module)));  

    return data;    
}
