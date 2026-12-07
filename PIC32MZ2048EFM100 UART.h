//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            PIC32MZ2048EFM100   -   UART                                                  //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * There are 2 ways to use UART: polling or interrupts.
 * Polling - are the 4 functions 'WRITE BYTE', 'WRITE TEXT', 'READ BYTE', 'READ TEXT'.
 * Interrupts - (RECEIVE + ERROR only!) in the 'UART' initial function we set the interrupts, and whan an interrupt occure, 
 * the CPU goes to the ISR function. Also, we can check the key received anytime and everywhere on the code,
 * when checking the 'uart_1_data[0]' (the variable that keep the key).
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------------------***FUNCTIONS LIST***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/usart/plib_usart.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/int/plib_int.h"

#include "stdio.h"
/*
 * LIBRARY FUNCTIONS (more can be find in the PDF):
 * 
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * |                    FUNCTION                                                    |                           DESCRIPTION                         |
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * void PLIB_USART_Disable(USART_MODULE_ID index);                                                              Disables the specific USART module.
 * void PLIB_USART_Enable(USART_MODULE_ID index);                                                               Enables the specific USART module.
 * void PLIB_USART_BaudRateSet(USART_MODULE_ID index,uint32_t clockFrequency,uint32_t baudRate);                Sets the baud rate to the desired value.
 * void PLIB_USART_LineControlModeSelect(USART_MODULE_ID index,USART_LINECONTROL_MODE dataFlowConfig);          Sets the data flow configuration.
 * void PLIB_USART_OperationModeSelect(USART_MODULE_ID index,USART_OPERATION_MODE operationmode);               Configures the operation mode of the USART module.
 * 
 * TRANSMITTER:
 * void PLIB_USART_TransmitterDisable(USART_MODULE_ID index);                                                   Disables the specific USART module transmitter.
 * void PLIB_USART_TransmitterEnable(USART_MODULE_ID index);                                                    Enables the specific USART module transmitter.
 * bool PLIB_USART_TransmitterBufferIsFull(USART_MODULE_ID index);                                              Gets the transmit buffer full status.
 * Example:    while(PLIB_USART_TransmitterBufferIsFull(USART_MODULE_ID index));                                - wait while the transmit buffer is full.
 * bool PLIB_USART_TransmitterIsEmpty(USART_MODULE_ID index);                                                   Gets the transmit shift register empty status.
 * Example:    while(!PLIB_USART_TransmitterIsEmpty(USART_MODULE_ID index));                                    - wait while the transmit shift register is not empty. (WATCH FOR '!')
 * void PLIB_USART_TransmitterByteSend(USART_MODULE_ID index,int8_t data);                                      Data to be transmitted in the Byte mode.
 * INT:
 * void PLIB_USART_TransmitterInterruptModeSelect(USART_MODULE_ID index,USART_TRANSMIT_INTR_MODE fifolevel);    Sets the USART transmitter interrupt mode.
 * 
 * RECEIVER:
 * void PLIB_USART_ReceiverDisable(USART_MODULE_ID index);                                                      Disables the USART receiver.
 * void PLIB_USART_ReceiverEnable(USART_MODULE_ID index);                                                       Enables the USART receiver.
 * bool PLIB_USART_ReceiverOverrunHasOccurred(USART_MODULE_ID index); Identifies if there was a receiver overrun error.
 * Example:    if(PLIB_USART_ReceiverOverrunHasOccurred(USART_MODULE_ID index));                                - if there was an overflowed.
 * void PLIB_USART_ReceiverOverrunErrorClear(USART_MODULE_ID index);                                            Clears a USART overrun error.
 * bool PLIB_USART_ReceiverFramingErrorHasOccurred(USART_MODULE_ID index);                                      Gets the framing error status.
 * Example:    if(!PLIB_USART_ReceiverFramingErrorHasOccurred(USART_MODULE_ID index));                          - if there was a fram error. (WATCH FOR '!')
 * bool PLIB_USART_ReceiverParityErrorHasOccurred(USART_MODULE_ID index);                                       Gets the parity error status.
 * Example:    if(!PLIB_USART_ReceiverParityErrorHasOccurred(USART_MODULE_ID index));                           - if there was a parity error. (WATCH FOR '!')
 * bool PLIB_USART_ReceiverDataIsAvailable(USART_MODULE_ID index);                                              Identifies if the receive data is available for the specified USART module.
 * Example:    while(PLIB_USART_ReceiverDataIsAvailable(USART_MODULE_ID index));                                - wait untill the data is available.
 * int8_t PLIB_USART_ReceiverByteReceive(USART_MODULE_ID index);                                                Data to be received in the Byte mode. 
 * INT:
 * void PLIB_USART_ReceiverInterruptModeSelect(USART_MODULE_ID index,USART_RECEIVE_INTR_MODE interruptMode);    Sets the USART receiver FIFO level.
 * 
 * From 'INTERRUPTS DRIVER':
 * void PLIB_INT_Disable(INT_MODULE_ID index);                                                                  Disables the generation of interrupts to the CPU.
 * void PLIB_INT_Enable(INT_MODULE_ID index);                                                                   Enables the generation of interrupts to the CPU.
 * void PLIB_INT_MultiVectorSelect(INT_MODULE_ID index);                                                        Configures the Interrupt Controller for Multiple Vector mode.
 * void PLIB_INT_SourceEnable(INT_MODULE_ID index, INT_SOURCE source);                                          Enables the interrupt source.
 * void PLIB_INT_SourceFlagClear(INT_MODULE_ID index, INT_SOURCE source);                                       Clears the status of the interrupt flag for the selected source.
 * bool PLIB_INT_SourceFlagGet(INT_MODULE_ID index, INT_SOURCE source);                                         Returns the status of the interrupt flag for the selected source.
 * Example:    if(PLIB_INT_SourceFlagGet(INT_ID_0, INT_SOURCE_TIMER_1));                                        - wait untill the flag sets.
 * void PLIB_INT_VectorPrioritySet(INT_MODULE_ID index,INT_VECTOR vector,INT_PRIORITY_LEVEL priority);          Sets the priority of the interrupt vector.
 * void PLIB_INT_VectorSubPrioritySet(INT_MODULE_ID index,INT_VECTOR vector,INT_SUBPRIORITY_LEVEL subPriority); Sets the sub-priority of the interrupt vector.   
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*Lists the possible 'index':
USART_ID_1,
USART_ID_2,
USART_ID_3,
USART_ID_4,
USART_ID_5,
USART_ID_6
 */
/*Lists the possible 'dataFlowConfig':
USART_8N1,      -8 Data Bits, No Parity, one Stop Bit
USART_8E1,      -8 Data Bits, Even Parity, 1 stop bit
USART_8O1,      -8 Data Bits, odd Parity, 1 stop bit
USART_8N2,      -8 Data Bits, No Parity,two Stop Bits
USART_8E2,      -8 Data Bits, Even Parity, 2 stop bits
USART_8O2       -8 Data Bits, odd Parity, 2 stop bits
 */
/*Lists the possible 'operationmode':
USART_ENABLE_TX_RX_USED
 */
/*Lists the possible 'fifolevel':
USART_TRANSMIT_FIFO_EMPTY,      -Interrupt when the transmit buffer becomes empty
USART_TRANSMIT_FIFO_IDLE,       -Interrupt when all characters are transmitted
USART_TRANSMIT_FIFO_NOT_FULL    -Interrupt when at least one location is empty in the transmit buffer
 */
/*Lists the possible 'interruptMode':
USART_RECEIVE_FIFO_HALF_FULL,   -Interrupt when receive buffer is half full
USART_RECEIVE_FIFO_3B4FULL,     -Interrupt when receive buffer is 3/4 full
USART_RECEIVE_FIFO_ONE_CHAR     -Interrupt when a character is received
 */

/////////////////////////////////////////////
/*
 * UART baud-rate with HYPERTERMINAL:
 * 110
 * 300
 * 1200
 * 2400
 * 9600
 * 19200
 * 38400
 * 57600
 * 115200
 * UART baud-rate with devices:
 * 125000
 * 200000
 * 250000
 * 500000
 * 1000000
 * 1250000
 * 2500000
 * 5000000
 * 12500000
 * 25000000 //25Mbps max speed
 */
//////////////////////////
#define UART_POLLING                1
#define UART_USE_INT                2
/////////////////////////
/*Set here the pins for MAX399 ,to select one of the ports*/
#define UART_MAX399_A0_pin          P_RB14
#define UART_MAX399_A1_pin          P_RB15
////////////
/*
 * When using UART4, use one of the 4 commands to select a port,
 * than use the UART function as normal.
 */
#define UART_MAX399_choose_PORT_1   UART_MAX399_A1_pin=0;UART_MAX399_A0_pin=0;
#define UART_MAX399_choose_PORT_2   UART_MAX399_A1_pin=0;UART_MAX399_A0_pin=1;
#define UART_MAX399_choose_PORT_3   UART_MAX399_A1_pin=1;UART_MAX399_A0_pin=0;
#define UART_MAX399_choose_PORT_4   UART_MAX399_A1_pin=1;UART_MAX399_A0_pin=1;
/////////////////////////
unsigned char uart_data[];
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_UART_INITIAL(unsigned long module,unsigned char mode,unsigned long baud_rate);
void PIC32MZ2048EFM100_UART_WRITE_BYTE(unsigned long module,unsigned char data);
void PIC32MZ2048EFM100_UART_WRITE_TEXT(unsigned long module,unsigned char *data);
unsigned char PIC32MZ2048EFM100_UART_READ_BYTE(unsigned long module);
void PIC32MZ2048EFM100_UART_READ_TEXT(unsigned long module,unsigned long limit);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_UART_INITIAL(unsigned long module,unsigned char mode,unsigned long baud_rate)
{    
    PLIB_INT_Disable(INT_ID_0); //Disable all interrupts to the CPU

    PLIB_USART_Disable(module);
    PLIB_USART_TransmitterDisable(module);
    PLIB_USART_ReceiverDisable(module);
    
    PLIB_USART_BaudRateSet(module,PIC_PBCLK,baud_rate);  //Baud-rate
    PLIB_USART_OperationModeSelect(module,USART_ENABLE_TX_RX_USED); //TX and RX pins are used by USART module
    PLIB_USART_LineControlModeSelect(module,USART_8N1); //8 Data Bits, No Parity, one Stop Bit
    
    if(mode==UART_USE_INT)
    {
        switch(module)
        {
            case USART_ID_2:
                /*Receive interrupt*/
                PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_USART_2_RECEIVE);         
                PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_USART_2_RECEIVE);
                PLIB_USART_ReceiverInterruptModeSelect(USART_ID_2,USART_RECEIVE_FIFO_ONE_CHAR);     //Mode
                /*Error interrupt*/
                PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_USART_2_ERROR);
                PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_USART_2_ERROR);

                PLIB_INT_VectorPrioritySet(INT_ID_0,_UART2_RX_VECTOR,INT_PRIORITY_LEVEL1);          
                PLIB_INT_VectorSubPrioritySet(INT_ID_0,_UART2_RX_VECTOR,INT_SUBPRIORITY_LEVEL0);
                PLIB_INT_VectorPrioritySet(INT_ID_0,_UART2_FAULT_VECTOR,INT_PRIORITY_LEVEL1);          
                PLIB_INT_VectorSubPrioritySet(INT_ID_0,_UART2_FAULT_VECTOR,INT_SUBPRIORITY_LEVEL0);                
                break;
            case USART_ID_4:
                /*Receive interrupt*/
                PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_USART_4_RECEIVE);         
                PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_USART_4_RECEIVE);
                PLIB_USART_ReceiverInterruptModeSelect(USART_ID_4,USART_RECEIVE_FIFO_ONE_CHAR);     //Mode
                /*Error interrupt*/
                PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_USART_4_ERROR);
                PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_USART_4_ERROR);

                PLIB_INT_VectorPrioritySet(INT_ID_0,_UART4_RX_VECTOR,INT_PRIORITY_LEVEL1);          
                PLIB_INT_VectorSubPrioritySet(INT_ID_0,_UART4_RX_VECTOR,INT_SUBPRIORITY_LEVEL0);
                PLIB_INT_VectorPrioritySet(INT_ID_0,_UART4_FAULT_VECTOR,INT_PRIORITY_LEVEL1);          
                PLIB_INT_VectorSubPrioritySet(INT_ID_0,_UART4_FAULT_VECTOR,INT_SUBPRIORITY_LEVEL0); 
                break;
        } 
    }
    
    PLIB_USART_TransmitterEnable(module);
    PLIB_USART_ReceiverEnable(module);
    PLIB_USART_Enable(module);    
      
    PLIB_INT_Enable(INT_ID_0); //Enable all interrupts to the CPU
    PLIB_INT_MultiVectorSelect(INT_ID_0);
    
    if(module==USART_ID_2)//Set for UART1 or UART2
    {
        __XC_UART = 2;  //For 'printf' command, can be '1'(UART_1) or '2'(UART_2)
    }
}
void PIC32MZ2048EFM100_UART_WRITE_BYTE(unsigned long module,unsigned char data)
{
    /*Wait while the transmit buffer is full + the transmit shift register is not empty*/
    while(PLIB_USART_TransmitterBufferIsFull(module) && !PLIB_USART_TransmitterIsEmpty(module));
    
    PLIB_USART_TransmitterByteSend(module,data);  //Transmit the data (byte)
}
void PIC32MZ2048EFM100_UART_WRITE_TEXT(unsigned long module,unsigned char *data)
{
    unsigned long i;

    for(i=0;data[i]!='\0';i++)  //Does this routin until the string ends
    {
        PIC32MZ2048EFM100_UART_WRITE_BYTE(module,data[i]);
    }
}
unsigned char PIC32MZ2048EFM100_UART_READ_BYTE(unsigned long module)
{
    unsigned char data;
    
    if(PLIB_USART_ReceiverOverrunHasOccurred(module));  //Receive buffer has overflowed
    {
        PLIB_USART_ReceiverOverrunErrorClear(module);   //Clear flag
    }

    /*Check if framing error has NOT been detected + parity error has NOT been detected*/
    if(!PLIB_USART_ReceiverFramingErrorHasOccurred(module) && !PLIB_USART_ReceiverParityErrorHasOccurred(module))  
    {
        while(!PLIB_USART_ReceiverDataIsAvailable(module));//Wait untill the data is available         
        data=PLIB_USART_ReceiverByteReceive(module);
        return data; //There is data!
    }
    else
    {
        //Can be every sign you want:
        return '\0';   //Error (no data!)
    }   
}
void PIC32MZ2048EFM100_UART_READ_TEXT(unsigned long module,unsigned long limit)
{
    unsigned char end_flag=0;
    unsigned long i;

    for(i=0;i<limit;i++)    //Does this routin until the limit
    {
        uart_data[i]=PIC32MZ2048EFM100_UART_READ_BYTE(module);
        if(uart_data[i]==13)    //'13'-'ENTER' on pc keyboard (ascii)!
        {
            uart_data[i]='\0';    //The last place in the arr
            end_flag=1; //No need to sign the last place on arr with '\0', it's already done
            i=limit;    //Stop receiving chars
        }
    }
    
    if(end_flag==0) //Need to sign the last place on arr with '\0'
    {
        uart_data[i]='\0';    //The last place in the arr    
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void __ISR(_UART2_RX_VECTOR,ipl1AUTO) _IntHandlerDrvUsartReceiveInstance0(void)
{
    /*************************************************************************************************/
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    /*************************************************************************************************/
    
    if(PLIB_INT_SourceFlagGet(INT_ID_0,INT_SOURCE_USART_2_RECEIVE))
    {        
        if(PLIB_USART_ReceiverDataIsAvailable(USART_ID_2))
        {
            uart_data[0]=PLIB_USART_ReceiverByteReceive(USART_ID_2);
        
            if(uart_data[0]=='A')
            {
                PIC32MZ2048EFM100_UART_WRITE_TEXT(USART_ID_2,"\rYOU PRESSED A");
            }
            if(uart_data[0]=='B')
            {
                PIC32MZ2048EFM100_UART_WRITE_TEXT(USART_ID_2,"\rYOU PRESSED B");
            } 
        }
    }

    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_USART_2_RECEIVE);
}
void __ISR(_UART2_FAULT_VECTOR,ipl1AUTO) _IntHandlerDrvUsartErrorInstance0(void)
{
    /*************************************************************************************************/
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    /*************************************************************************************************/
    
    if(PLIB_INT_SourceFlagGet(INT_ID_0,INT_SOURCE_USART_2_ERROR))
    {
        PLIB_USART_ReceiverOverrunErrorClear(USART_ID_2);   //Clear flag   
    }    
    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_USART_2_ERROR);
}
void __ISR(_UART4_RX_VECTOR,ipl1AUTO) _IntHandlerDrvUsartReceiveInstance1(void)
{
    /*************************************************************************************************/
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    /*************************************************************************************************/

    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_USART_4_RECEIVE);
}
void __ISR(_UART4_FAULT_VECTOR,ipl1AUTO) _IntHandlerDrvUsartErrorInstance1(void)
{
    /*************************************************************************************************/
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    /*************************************************************************************************/
    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_USART_4_ERROR);
}