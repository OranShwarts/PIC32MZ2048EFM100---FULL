//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                          PIC32MZ2048EFM100   -   PERIPHERAL PIN SELECT                                   //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------------------***FUNCTIONS LIST***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/ports/plib_ports.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/devcon/plib_devcon.h"
/*
 * LIBRARY FUNCTIONS (more can be find in the PDF):
 * 
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * |                    FUNCTION                                                    |                           DESCRIPTION                         |
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * void PLIB_PORTS_RemapInput(PORTS_MODULE_ID index,PORTS_REMAP_INPUT_FUNCTION inputFunction,PORTS_REMAP_INPUT_PIN remapInputPin);      Input function remapping.
 * void PLIB_PORTS_RemapOutput(PORTS_MODULE_ID index,PORTS_REMAP_OUTPUT_FUNCTION outputFunction,PORTS_REMAP_OUTPUT_PIN remapOutputPin); Output function remapping.
 * 
 * From 'DEVICE CONTROL DRIVER':
 * void PLIB_DEVCON_SystemUnlock(DEVCON_ID_0);                                                                                          Executes the system unlock sequence.
 * void PLIB_DEVCON_SystemLock(DEVCON_MODULE_ID index);                                                                                 Executes the system lock sequence.
 * void PLIB_DEVCON_DeviceRegistersUnlock(DEVCON_MODULE_ID index,DEVCON_REGISTER_SET registersToLock);                                  Unlocks device module registers, allowing modifications to the registers.
 * void PLIB_DEVCON_DeviceRegistersLock(DEVCON_MODULE_ID index,DEVCON_REGISTER_SET registersToLock);                                    Locks device module registers, preventing modifications to the registers.

*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*Lists the possible 'index':
PORTS_ID_0
 */
/*Lists the possible 'inputFunction':
INPUT_FUNC_INT1,
INPUT_FUNC_INT2,
INPUT_FUNC_INT3,
INPUT_FUNC_INT4,
INPUT_FUNC_T2CK,
INPUT_FUNC_T3CK,
INPUT_FUNC_T4CK,
INPUT_FUNC_T5CK,
INPUT_FUNC_T6CK,
INPUT_FUNC_T7CK,
INPUT_FUNC_T8CK,
INPUT_FUNC_T9CK,
INPUT_FUNC_IC1,
INPUT_FUNC_IC2,
INPUT_FUNC_IC3,
INPUT_FUNC_IC4,
INPUT_FUNC_IC5,
INPUT_FUNC_IC6,
INPUT_FUNC_IC7,
INPUT_FUNC_IC8,
INPUT_FUNC_IC9,
INPUT_FUNC_OCFA,
INPUT_FUNC_OCFB,
INPUT_FUNC_U1RX,
INPUT_FUNC_U1CTS,
INPUT_FUNC_U2RX,
INPUT_FUNC_U2CTS,
INPUT_FUNC_U3RX,
INPUT_FUNC_U3CTS,
INPUT_FUNC_U4RX,
INPUT_FUNC_U4CTS,
INPUT_FUNC_U5RX,
INPUT_FUNC_U5CTS,
INPUT_FUNC_U6RX,
INPUT_FUNC_U6CTS,
INPUT_FUNC_SDI1,
INPUT_FUNC_SS1,
INPUT_FUNC_SDI2,
INPUT_FUNC_SS2,
INPUT_FUNC_SDI3,
INPUT_FUNC_SS3,
INPUT_FUNC_SDI4,
INPUT_FUNC_SS4,
INPUT_FUNC_SDI5,
INPUT_FUNC_SS5,
INPUT_FUNC_SDI6,
INPUT_FUNC_SS6,
INPUT_FUNC_C1RX,
INPUT_FUNC_C2RX,
INPUT_FUNC_REFCLKI1,
INPUT_FUNC_REFCLKI3,
INPUT_FUNC_REFCLKI4
 */
/*Lists the possible 'remapInputPin':
INPUT_PIN_RPD2,
INPUT_PIN_RPG8,
INPUT_PIN_RPF4,
INPUT_PIN_RPD10,
INPUT_PIN_RPF1,
INPUT_PIN_RPB9,
INPUT_PIN_RPB10,
INPUT_PIN_RPC14,
INPUT_PIN_RPB5,
INPUT_PIN_RPC1,
INPUT_PIN_RPD14,
INPUT_PIN_RPG1,
INPUT_PIN_RPA14,
INPUT_PIN_RPD6,
INPUT_PIN_RPD3,
INPUT_PIN_RPG7,
INPUT_PIN_RPF5,
INPUT_PIN_RPD11,
INPUT_PIN_RPF0,
INPUT_PIN_RPB1,
INPUT_PIN_RPE5,
INPUT_PIN_RPC13,
INPUT_PIN_RPB3,
INPUT_PIN_RPC4,
INPUT_PIN_RPD15,
INPUT_PIN_RPG0,
INPUT_PIN_RPA15,
INPUT_PIN_RPD7,
INPUT_PIN_RPD9,
INPUT_PIN_RPG6,
INPUT_PIN_RPB8,
INPUT_PIN_RPB15,
INPUT_PIN_RPD4,
INPUT_PIN_RPB0,
INPUT_PIN_RPE3,
INPUT_PIN_RPB7,
INPUT_PIN_RPF12,
INPUT_PIN_RPD12,
INPUT_PIN_RPF8,
INPUT_PIN_RPC3,
INPUT_PIN_RPE9,
INPUT_PIN_RPD1,
INPUT_PIN_RPG9,
INPUT_PIN_RPB14,
INPUT_PIN_RPD0,
INPUT_PIN_RPB6,
INPUT_PIN_RPD5,
INPUT_PIN_RPB2,
INPUT_PIN_RPF3,
INPUT_PIN_RPF13,
INPUT_PIN_NC,
INPUT_PIN_RPF2,
INPUT_PIN_RPC2,
INPUT_PIN_RPE8,
INPUT_PIN_RPF7,
INPUT_PIN_RPD8,
INPUT_PIN_RPA0,
INPUT_PIN_RPB4,
INPUT_PIN_RPC7,
INPUT_PIN_RPC0,
INPUT_PIN_RPC5,
INPUT_PIN_RPA1,
INPUT_PIN_RPB11,
INPUT_PIN_RPA8,
INPUT_PIN_RPC8,
INPUT_PIN_RPA9,
INPUT_PIN_RPA2,
INPUT_PIN_RPA4,
INPUT_PIN_RPB13,
INPUT_PIN_RPC6,
INPUT_PIN_RPA3,
INPUT_PIN_RPC9
 */
/*Lists the possible 'outputFunction':
OUTPUT_FUNC_U3TX,
OUTPUT_FUNC_U4RTS,
OUTPUT_FUNC_SDO1,
OUTPUT_FUNC_SDO2,
OUTPUT_FUNC_SDO3,
OUTPUT_FUNC_SDO5,
OUTPUT_FUNC_SS6,
OUTPUT_FUNC_OC3,
OUTPUT_FUNC_OC6,
OUTPUT_FUNC_REFCLKO4,
OUTPUT_FUNC_C2OUT,
OUTPUT_FUNC_C1TX,
OUTPUT_FUNC_U1TX,
OUTPUT_FUNC_U2RTS,
OUTPUT_FUNC_U5TX,
OUTPUT_FUNC_U6RTS,
OUTPUT_FUNC_SDO4,
OUTPUT_FUNC_OC4,
OUTPUT_FUNC_OC7,
OUTPUT_FUNC_REFCLKO1,
OUTPUT_FUNC_U3RTS,
OUTPUT_FUNC_U4TX,
OUTPUT_FUNC_U6TX,
OUTPUT_FUNC_SS1,
OUTPUT_FUNC_SS3,
OUTPUT_FUNC_SS4,
OUTPUT_FUNC_SS5,
OUTPUT_FUNC_SDO6,
OUTPUT_FUNC_OC5,
OUTPUT_FUNC_OC8,
OUTPUT_FUNC_C1OUT,
OUTPUT_FUNC_REFCLKO3,
OUTPUT_FUNC_U1RTS,
OUTPUT_FUNC_U2TX,
OUTPUT_FUNC_U5RTS,
OUTPUT_FUNC_SS2,
OUTPUT_FUNC_OC2,
OUTPUT_FUNC_OC1,
OUTPUT_FUNC_OC9,
OUTPUT_FUNC_C2TX,
OUTPUT_FUNC_C3OUT,
OUTPUT_FUNC_REFCLKO
 */
/*Lists the possible 'remapOutputPin':
OUTPUT_PIN_RPA0,
OUTPUT_PIN_RPA1,
OUTPUT_PIN_RPA2,
OUTPUT_PIN_RPA3,
OUTPUT_PIN_RPA4,
OUTPUT_PIN_RPA8,
OUTPUT_PIN_RPA9,
OUTPUT_PIN_RPA14,
OUTPUT_PIN_RPA15,
OUTPUT_PIN_RPB0,
OUTPUT_PIN_RPB1,
OUTPUT_PIN_RPB2,
OUTPUT_PIN_RPB3,
OUTPUT_PIN_RPB4,
OUTPUT_PIN_RPB5,
OUTPUT_PIN_RPB6,
OUTPUT_PIN_RPB7,
OUTPUT_PIN_RPB8,
OUTPUT_PIN_RPB9,
OUTPUT_PIN_RPB10,
OUTPUT_PIN_RPB11,
OUTPUT_PIN_RPB13,
OUTPUT_PIN_RPB14,
OUTPUT_PIN_RPB15,
OUTPUT_PIN_RPC0,
OUTPUT_PIN_RPC1,
OUTPUT_PIN_RPC2,
OUTPUT_PIN_RPC3,
OUTPUT_PIN_RPC4,
OUTPUT_PIN_RPC5,
OUTPUT_PIN_RPC6,
OUTPUT_PIN_RPC7,
OUTPUT_PIN_RPC8,
OUTPUT_PIN_RPC9,
OUTPUT_PIN_RPC13,
OUTPUT_PIN_RPC14,
OUTPUT_PIN_RPD0,
OUTPUT_PIN_RPD1,
OUTPUT_PIN_RPD2,
OUTPUT_PIN_RPD3,
OUTPUT_PIN_RPD4,
OUTPUT_PIN_RPD5,
OUTPUT_PIN_RPD6,
OUTPUT_PIN_RPD7,
OUTPUT_PIN_RPD8,
OUTPUT_PIN_RPD9,
OUTPUT_PIN_RPD10,
OUTPUT_PIN_RPD11,
OUTPUT_PIN_RPD12,
OUTPUT_PIN_RPD14,
OUTPUT_PIN_RPD15,
OUTPUT_PIN_RPE3,
OUTPUT_PIN_RPE5,
OUTPUT_PIN_RPE8,
OUTPUT_PIN_RPE9,
OUTPUT_PIN_RPF0,
OUTPUT_PIN_RPF1,
OUTPUT_PIN_RPF2,
OUTPUT_PIN_RPF3,
OUTPUT_PIN_RPF4,
OUTPUT_PIN_RPF5,
OUTPUT_PIN_RPF6,
OUTPUT_PIN_RPF7,
OUTPUT_PIN_RPF8,
OUTPUT_PIN_RPF12,
OUTPUT_PIN_RPF13,
OUTPUT_PIN_RPG0,
OUTPUT_PIN_RPG1,
OUTPUT_PIN_RPG6,
OUTPUT_PIN_RPG7,
OUTPUT_PIN_RPG8,
OUTPUT_PIN_RPG9
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PERIPHERAL_PIN_SELECT(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PERIPHERAL_PIN_SELECT(void)
{
    /*IMPORTANT:
     * Any pin used here must defined as DIGITAL.
     * Choose the function+pin by the tables on page 251-255 on datasheet.
     */
    
    /*Unlock the device + PPS registers*/
    PLIB_DEVCON_SystemUnlock(DEVCON_ID_0);
    PLIB_DEVCON_DeviceRegistersUnlock(DEVCON_ID_0,DEVCON_PPS_REGISTERS);
    
    /*UART2*/
    PLIB_PORTS_RemapOutput(PORTS_ID_0,OUTPUT_FUNC_U2TX,OUTPUT_PIN_RPD5);    //U2TX on pin RD5
    PLIB_PORTS_RemapInput(PORTS_ID_0,INPUT_FUNC_U2RX,INPUT_PIN_RPD4);       //U2RX on pin RD4
    
    /*UART4*/
    PLIB_PORTS_RemapOutput(PORTS_ID_0,OUTPUT_FUNC_U4TX,OUTPUT_PIN_RPE9);    //U4TX on pin RE9
    PLIB_PORTS_RemapInput(PORTS_ID_0,INPUT_FUNC_U4RX,INPUT_PIN_RPE8);       //U4RX on pin RE8    
    
    /*SPI1*/
    PLIB_PORTS_RemapOutput(PORTS_ID_0,OUTPUT_FUNC_SDO1,OUTPUT_PIN_RPD14);   //SDO1 on pin RD14
    PLIB_PORTS_RemapInput(PORTS_ID_0,INPUT_FUNC_SDI1,INPUT_PIN_RPB5);       //SDI1 on pin RB5    
                                                                            //SCK1 on pin RD1
    /*SPI2*/
    PLIB_PORTS_RemapOutput(PORTS_ID_0,OUTPUT_FUNC_SDO2,OUTPUT_PIN_RPD15);   //SDO2 on pin RD15
    PLIB_PORTS_RemapInput(PORTS_ID_0,INPUT_FUNC_SDI2,INPUT_PIN_RPD11);      //SDI2 on pin RD11    
                                                                            //SCK2 on pin RG6  
    /*SPI4*/
    PLIB_PORTS_RemapOutput(PORTS_ID_0,OUTPUT_FUNC_SDO4,OUTPUT_PIN_RPG9);    //SDO4 on pin RG9
    PLIB_PORTS_RemapInput(PORTS_ID_0,INPUT_FUNC_SDI4,INPUT_PIN_RPG7);       //SDI4 on pin RG7   
                                                                            //SCK4 on pin RD10
    /*SPI5*/
    PLIB_PORTS_RemapOutput(PORTS_ID_0,OUTPUT_FUNC_SDO5,OUTPUT_PIN_RPF5);    //SDO5 on pin RF5
    PLIB_PORTS_RemapInput(PORTS_ID_0,INPUT_FUNC_SDI5,INPUT_PIN_RPF4);       //SDI5 on pin RF4    
                                                                            //SCK5 on pin RF13
    /*OC1*/
    PLIB_PORTS_RemapOutput(PORTS_ID_0,OUTPUT_FUNC_OC1,OUTPUT_PIN_RPB14);    //OC1 on pin RB14
    
    /*OC3*/
    //PLIB_PORTS_RemapOutput(PORTS_ID_0,OUTPUT_FUNC_OC3,OUTPUT_PIN_RPC1);     //OC3 on pin RC1
    
    /*Lock the device + PPS registers*/
    PLIB_DEVCON_DeviceRegistersLock(DEVCON_ID_0,DEVCON_PPS_REGISTERS);
    PLIB_DEVCON_SystemLock(DEVCON_ID_0);    
}

  

