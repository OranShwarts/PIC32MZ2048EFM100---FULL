//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            PIC32MZ2048EFM100   -   PORTS                                                 //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------------------***FUNCTIONS LIST***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/ports/plib_ports.h"
/*
 * LIBRARY FUNCTIONS (more can be find in the PDF):
 * 
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * |                    FUNCTION                                                    |                           DESCRIPTION                         |
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * void PLIB_PORTS_Clear(PORTS_MODULE_ID index,PORTS_CHANNEL channel,PORTS_DATA_MASK clearMask);            Clears the selected digital port/latch bits. 
 * void PLIB_PORTS_OpenDrainDisable(PORTS_MODULE_ID index,PORTS_CHANNEL channel,PORTS_DATA_MASK mask);      Disables the open drain functionality for the selected port.
 * void PLIB_PORTS_DirectionInputSet(PORTS_MODULE_ID index,PORTS_CHANNEL channel,PORTS_DATA_MASK mask);     Makes the selected pins direction input.
 * void PLIB_PORTS_DirectionOutputSet(PORTS_MODULE_ID index,PORTS_CHANNEL channel,PORTS_DATA_MASK mask);    Makes the selected pins direction output.
 * void PLIB_PORTS_PinModeSelect(PORTS_MODULE_ID index,PORTS_ANALOG_PIN pin,PORTS_PIN_MODE mode);           Enables the selected pin as analog or digital.
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*Lists the possible 'index':
PORTS_ID_0
 */
/*Lists the possible 'channel':
PORT_CHANNEL_A,
PORT_CHANNEL_B,
PORT_CHANNEL_C,
PORT_CHANNEL_D,
PORT_CHANNEL_E,
PORT_CHANNEL_F,
PORT_CHANNEL_G,
PORT_CHANNEL_H,
PORT_CHANNEL_J,
PORT_CHANNEL_K
 */
/*Lists the possible 'bitPos':
PORTS_BIT_POS_0,
PORTS_BIT_POS_1,
PORTS_BIT_POS_2,
PORTS_BIT_POS_3,
PORTS_BIT_POS_4,
PORTS_BIT_POS_5,
PORTS_BIT_POS_6,
PORTS_BIT_POS_7,
PORTS_BIT_POS_8,
PORTS_BIT_POS_9,
PORTS_BIT_POS_10,
PORTS_BIT_POS_11,
PORTS_BIT_POS_12,
PORTS_BIT_POS_13,
PORTS_BIT_POS_14,
PORTS_BIT_POS_15
 */
/*Lists the possible 'pin':
PORTS_ANALOG_PIN_0,
PORTS_ANALOG_PIN_1,
PORTS_ANALOG_PIN_2,
PORTS_ANALOG_PIN_3,
PORTS_ANALOG_PIN_4,
PORTS_ANALOG_PIN_5,
PORTS_ANALOG_PIN_6,
PORTS_ANALOG_PIN_7,
PORTS_ANALOG_PIN_8,
PORTS_ANALOG_PIN_9,
PORTS_ANALOG_PIN_10,
PORTS_ANALOG_PIN_11,
PORTS_ANALOG_PIN_12,
PORTS_ANALOG_PIN_13,
PORTS_ANALOG_PIN_14,
PORTS_ANALOG_PIN_15,
PORTS_ANALOG_PIN_16,
PORTS_ANALOG_PIN_17,
PORTS_ANALOG_PIN_18,
PORTS_ANALOG_PIN_19,
PORTS_ANALOG_PIN_20,
PORTS_ANALOG_PIN_21,
PORTS_ANALOG_PIN_22,
PORTS_ANALOG_PIN_23,
PORTS_ANALOG_PIN_24,
PORTS_ANALOG_PIN_25,
PORTS_ANALOG_PIN_26,
PORTS_ANALOG_PIN_27,
PORTS_ANALOG_PIN_28,
PORTS_ANALOG_PIN_29,
PORTS_ANALOG_PIN_30,
PORTS_ANALOG_PIN_31,
PORTS_ANALOG_PIN_32,
PORTS_ANALOG_PIN_33,
PORTS_ANALOG_PIN_34,
PORTS_ANALOG_PIN_35,
PORTS_ANALOG_PIN_36,
PORTS_ANALOG_PIN_37,
PORTS_ANALOG_PIN_38,
PORTS_ANALOG_PIN_39,
PORTS_ANALOG_PIN_40,
PORTS_ANALOG_PIN_41,
PORTS_ANALOG_PIN_42,
PORTS_ANALOG_PIN_43,
PORTS_ANALOG_PIN_44,
PORTS_ANALOG_PIN_45,
PORTS_ANALOG_PIN_46,
PORTS_ANALOG_PIN_47,
PORTS_ANALOG_PIN_48,
PORTS_ANALOG_PIN_49
 */
/*Lists the possible 'mode':
PORTS_PIN_MODE_ANALOG,
PORTS_PIN_MODE_DIGITAL
 */

/////////////////////////////////
#define PIN_input               1
#define PIN_output              0
/////////////////////////////////
#define PIN_analog              1
#define PIN_digital             0
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PORTS(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***INITIAL PORTS***  /////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PORTS(void)
{    
/*PORT A*/
#define P_RA0                                   PORTAbits.RA0    //Set a name for this pin
#define RA0_DIRECTION    PIN_output
#define RA0_MODE         PIN_digital
#define P_RA1                                   PORTAbits.RA1    //Set a name for this pin
#define RA1_DIRECTION    PIN_output
#define RA1_MODE         PIN_digital
#define P_RA2                                   PORTAbits.RA2    //Set a name for this pin
#define RA2_DIRECTION    PIN_output
#define P_RA3                                   PORTAbits.RA3    //Set a name for this pin
#define RA3_DIRECTION    PIN_output
#define P_RA4                                   PORTAbits.RA4    //Set a name for this pin
#define RA4_DIRECTION    PIN_output    
#define P_RA5                                   PORTAbits.RA5    //Set a name for this pin
#define RA5_DIRECTION    PIN_output    
#define RA5_MODE         PIN_digital
#define P_RA6                                   PORTAbits.RA6    //Set a name for this pin
#define RA6_DIRECTION    PIN_output   
#define P_RA7                                   PORTAbits.RA7    //Set a name for this pin
#define RA7_DIRECTION    PIN_output    
#define P_RA9                                   PORTAbits.RA9    //Set a name for this pin
#define RA9_DIRECTION    PIN_input    
#define RA9_MODE         PIN_digital
#define P_RA10                                  PORTAbits.RA10   //Set a name for this pin
#define RA10_DIRECTION   PIN_input
#define RA10_MODE        PIN_digital
#define P_RA14                                  PORTAbits.RA14   //Set a name for this pin
#define RA14_DIRECTION   PIN_output
#define P_RA15                                  PORTAbits.RA15   //Set a name for this pin
#define RA15_DIRECTION   PIN_output

/*PORT B*/
#define P_RB0                                   PORTBbits.RB0    //Set a name for this pin
#define RB0_DIRECTION    PIN_input
#define RB0_MODE         PIN_digital
#define P_RB1                                   PORTBbits.RB1    //Set a name for this pin
#define RB1_DIRECTION    PIN_input
#define RB1_MODE         PIN_digital
#define P_RB2                                   PORTBbits.RB2    //Set a name for this pin
#define RB2_DIRECTION    PIN_input
#define RB2_MODE         PIN_analog
#define P_RB3                                   PORTBbits.RB3    //Set a name for this pin
#define RB3_DIRECTION    PIN_output
#define RB3_MODE         PIN_digital
#define P_RB4                                   PORTBbits.RB4    //Set a name for this pin
#define RB4_DIRECTION    PIN_input
#define RB4_MODE         PIN_digital
#define P_RB5                                   PORTBbits.RB5    //Set a name for this pin
#define RB5_DIRECTION    PIN_input
#define RB5_MODE         PIN_digital
#define P_RB6                                   PORTBbits.RB6    //Set a name for this pin
#define RB6_DIRECTION    PIN_output
#define RB6_MODE         PIN_digital
#define P_RB7                                   PORTBbits.RB7    //Set a name for this pin
#define RB7_DIRECTION    PIN_output
#define RB7_MODE         PIN_digital
#define P_RB8                                   PORTBbits.RB8    //Set a name for this pin
#define RB8_DIRECTION    PIN_output
#define RB8_MODE         PIN_digital
#define P_RB9                                   PORTBbits.RB9    //Set a name for this pin
#define RB9_DIRECTION    PIN_output
#define RB9_MODE         PIN_digital
#define P_RB10                                  PORTBbits.RB10   //Set a name for this pin
#define RB10_DIRECTION   PIN_input
#define RB10_MODE        PIN_analog
#define P_RB11                                  PORTBbits.RB11   //Set a name for this pin
#define RB11_DIRECTION   PIN_input
#define RB11_MODE        PIN_digital
#define P_RB12                                  PORTBbits.RB12   //Set a name for this pin
#define RB12_DIRECTION   PIN_output
#define RB12_MODE        PIN_digital
#define P_RB13                                  PORTBbits.RB13   //Set a name for this pin
#define RB13_DIRECTION   PIN_output
#define RB13_MODE        PIN_digital
#define P_RB14                                  PORTBbits.RB14   //Set a name for this pin
#define RB14_DIRECTION   PIN_output
#define RB14_MODE        PIN_digital
#define P_RB15                                  PORTBbits.RB15   //Set a name for this pin
#define RB15_DIRECTION   PIN_output
#define RB15_MODE        PIN_digital
    
/*PORT C*/
#define P_RC1                                   PORTCbits.RC1    //Set a name for this pin
#define RC1_DIRECTION    PIN_output
#define RC1_MODE         PIN_digital
#define P_RC2                                   PORTCbits.RC2    //Set a name for this pin
#define RC2_DIRECTION    PIN_output
#define RC2_MODE         PIN_digital
#define P_RC3                                   PORTCbits.RC3    //Set a name for this pin
#define RC3_DIRECTION    PIN_output
#define RC3_MODE         PIN_digital
#define P_RC4                                   PORTCbits.RC4    //Set a name for this pin
#define RC4_DIRECTION    PIN_output
#define RC4_MODE         PIN_digital
#define P_RC12                                  PORTCbits.RC12   //Set a name for this pin
#define RC12_DIRECTION   PIN_input
#define P_RC13                                  PORTCbits.RC13   //Set a name for this pin
#define RC13_DIRECTION   PIN_input
#define P_RC14                                  PORTCbits.RC14   //Set a name for this pin
#define RC14_DIRECTION   PIN_input
#define P_RC15                                  PORTCbits.RC15   //Set a name for this pin
#define RC15_DIRECTION   PIN_input
    
/*PORT D*/
#define P_RD0                                   PORTDbits.RD0    //Set a name for this pin
#define RD0_DIRECTION    PIN_output
#define P_RD1                                   PORTDbits.RD1    //Set a name for this pin
#define RD1_DIRECTION    PIN_output
#define P_RD2                                   PORTDbits.RD2    //Set a name for this pin
#define RD2_DIRECTION    PIN_output
#define P_RD3                                   PORTDbits.RD3    //Set a name for this pin
#define RD3_DIRECTION    PIN_output
#define P_RD4                                   PORTDbits.RD4    //Set a name for this pin
#define RD4_DIRECTION    PIN_input
#define P_RD5                                   PORTDbits.RD5    //Set a name for this pin
#define RD5_DIRECTION    PIN_output
#define P_RD9                                   PORTDbits.RD9    //Set a name for this pin
#define RD9_DIRECTION    PIN_output
#define P_RD10                                  PORTDbits.RD10   //Set a name for this pin
#define RD10_DIRECTION   PIN_output
#define P_RD11                                  PORTDbits.RD11   //Set a name for this pin
#define RD11_DIRECTION   PIN_input
#define P_RD12                                  PORTDbits.RD12   //Set a name for this pin
#define RD12_DIRECTION   PIN_output
#define P_RD13                                  PORTDbits.RD13   //Set a name for this pin
#define RD13_DIRECTION   PIN_output
#define P_RD14                                  PORTDbits.RD14   //Set a name for this pin
#define RD14_DIRECTION   PIN_output
#define RD14_MODE        PIN_digital
#define P_RD15                                  PORTDbits.RD15   //Set a name for this pin
#define RD15_DIRECTION   PIN_output
#define RD15_MODE        PIN_digital
    
/*PORT E*/
#define P_RE0                                   PORTEbits.RE0    //Set a name for this pin
#define RE0_DIRECTION    PIN_output
#define P_RE1                                   PORTEbits.RE1    //Set a name for this pin
#define RE1_DIRECTION    PIN_output
#define P_RE2                                   PORTEbits.RE2    //Set a name for this pin
#define RE2_DIRECTION    PIN_output
#define P_RE3                                   PORTEbits.RE3    //Set a name for this pin
#define RE3_DIRECTION    PIN_output
#define P_RE4                                   PORTEbits.RE4    //Set a name for this pin
#define RE4_DIRECTION    PIN_output
#define RE4_MODE         PIN_digital
#define P_RE5                                   PORTEbits.RE5    //Set a name for this pin
#define RE5_DIRECTION    PIN_output
#define RE5_MODE         PIN_digital
#define P_RE6                                   PORTEbits.RE6    //Set a name for this pin
#define RE6_DIRECTION    PIN_output
#define RE6_MODE         PIN_digital
#define P_RE7                                   PORTEbits.RE7    //Set a name for this pin
#define RE7_DIRECTION    PIN_output
#define RE7_MODE         PIN_digital
#define P_RE8                                   PORTEbits.RE8    //Set a name for this pin
#define RE8_DIRECTION    PIN_input
#define RE8_MODE         PIN_digital
#define P_RE9                                   PORTEbits.RE9    //Set a name for this pin
#define RE9_DIRECTION    PIN_output
#define RE9_MODE         PIN_digital
    
/*PORT F*/
#define P_RF0                                   PORTFbits.RF0    //Set a name for this pin
#define RF0_DIRECTION    PIN_output
#define P_RF1                                   PORTFbits.RF1    //Set a name for this pin
#define RF1_DIRECTION    PIN_output
#define P_RF2                                   PORTFbits.RF2    //Set a name for this pin
#define RF2_DIRECTION    PIN_output
#define P_RF3                                   PORTFbits.RF3    //Set a name for this pin
#define RF3_DIRECTION    PIN_input
#define P_RF4                                   PORTFbits.RF4    //Set a name for this pin
#define RF4_DIRECTION    PIN_input
#define P_RF5                                   PORTFbits.RF5    //Set a name for this pin
#define RF5_DIRECTION    PIN_output
#define P_RF8                                   PORTFbits.RF8    //Set a name for this pin
#define RF8_DIRECTION    PIN_output
#define P_RF12                                  PORTFbits.RF12   //Set a name for this pin
#define RF12_DIRECTION   PIN_output
#define RF12_MODE        PIN_digital
#define P_RF13                                  PORTFbits.RF13   //Set a name for this pin
#define RF13_DIRECTION   PIN_output
#define RF13_MODE        PIN_digital
    
/*PORT G*/
#define P_RG0                                   PORTGbits.RG0    //Set a name for this pin
#define RG0_DIRECTION    PIN_output
#define P_RG1                                   PORTGbits.RG1    //Set a name for this pin
#define RG1_DIRECTION    PIN_output
#define P_RG6                                   PORTGbits.RG6    //Set a name for this pin
#define RG6_DIRECTION    PIN_output
#define RG6_MODE         PIN_digital
#define P_RG7                                   PORTGbits.RG7    //Set a name for this pin
#define RG7_DIRECTION    PIN_input
#define RG7_MODE         PIN_digital
#define P_RG8                                   PORTGbits.RG8    //Set a name for this pin
#define RG8_DIRECTION    PIN_output
#define RG8_MODE         PIN_digital
#define P_RG9                                   PORTGbits.RG9    //Set a name for this pin
#define RG9_DIRECTION    PIN_output
#define RG9_MODE         PIN_digital
#define P_RG12                                  PORTGbits.RG12   //Set a name for this pin
#define RG12_DIRECTION   PIN_input
#define P_RG13                                  PORTGbits.RG13   //Set a name for this pin
#define RG13_DIRECTION   PIN_output
#define P_RG14                                  PORTGbits.RG14   //Set a name for this pin
#define RG14_DIRECTION   PIN_output
#define P_RG15                                  PORTGbits.RG15   //Set a name for this pin
#define RG15_DIRECTION   PIN_output
#define RG15_MODE        PIN_digital    
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  DON'T CHANGE THIS FUNCTIONS!!   ////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*PORT A*/
PLIB_PORTS_Clear(PORTS_ID_0,PORT_CHANNEL_A,0xffff); 
PLIB_PORTS_OpenDrainDisable(PORTS_ID_0,PORT_CHANNEL_A,0xffff);
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RA0_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_0);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_0); }
if(RA1_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_1);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_1); }
if(RA2_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_2);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_2); }
if(RA3_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_3);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_3); }
if(RA4_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_4);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_4); }
if(RA5_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_5);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_5); }
if(RA6_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_6);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_6); }
if(RA7_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_7);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_7); }
if(RA9_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_9);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_9); }
if(RA10_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_10);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_10);}
if(RA14_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_14);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_14);}
if(RA15_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_15);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_15);}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RA0_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_24,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_24,PORTS_PIN_MODE_DIGITAL);
if(RA1_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_29,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_29,PORTS_PIN_MODE_DIGITAL);
if(RA5_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_34,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_34,PORTS_PIN_MODE_DIGITAL);
if(RA9_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_27,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_27,PORTS_PIN_MODE_DIGITAL);
if(RA10_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_28,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_28,PORTS_PIN_MODE_DIGITAL);
////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*PORT B*/
PLIB_PORTS_Clear(PORTS_ID_0,PORT_CHANNEL_B,0xffff); 
PLIB_PORTS_OpenDrainDisable(PORTS_ID_0,PORT_CHANNEL_B,0xffff); 
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RB0_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_0);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_0); }
if(RB1_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_1);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_1); }
if(RB2_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_2);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_2); }
if(RB3_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_3);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_3); }
if(RB4_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_4);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_4); }
if(RB5_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_5);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_5); }
if(RB6_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_6);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_6); }
if(RB7_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_7);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_7); }
if(RB8_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_8);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_8); }
if(RB9_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_9);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_9); }
if(RB10_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_10);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_10);}
if(RB11_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_11);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_11);}
if(RB12_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_12);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_12);}
if(RB13_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_13);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_13);}
if(RB14_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_14);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_14);}
if(RB15_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_15);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_15);}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RB0_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_0,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_0,PORTS_PIN_MODE_DIGITAL);
if(RB1_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_1,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_1,PORTS_PIN_MODE_DIGITAL);
if(RB2_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_2,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_2,PORTS_PIN_MODE_DIGITAL);
if(RB3_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_3,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_3,PORTS_PIN_MODE_DIGITAL);
if(RB4_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_4,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_4,PORTS_PIN_MODE_DIGITAL);
if(RB5_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_45,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_45,PORTS_PIN_MODE_DIGITAL);
if(RB6_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_46,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_46,PORTS_PIN_MODE_DIGITAL);
if(RB7_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_47,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_47,PORTS_PIN_MODE_DIGITAL);
if(RB8_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_48,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_48,PORTS_PIN_MODE_DIGITAL);
if(RB9_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_49,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_49,PORTS_PIN_MODE_DIGITAL);
if(RB10_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_5,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_5,PORTS_PIN_MODE_DIGITAL);
if(RB11_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_6,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_6,PORTS_PIN_MODE_DIGITAL);
if(RB12_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_7,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_7,PORTS_PIN_MODE_DIGITAL);
if(RB13_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_8,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_8,PORTS_PIN_MODE_DIGITAL);
if(RB14_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_9,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_9,PORTS_PIN_MODE_DIGITAL);
if(RB15_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_10,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_10,PORTS_PIN_MODE_DIGITAL);
////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*PORT C*/
PLIB_PORTS_Clear(PORTS_ID_0,PORT_CHANNEL_C,0xffff); 
PLIB_PORTS_OpenDrainDisable(PORTS_ID_0,PORT_CHANNEL_C,0xffff); 
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RC1_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_1);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_1); }
if(RC2_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_2);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_2); }
if(RC3_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_3);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_3); }
if(RC4_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_4);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_4); }
if(RC12_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_12);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_12);}
if(RC13_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_13);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_13);}
if(RC14_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_14);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_14);}
if(RC15_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_15);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_15);}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RC1_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_22,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_22,PORTS_PIN_MODE_DIGITAL);
if(RC2_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_21,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_21,PORTS_PIN_MODE_DIGITAL);
if(RC3_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_20,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_20,PORTS_PIN_MODE_DIGITAL);
if(RC4_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_19,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_19,PORTS_PIN_MODE_DIGITAL);
////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*PORT D*/
PLIB_PORTS_Clear(PORTS_ID_0,PORT_CHANNEL_D,0xffff); 
PLIB_PORTS_OpenDrainDisable(PORTS_ID_0,PORT_CHANNEL_D,0xffff); 
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RD0_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_0);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_0); }
if(RD1_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_1);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_1); }
if(RD2_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_2);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_2); }
if(RD3_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_3);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_3); }
if(RD4_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_4);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_4); }
if(RD5_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_5);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_5); }
if(RD9_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_9);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_9); }
if(RD10_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_10);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_10);}
if(RD11_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_11);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_11);}
if(RD12_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_12);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_12);}
if(RD13_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_13);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_13);}
if(RD14_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_14);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_14);}
if(RD15_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_15);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_15);}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RD14_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_32,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_32,PORTS_PIN_MODE_DIGITAL);
if(RD15_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_33,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_33,PORTS_PIN_MODE_DIGITAL);
////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*PORT E*/
PLIB_PORTS_Clear(PORTS_ID_0,PORT_CHANNEL_E,0xffff); 
PLIB_PORTS_OpenDrainDisable(PORTS_ID_0,PORT_CHANNEL_E,0xffff); 
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RE0_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_0);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_0); }
if(RE1_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_1);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_1); }
if(RE2_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_2);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_2); }
if(RE3_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_3);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_3); }
if(RE4_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_4);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_4); }
if(RE5_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_5);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_5); }
if(RE6_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_6);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_6); }
if(RE7_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_7);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_7); }
if(RE8_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_8);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_8); }
if(RE9_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_9);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_9); }
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RE4_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_18,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_18,PORTS_PIN_MODE_DIGITAL);
if(RE5_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_17,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_17,PORTS_PIN_MODE_DIGITAL);
if(RE6_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_16,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_16,PORTS_PIN_MODE_DIGITAL);
if(RE7_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_15,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_15,PORTS_PIN_MODE_DIGITAL);
if(RE8_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_25,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_25,PORTS_PIN_MODE_DIGITAL);
if(RE9_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_26,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_26,PORTS_PIN_MODE_DIGITAL);
////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*PORT F*/
PLIB_PORTS_Clear(PORTS_ID_0,PORT_CHANNEL_F,0xffff); 
PLIB_PORTS_OpenDrainDisable(PORTS_ID_0,PORT_CHANNEL_F,0xffff); 
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RF0_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_0);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_0); }
if(RF1_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_1);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_1); }
if(RF2_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_2);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_2); }
if(RF3_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_3);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_3); }
if(RF4_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_4);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_4); }
if(RF5_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_5);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_5); }
if(RF8_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_8);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_8); }
if(RF12_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_12);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_12);}
if(RF13_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_13);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_13);}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RF12_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_31,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_31,PORTS_PIN_MODE_DIGITAL);
if(RF13_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_30,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_30,PORTS_PIN_MODE_DIGITAL);
////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*PORT G*/
PLIB_PORTS_Clear(PORTS_ID_0,PORT_CHANNEL_G,0xffff); 
PLIB_PORTS_OpenDrainDisable(PORTS_ID_0,PORT_CHANNEL_G,0xffff); 
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RG0_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_0);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_0); }
if(RG1_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_1);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_1); }
if(RG6_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_6);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_6); }
if(RG7_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_7);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_7); }
if(RG8_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_8);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_8); }
if(RG9_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_9);  }
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_9); }
if(RG12_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_12);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_12);}
if(RG13_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_13);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_13);}
if(RG14_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_14);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_14);}
if(RG15_DIRECTION==PIN_input){PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_15);}
else                        {PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_15);}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
if(RG6_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_14,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_14,PORTS_PIN_MODE_DIGITAL);
if(RG7_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_13,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_13,PORTS_PIN_MODE_DIGITAL);
if(RG8_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_12,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_12,PORTS_PIN_MODE_DIGITAL);
if(RG9_MODE==PIN_analog)    PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_11,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_11,PORTS_PIN_MODE_DIGITAL);
if(RG15_MODE==PIN_analog)   PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_23,PORTS_PIN_MODE_ANALOG);
else                        PLIB_PORTS_PinModeSelect(PORTS_ID_0,PORTS_ANALOG_PIN_23,PORTS_PIN_MODE_DIGITAL);
}






