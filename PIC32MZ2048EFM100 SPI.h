//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            PIC32MZ2048EFM100   -   SPI                                                   //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------------------***FUNCTIONS LIST***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/spi/plib_spi.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/int/plib_int.h"

/*
 * LIBRARY FUNCTIONS (more can be find in the PDF):
 * 
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * |                    FUNCTION                                                    |                           DESCRIPTION                         |
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * void PLIB_SPI_Disable(SPI_MODULE_ID index);                                                                  Disables the SPI module.
 * void PLIB_SPI_Enable(SPI_MODULE_ID index);                                                                   Enables the SPI module.
 * void PLIB_SPI_FIFODisable(SPI_MODULE_ID index);                                                              Disables the SPI enhanced buffer.
 * void PLIB_SPI_FramedCommunicationDisable(SPI_MODULE_ID index);                                               Disables framed SPI support.
 * void PLIB_SPI_AudioProtocolDisable(SPI_MODULE_ID index);                                                     Audio protocol is disabled.
 * void PLIB_SPI_PinEnable(SPI_MODULE_ID index,SPI_PIN pin);                                                    Enables the selected SPI pins.
 * void PLIB_SPI_CommunicationWidthSelect(SPI_MODULE_ID index,SPI_COMMUNICATION_WIDTH width);                   Selects the data width for the SPI communication.
 * void PLIB_SPI_InputSamplePhaseSelect(SPI_MODULE_ID index,SPI_INPUT_SAMPLING_PHASE phase);                    Selects the SPI data input sample phase.
 * void PLIB_SPI_ClockPolaritySelect(SPI_MODULE_ID index,SPI_CLOCK_POLARITY polarity);                          Enables clock polarity.
 * void PLIB_SPI_OutputDataPhaseSelect(SPI_MODULE_ID index,SPI_OUTPUT_DATA_PHASE phase);                        Selects serial output data change.
 * void PLIB_SPI_BaudRateSet(SPI_MODULE_ID index,uint32_t clockFrequency,uint32_t baudRate);                    Sets the baud rate to the desired value.
 * void PLIB_SPI_MasterEnable(SPI_MODULE_ID index);                                                             Enables the SPI in Master mode.
 * void PLIB_SPI_BufferClear(SPI_MODULE_ID index);                                                              Clears the SPI buffer.
 * 
 * TRANSMIT/RECEIVE:
 * void PLIB_SPI_BufferWrite(SPI_MODULE_ID index,uint8_t data);                                                 Write the data to the SPI buffer.
 * uint8_t PLIB_SPI_BufferRead(SPI_MODULE_ID index);                                                            Returns the SPI buffer value.
 * bool PLIB_SPI_ReceiverBufferIsFull(SPI_MODULE_ID index);                                                     Returns the current status of the SPI receive buffer.
 * Example:    while(!PLIB_SPI_ReceiverBufferIsFull(SPI_MODULE_ID index));                                      - wait untill the flag sets (receive done).
 * bool PLIB_SPI_IsBusy(SPI_MODULE_ID index);                                                                   Returns the current SPI module activity status.
 * Example:    while(PLIB_SPI_IsBusy(SPI_MODULE_ID index));                                                     - wait untill the flag sets (transmit done).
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
SPI_ID_1,
SPI_ID_2,
SPI_ID_3,
SPI_ID_4
 */
/*Lists the possible 'pin':
SPI_PIN_DATA_OUT,
SPI_PIN_SLAVE_SELECT
 */
/*Lists the possible 'width':
SPI_COMMUNICATION_WIDTH_32BITS,
SPI_COMMUNICATION_WIDTH_16BITS,
SPI_COMMUNICATION_WIDTH_8BITS
 */
/*Lists the possible 'SPI_INPUT_SAMPLING_PHASE phase':
SPI_INPUT_SAMPLING_PHASE_IN_MIDDLE,
SPI_INPUT_SAMPLING_PHASE_AT_END
 */
/*Lists the possible 'polarity':
SPI_CLOCK_POLARITY_IDLE_HIGH,                       //Idle state for clock is a high level; active state is a low level
SPI_CLOCK_POLARITY_IDLE_LOW                         //Idle state for clock is a low level;  active state is a high level
 */
/*Lists the possible 'SPI_OUTPUT_DATA_PHASE phase':
SPI_OUTPUT_DATA_PHASE_ON_ACTIVE_TO_IDLE_CLOCK,      //Serial output data changes on transition from active clock state to idle clock state
SPI_OUTPUT_DATA_PHASE_ON_IDLE_TO_ACTIVE_CLOCK       //Serial output data changes on transition from idle clock state to active clock state
 */
////////////////////////////////////
//Operation modes:
#define SPI_mode_0                  0
#define SPI_mode_1                  1
#define SPI_mode_2                  2
#define SPI_mode_3                  3
////////////////////////////////////
//Operation baud rates:
#define SPI_baud_rate_50MhzMAX      50000000
#define SPI_baud_rate_25Mhz         25000000
#define SPI_baud_rate_12_5Mhz       12500000
#define SPI_baud_rate_10Mhz         10000000
#define SPI_baud_rate_6_25Mhz       6250000
#define SPI_baud_rate_5Mhz          5000000
#define SPI_baud_rate_3_125Mhz      3125000
#define SPI_baud_rate_2_5Mhz        2500000
#define SPI_baud_rate_2Mhz          2000000
#define SPI_baud_rate_1_25Mhz       1250000
#define SPI_baud_rate_1Mhz          1000000
#define SPI_baud_rate_781_25Khz     781250
#define SPI_baud_rate_625Khz        625000
#define SPI_baud_rate_500Khz        500000
#define SPI_baud_rate_400Khz        400000
#define SPI_baud_rate_312_5Khz      312500
#define SPI_baud_rate_250Khz        250000
#define SPI_baud_rate_200Khz        200000
#define SPI_baud_rate_100KhzMIN     100000
////////////////////////////////////
#define DECODER_74VHC138N_A0        P_RB13
#define DECODER_74VHC138N_A1        P_RA6
#define DECODER_74VHC138N_A2        P_RA7

#define SPI_disable_all_CS          DECODER_74VHC138N_A2=1;DECODER_74VHC138N_A1=1;DECODER_74VHC138N_A0=1;   
#define SPI_CS_1                    DECODER_74VHC138N_A2=0;DECODER_74VHC138N_A1=0;DECODER_74VHC138N_A0=0;   //MCP23S17   
#define SPI_CS_2                    DECODER_74VHC138N_A2=0;DECODER_74VHC138N_A1=0;DECODER_74VHC138N_A0=1;   //MCP4922
#define SPI_CS_3                    DECODER_74VHC138N_A2=0;DECODER_74VHC138N_A1=1;DECODER_74VHC138N_A0=0;   //25LC1024
#define SPI_CS_4                    DECODER_74VHC138N_A2=0;DECODER_74VHC138N_A1=1;DECODER_74VHC138N_A0=1;   //microSD
#define SPI_CS_5                    DECODER_74VHC138N_A2=1;DECODER_74VHC138N_A1=0;DECODER_74VHC138N_A0=0;   //ILI9341
#define SPI_CS_6                    DECODER_74VHC138N_A2=1;DECODER_74VHC138N_A1=0;DECODER_74VHC138N_A0=1;   
#define SPI_CS_7                    DECODER_74VHC138N_A2=1;DECODER_74VHC138N_A1=1;DECODER_74VHC138N_A0=0;   
////////////////////////////////////
unsigned char spi_data[];
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_SPI_INITIAL(unsigned long module,unsigned char mode,unsigned long baud_rate);
unsigned char PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(unsigned long module,unsigned char data); //Use for every device
void PIC32MZ2048EFM100_SPI_WRITE_READ_TEXT(unsigned long module,unsigned char *data);
void PIC32MZ2048EFM100_SPI_WRITE_ONLY_BYTE(unsigned long module,unsigned char data);          //Use for output device ONLY (DAC, LCD...)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_SPI_INITIAL(unsigned long module,unsigned char mode,unsigned long baud_rate)
{    
    PLIB_INT_Disable(INT_ID_0); //Disable all interrupts to the CPU

    PLIB_SPI_Disable(module);
    
    //Unused modes:
    PLIB_SPI_FIFODisable(module);                                                           
    PLIB_SPI_FramedCommunicationDisable(module);                                              
    PLIB_SPI_AudioProtocolDisable(module);                                                 
    
    PLIB_SPI_PinEnable(module,SPI_PIN_DATA_OUT);    //'SPI_PIN_SLAVE_SELECT' can 'OR' here
    
    PLIB_SPI_PinDisable(module,SPI_PIN_SLAVE_SELECT);
    
    PLIB_SPI_CommunicationWidthSelect(module,SPI_COMMUNICATION_WIDTH_8BITS);    //8 bits
    PLIB_SPI_InputSamplePhaseSelect(module,SPI_INPUT_SAMPLING_PHASE_IN_MIDDLE);
    
    switch(mode)
    {
        case SPI_mode_0:
            PLIB_SPI_ClockPolaritySelect(module,SPI_CLOCK_POLARITY_IDLE_LOW);                       //CKP bit='0'                                              
            PLIB_SPI_OutputDataPhaseSelect(module,SPI_OUTPUT_DATA_PHASE_ON_ACTIVE_TO_IDLE_CLOCK);   //CKE bit='1'
            break;
        case SPI_mode_1:
            PLIB_SPI_ClockPolaritySelect(module,SPI_CLOCK_POLARITY_IDLE_LOW);                       //CKP bit='0'      
            PLIB_SPI_OutputDataPhaseSelect(module,SPI_OUTPUT_DATA_PHASE_ON_IDLE_TO_ACTIVE_CLOCK);   //CKE bit='0'           
            break;            
        case SPI_mode_2:
            PLIB_SPI_ClockPolaritySelect(module,SPI_CLOCK_POLARITY_IDLE_HIGH);                      //CKP bit='1'       
            PLIB_SPI_OutputDataPhaseSelect(module,SPI_OUTPUT_DATA_PHASE_ON_ACTIVE_TO_IDLE_CLOCK);   //CKE bit='1'            
            break;           
        case SPI_mode_3:
            PLIB_SPI_ClockPolaritySelect(module,SPI_CLOCK_POLARITY_IDLE_HIGH);                      //CKP bit='1'       
            PLIB_SPI_OutputDataPhaseSelect(module,SPI_OUTPUT_DATA_PHASE_ON_IDLE_TO_ACTIVE_CLOCK);   //CKE bit='0'            
            break;        
    }
        
    PLIB_SPI_BaudRateSet(module,PIC_PBCLK,baud_rate);
    PLIB_SPI_MasterEnable(module);  //SPI MASTER
    PLIB_SPI_BufferClear(module);    
    //////////////////////////////////////////////
    SPI_disable_all_CS;  
    //////////////////////////////////////////////    
    PLIB_SPI_Enable(module);
    
    PLIB_INT_Enable(INT_ID_0); //Enable all interrupts to the CPU
    PLIB_INT_MultiVectorSelect(INT_ID_0);
}
unsigned char PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(unsigned long module,unsigned char data)
{
    PLIB_SPI_BufferWrite(module,data);                                                                                           
    while(!PLIB_SPI_ReceiverBufferIsFull(module));  //WAIT to Receive Done
    return(PLIB_SPI_BufferRead(module));
}
void PIC32MZ2048EFM100_SPI_WRITE_READ_TEXT(unsigned long module,unsigned char *data)
{
    unsigned long i;

    for(i=0;data[i]!='\0';i++)
    {
        spi_data[i]=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(module,data[i]);
    }

    spi_data[i]='\0';   //Sign the last bye with the 'end string'
}
void PIC32MZ2048EFM100_SPI_WRITE_ONLY_BYTE(unsigned long module,unsigned char data)   //Works with MCP4922!!!
{
    PIC32MZ2048EFM100_delay_uSECONDS(1);    //Delay ('1usec' works here with SPI baud-rate of 5MHz)
    PLIB_SPI_BufferWrite(module,data); 
    while(PLIB_SPI_IsBusy(module));     //Wait to all transmits done
    PIC32MZ2048EFM100_delay_uSECONDS(1);    //Delay ('1usec' works here with SPI baud-rate of 5MHz)
    PLIB_SPI_BufferRead(module);        //Read to clear the buffer (reset)
}