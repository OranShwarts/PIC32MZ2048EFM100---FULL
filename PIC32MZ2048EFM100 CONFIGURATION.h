//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            PIC32MZ2048EFM100   -   CONFIGURATION                                         //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <xc.h>
#include <sys/attribs.h>
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------------------------------------------***FROM WHAT FILE IT CALLES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//'Source Files' [folder] -> 'app' [folder] -> 'app.c' [file] -> 'void APP_Initialize ( void )' [function]
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------***PRIMARY AND SECONDARY OSCILLATORS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * Setting the POSC (primary oscillator) in MPLAB HARMONY:
 * -------------------------------------------------------
 * In 'Primary Oscillator' circuit:
 *      1) Set one of the 2 modes:
 *          a) External clock:
 *             A device (IC) that makes the clock for the PIC32. 
 *             POSCMODE=EC - select EXTERNAL CLOCK mode for POSC.
 *          b) External crystal:
 *             A crystal of 24MHz, 2 capacitors to the GND and a parallel resistor to the crystal.
 *             POSCMODE=HC - select EXTERNAL CRYSTAL mode for POSC. 
 *      2) Set 24MHz in POSC.
 * In 'SYSCLK' circuit:
 *      1) FNOSC=SPLL - select the output from 'System PLL'. 
 * In 'System PLL' circuit:
 *      1) FPLLICLK     =POSC - select clock for PLL    (24MHz)
 *      2) Press on 'AUTO-CALCULATE' botton, and choose 200MHz, than check if the settings are as follows:
 *          FPLLIDIV     =DIV_3 - PLL input divider     (8MHz)
 *          FPLLIMULT    =MUL_50 - PLL multiplier       (400MHz)
 *          FPLLODIV     =DIV_2 - PLL output divider    (200MHz)  
 * 
 * Setting the SOSC (secondary oscillator) in MPLAB HARMONY:
 * ---------------------------------------------------------
 * In 'Secondary Oscillator' circuit:
 *      1) SOSCEN=ON - enable SOSC for RTC and TIMER_1.
 *      2) FSOSCEN=ON - enable SOSC for the system.
 *      3) Set 32768 in SOSC.
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//#######################################################//
//#####                 PIC OSCILLATOR              #####//
//#######################################################//
#define PIC_CPU_CLK                                 200000000  
#define PIC_PBCLK                                   100000000	
//#######################################################//
//#####                 PIC CONTROL LED             #####//
//#######################################################//
//--------------SET PINS:
#define PIC_RGB_LED_RED_pin                         PORTGbits.RG13
#define PIC_RGB_LED_GREEN_pin                       PORTGbits.RG13
#define PIC_RGB_LED_BLUE_pin                        PORTGbits.RG13
//--------------COLORS:
#define PIC_RGB_LED_NONE                            PIC_RGB_LED_RED_pin=0;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_GREEN_pin=0;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_BLUE_pin=0;
#define PIC_RGB_LED_RED                             PIC_RGB_LED_RED_pin=1;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_GREEN_pin=0;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_BLUE_pin=0;
#define PIC_RGB_LED_GREEN                           PIC_RGB_LED_RED_pin=0;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_GREEN_pin=1;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_BLUE_pin=0;
#define PIC_RGB_LED_BLUE                            PIC_RGB_LED_RED_pin=0;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_GREEN_pin=0;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_BLUE_pin=1;
#define PIC_RGB_LED_CYAN                            PIC_RGB_LED_RED_pin=0;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_GREEN_pin=1;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_BLUE_pin=1;
#define PIC_RGB_LED_PURPLE                          PIC_RGB_LED_RED_pin=1;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_GREEN_pin=0;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_BLUE_pin=1;
#define PIC_RGB_LED_OLIVE                           PIC_RGB_LED_RED_pin=1;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_GREEN_pin=1;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_BLUE_pin=0;
#define PIC_RGB_LED_WHITE                           PIC_RGB_LED_RED_pin=1;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_GREEN_pin=1;PIC32MZ2048EFM100_delay_uSECONDS(1);PIC_RGB_LED_BLUE_pin=1;
//--------------MODES:
#define PIC_RGB_LED_mode_SYSTEM_INITIALIZE          PIC_RGB_LED_BLUE
#define PIC_RGB_LED_mode_SYSTEM_OPERATING           PIC_RGB_LED_OLIVE
#define PIC_RGB_LED_mode_SYSTEM_READY               PIC_RGB_LED_GREEN
#define PIC_RGB_LED_mode_SYSTEM_ERROR               PIC_RGB_LED_RED
#define PIC_RGB_LED_mode_SYSTEM_READY_WITH_ERROR    PIC_RGB_LED_PURPLE
#define PIC_RGB_LED_mode_SYSTEM_ON_LOW_POWER        PIC_RGB_LED_CYAN
//#######################################################//
//#####              PIC CONTROL BUZZER             #####//
//#######################################################//
//--------------SET PIN:
#define PIC_BUZZER_pin                              PORTEbits.RE4
//--------------SOUNDS:
#define PIC_BUZZER_VOLUME_1                         PIC_BUZZER_pin=1;PIC32MZ2048EFM100_delay_mSECONDS(1);  PIC_BUZZER_pin=0;
#define PIC_BUZZER_VOLUME_2                         PIC_BUZZER_pin=1;PIC32MZ2048EFM100_delay_mSECONDS(5);  PIC_BUZZER_pin=0;
#define PIC_BUZZER_VOLUME_3                         PIC_BUZZER_pin=1;PIC32MZ2048EFM100_delay_mSECONDS(10); PIC_BUZZER_pin=0;
#define PIC_BUZZER_VOLUME_4                         PIC_BUZZER_pin=1;PIC32MZ2048EFM100_delay_mSECONDS(50); PIC_BUZZER_pin=0;
#define PIC_BUZZER_VOLUME_5                         PIC_BUZZER_pin=1;PIC32MZ2048EFM100_delay_mSECONDS(100);PIC_BUZZER_pin=0;
//#######################################################//
//#####        PIC CONTROL VIBERATION MOTOR         #####//
//#######################################################//
//Use PWM for the viberation motor!
//--------------VIBERATIONS:
#define PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_0    0 
#define PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_1    1 
#define PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_2    2
#define PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_3    3 
#define PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_4    4
#define PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_5    5 
#define PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_6    6
#define PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_7    7 
#define PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_8    8
#define PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_9    9 
#define PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_10   10
//#######################################################//
//#####                  PIC SWITCHES               #####//
//#######################################################//
//--------------SET PINS:
#define PIC_SWITCHE_1_pin                           PORTEbits.RE4
#define PIC_SWITCHE_2_pin                           PORTEbits.RE4
#define PIC_SWITCHE_3_pin                           PORTEbits.RE4
#define PIC_SWITCHE_4_pin                           PORTEbits.RE4
#define PIC_SWITCHE_5_pin                           PORTEbits.RE4
#define PIC_SWITCHE_6_pin                           PORTEbits.RE4
//#######################################################//
//#####       PIC ADC_DEMULTIPLEXER (CD4051B)        ####//
//#######################################################//
//--------------SET PINS:
#define PIC_ADC_CD4051B_address_A_pin               PORTAbits.RA2
#define PIC_ADC_CD4051B_address_B_pin               PORTAbits.RA3
#define PIC_ADC_CD4051B_address_C_pin               PORTAbits.RA4
//--------------CHOOSE INPUT:
#define PIC_ADC_CHOOSE_input_1                      PIC_ADC_CD4051B_address_C_pin=0;PIC_ADC_CD4051B_address_B_pin=0;PIC_ADC_CD4051B_address_A_pin=0;    
#define PIC_ADC_CHOOSE_input_2                      PIC_ADC_CD4051B_address_C_pin=0;PIC_ADC_CD4051B_address_B_pin=0;PIC_ADC_CD4051B_address_A_pin=1;    
#define PIC_ADC_CHOOSE_input_3                      PIC_ADC_CD4051B_address_C_pin=0;PIC_ADC_CD4051B_address_B_pin=1;PIC_ADC_CD4051B_address_A_pin=0;    
#define PIC_ADC_CHOOSE_input_4                      PIC_ADC_CD4051B_address_C_pin=0;PIC_ADC_CD4051B_address_B_pin=1;PIC_ADC_CD4051B_address_A_pin=1;    
#define PIC_ADC_CHOOSE_input_5                      PIC_ADC_CD4051B_address_C_pin=1;PIC_ADC_CD4051B_address_B_pin=0;PIC_ADC_CD4051B_address_A_pin=0;    
#define PIC_ADC_CHOOSE_input_6                      PIC_ADC_CD4051B_address_C_pin=1;PIC_ADC_CD4051B_address_B_pin=0;PIC_ADC_CD4051B_address_A_pin=1;    
#define PIC_ADC_CHOOSE_input_7                      PIC_ADC_CD4051B_address_C_pin=1;PIC_ADC_CD4051B_address_B_pin=1;PIC_ADC_CD4051B_address_A_pin=0;    
#define PIC_ADC_CHOOSE_input_8                      PIC_ADC_CD4051B_address_C_pin=1;PIC_ADC_CD4051B_address_B_pin=1;PIC_ADC_CD4051B_address_A_pin=1;
//#######################################################//
//#####         PIC UART_MULTIPLEXER (MAX399)        ####//
//#######################################################//
//--------------SET PINS:
#define PIC_UART_MAX399_A0_pin                      PORTAbits.RA2
#define PIC_UART_MAX399_A1_pin                      PORTAbits.RA2
//--------------CHOOSE INPUT (select a port, than use the UART function as normal):
#define PIC_UART_MAX399_choose_PORT_1               PIC_UART_MAX399_A1_pin=0;PIC_UART_MAX399_A0_pin=0;
#define PIC_UART_MAX399_choose_PORT_2               PIC_UART_MAX399_A1_pin=0;PIC_UART_MAX399_A0_pin=1;
#define PIC_UART_MAX399_choose_PORT_3               PIC_UART_MAX399_A1_pin=1;PIC_UART_MAX399_A0_pin=0;
#define PIC_UART_MAX399_choose_PORT_4               PIC_UART_MAX399_A1_pin=1;PIC_UART_MAX399_A0_pin=1;
//#######################################################//
//#####           PIC 1_WIRE COMMUNICATION           ####//
//#######################################################//
//--------------SET PINS:
#define PIC_1_WIRE_1_pin                            PORTAbits.RA2
#define PIC_1_WIRE_2_pin                            PORTAbits.RA2
//#######################################################//
//#####               PIC LCD CONTROL                ####//
//#######################################################//
//--------------SET PINS:
#define PIC_LCD_CS                                  PORTAbits.RA2
#define PIC_LCD_RESET                               PORTAbits.RA2
#define PIC_LCD_RS                                  PORTAbits.RA2
#define PIC_LCD_RD                                  PORTAbits.RA2
#define PIC_LCD_WR                                  PORTAbits.RA2
//#######################################################//
//#####            PIC DC STEPPER MOTOR              ####//
//#######################################################//
//--------------SET PINS:
#define PIC_MOTOR_X_pin                             PORTAbits.RA2
#define PIC_MOTOR_Y_pin                             PORTAbits.RA2
#define PIC_MOTOR_nX_pin                            PORTAbits.RA2
#define PIC_MOTOR_nY_pin                            PORTAbits.RA2
//---------------------------------------------
unsigned char convert_float_to_string_buffer[18]="0";
//---------------------------------------------
unsigned char precentage_calculation_data=0;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//CONFIGURATION:
#include "PIC32MZ2048EFM100 DELAYS.h"
#include "PIC32MZ2048EFM100 PORTS.h"
#include "PIC32MZ2048EFM100 PERIPHERAL PIN SELECT.h"
#include "PIC32MZ2048EFM100 INTERRUPTS.h"
#include "PIC32MZ2048EFM100 PREFETCH_CACHE.h"
#include "PIC32MZ2048EFM100 LCD_1602.h"
#include "PIC32MZ2048EFM100 UART.h"
#include "PIC32MZ2048EFM100 I2C.h"
#include "PIC32MZ2048EFM100 RTCC_MCP7940N.h"
#include "PIC32MZ2048EFM100 RTCC.h"
#include "PIC32MZ2048EFM100 POWER_MODES.h"
#include "PIC32MZ2048EFM100 ADC.h"
#include "PIC32MZ2048EFM100 CHANGE_NOTIFICATION.h"
#include "PIC32MZ2048EFM100 COUNTER_UP_COUNTER_DOWN.h"
#include "PIC32MZ2048EFM100 SPI.h"
#include "PIC32MZ2048EFM100 PORT_MCP23S17.h"
#include "PIC32MZ2048EFM100 DAC_MCP4922.h"
#include "PIC32MZ2048EFM100 EEPROM_24FC1026.h"
#include "PIC32MZ2048EFM100 microSD_MAIN.h"
#include "PIC32MZ2048EFM100 74922_KEYBOARD_4_4.h"
#include "PIC32MZ2048EFM100 GP2Y0A02YK0F and RPR220.h"
#include "PIC32MZ2048EFM100 AM2302 and DS18B20.h"
#include "PIC32MZ2048EFM100 INFRARED COMMUNICATION.h"
#include "PIC32MZ2048EFM100 YX5300 MP3 MODULE.h"
#include "PIC32MZ2048EFM100 GYRO_ACC_MAG_MPU9250.h"
#include "PIC32MZ2048EFM100 VS1003B_MAIN.h"
#include "PIC32MZ2048EFM100 PWM.h"
#include "PIC32MZ2048EFM100 PMP.h"
#include "PIC32MZ2048EFM100 ILI9341_MAIN.h"
#include "PIC32MZ2048EFM100 XPT2046.h"
#include "PIC32MZ2048EFM100 MT29F2G16ABAEAWP_MAIN.h"
#include "PIC32MZ2048EFM100 SSD1963_MAIN.h"
#include "PIC32MZ2048EFM100 W25Q128FV.h"




//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_CONFIGURATION(void);
void VIBERATION_MOTOR(unsigned char mode);
//////////////////
void CONVERT_FLOAT_TO_STRING(float data,unsigned char bytes_per_integer,unsigned char bytes_per_fraction);
signed long MAKE_AVERAGE(signed int *data,signed int number_of_data); //Not for FLOAT numbers!
signed int READ_NUMBER_AS_POSIVE_OR_NEGETIVE(signed int number);   //For signed int only (2 bytes= +/-32768)
void CALCULATE_PERCENTAGE(unsigned int part,unsigned int total); //Return number from 0 to 100
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***CONFIGURATING THE PIC***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_CONFIGURATION(void)
{    
    DELAY_1msec;    //Delay for power-up

    /*
     * Do:
     * every initial function should retun a flag if the initial succeeded or not.
     * the flag is global, in this header.
     */
    PIC32MZ2048EFM100_PORTS();
    //CPU_STATUS_LEDS(SYSTEM_INITIALIZE);
    PIC32MZ2048EFM100_PERIPHERAL_PIN_SELECT();
    PIC32MZ2048EFM100_INTERRUPTS();
    PIC32MZ2048EFM100_PREFETCH_CACHE();
    
    //LCD1602_INITIAL();
    PIC32MZ2048EFM100_UART_INITIAL(USART_ID_2,UART_POLLING,115200);         //With PC or external microcontroller    
    PIC32MZ2048EFM100_I2C_INITIAL(I2C_ID_1,I2C_baud_rate_400Khz);           //With MCP7940N,24FC1026,MPU9250  
    PIC32MZ2048EFM100_CHANGE_NOTIFICATION();    
    PIC32MZ2048EFM100_ADC();
    PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_1,SPI_mode_0,SPI_baud_rate_5Mhz);  //With MCP23S17,MCP4922,VS1003B
    MCP23S17_INITIAL(MCP23S17_PORT_no_1);
    PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_2,SPI_mode_0,SPI_baud_rate_25Mhz); //With microSD (the speed changes as kind of microSD)
    microSD_CHECK_IF_INSERTED();PIC32MZ2048EFM100_delay_SECONDS(10);
    PIC32MZ2048EFM100_RTCC();    
    RTCCMCP7940N_CHECK_IF_RUNNING();
    if(rtccmcp7940n_oscillator_flag==1)
    {
        printf("\rUpdate the PIC32 RTCC with MCP7940N TIME and DATE");
        RTCCMCP7940N_UPLOAD_TIME_and_DATE_to_PIC32();
    }
    else
    {
        printf("\rTIME and DATE arren't adjustment");
        PIC32MZ2048EFM100_RTCC_PRINT_DATA();
        PIC32MZ2048EFM100_RTCC_WATCH_SETTING();
        RTCCMCP7940N_DOWNLOAD_TIME_and_DATE_from_PIC32();
    }
    
    DS18B20_SENSOR;
    PIC32MZ2048EFM100_delay_mSECONDS(10);
    DS18B20_KIND_OF_POWER_SUPLY();
    DS18B20_READ_DATA_IN_EEPROM_and_SCRATCHPAD();   //Download the data from the DS18B20
                 
    printf("\rUpdate the PIC32 with the protocol kind of INFRARED COMMUNICATION:");
    IR_RECEIVER_UPLOAD_PROTOCOL_KIND_to_PIC32();
    
    PIC32MZ2048EFM100_UART_INITIAL(USART_ID_4,UART_POLLING,9600);         //With external module like YX5300 MP3 module     
    
    MPU9250_SENSOR_INITIAL();
    
    //VS1003B_INITIAL(); 
    
    PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_4,SPI_mode_0,SPI_baud_rate_10Mhz); //With ILI9341, see "PIC32MZ2048EFM100 ILI9341_MAIN.h" for SPI speeds
    
    PIC32MZ2048EFM100_PWM_1_INITIAL();                                      //With TFT backlight
    
    PIC32MZ2048EFM100_PMP_INITIAL();       
    
    ILI9341_SPI_INITIAL_1(); 
    //ILI9341_PMP_INITIAL();
    
    //PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_5,SPI_mode_0,SPI_baud_rate_2Mhz); //With XPT2046    
    //XPT2046_READ_BIASS_FROM_EEPROM_24FC1026();    

    //MT29F2G16ABAEAWP_INITIAL();
    //MT29F2G16ABAEAWP_CHECK_BOOT_SWITCH();
    
    //SSD1963_INITIAL();
    
    PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_5,SPI_mode_0,SPI_baud_rate_25Mhz); //10MHz, 12.5MHz, 25MHz works  
    W25Q128FV_INITIAL();
    
    
    
    ///////////////////////////////////////
    PIC32MZ2048EFM100_PMP_SET_HIGH_SPEED(); //This function comes after all PMP devices's initial      
    //PIC32MZ2048EFM100_PMP_SET_SPEED_for_MT29F2G16ABAEAWP();
    
    
    
  
   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***CONFIGURATING THE PIC***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VIBERATION_MOTOR(unsigned char mode)
{
    switch(mode)
    {
        case PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_0:  PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(100);    break;
        case PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_1:  PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(30);     break;   
        case PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_2:  PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(27);     break;   
        case PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_3:  PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(24);     break;     
        case PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_4:  PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(21);     break;    
        case PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_5:  PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(18);     break;    
        case PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_6:  PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(15);     break;    
        case PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_7:  PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(12);     break;      
        case PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_8:  PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(9);     break;    
        case PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_9:  PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(6);     break;     
        case PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_10: PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(0);      break;  
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***CONFIGURATING THE PIC***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CONVERT_FLOAT_TO_STRING(float data,unsigned char bytes_per_integer,unsigned char bytes_per_fraction)
{
    /*
     * 'bytes_per_integer'  - x. 
     * 'bytes_per_fraction' - .x
     */
    
    /*   To convert string to float use: float=strtof(string,NULL); #include <stdlib.h>   */
    
    //To understand the actions of this function, we use an example: the inserted 'data' is 1.23. The actions are on this column:
    //                                                                                            |   |
    //                                                                                            |   |
    //                                                                                           \|   |/
    //                                                                                            \   / 
    //                                                                                             \ /   
    unsigned char bytes_in_use,place=0;
    unsigned long multiply,data_as_int;
    
    /*Check if the number is positive on negetive*/
    if(data<0.0)
    {
        convert_float_to_string_buffer[place]='-'; 
        
        data=data * (-1.0); //Convert the negetive number to positive
    }
    else
    {
        convert_float_to_string_buffer[place]='+';    
    }    
    
    /*Convert the fractional number to an integer number*/
    bytes_in_use=bytes_per_fraction;
    multiply=1;
    for(;bytes_in_use>0;bytes_in_use--)
    {
        multiply=multiply*10;   
    }
    //printf("\rcalculate multi=%lu",multiply);
    data=data*multiply;    //Convert the fractional number to an integer number                 //'data'= 1.23 * 100 = 123
    //printf("\r%4.2f",data);
    data_as_int=(int)(data+0.5);    //The way to convert FLOAT to INTEGER
    //printf("\r%lu",data_as_int);

    /*The sum of the characters (in our example 3 characters)*/
    bytes_in_use=bytes_per_integer+bytes_per_fraction;  //Make the divider
    multiply=1;
    for(;bytes_in_use>1;bytes_in_use--)
    {
        multiply=multiply*10;   
    }                                                                                           //'multiply'= 100
    //printf("\rcalculate div=%lu",multiply);
    
    /*Save in the string the characters that are integer*/
    place++;    
    for(bytes_in_use=0;bytes_in_use<bytes_per_integer;bytes_in_use++)
    {
        convert_float_to_string_buffer[place]=(data_as_int/multiply) + 0x30;                    //123 / 100 = 1.23 but saves '1' only
        place++;
        
        data_as_int=data_as_int % multiply;                                                     //123 % 100 = 1.23 but takes '23' only
                
        multiply=multiply/10;                                                                   //'multiply'= 10
    }
    
    convert_float_to_string_buffer[place]='.';    
    place++;
    
    /*Save in the string the characters that are fractional*/    
    for(bytes_in_use=0;bytes_in_use<bytes_per_fraction;bytes_in_use++)
    {                                                                                           //Rount 1:                              Round 2:
        convert_float_to_string_buffer[place]=(data_as_int/multiply) + 0x30;                    //23 / 10 = 2.3 but saves '2' only      3 / 1 = 3, saves '3'
        place++;
        
        data_as_int=data_as_int % multiply;                                                     //23 % 10 = 2.3 but takes '3' only      (doesn't matter)
                
        multiply=multiply/10;                                                                   //'multiply'= 1                         (doesn't matter)
    }

     convert_float_to_string_buffer[place]='\0';    //Last byte sign    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***CONFIGURATING THE PIC***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
signed long MAKE_AVERAGE(signed int *data,signed int number_of_data)
{
    unsigned int place=0;
    signed long average=0;
    
    for(place=0;place<number_of_data;place++)
    {
        //printf("\r%d",data[place]);
        average=average + data[place];
    }
        
    //printf("\r%ld",average);    
    average=average / number_of_data;
    
    return average;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***CONFIGURATING THE PIC***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
signed int READ_NUMBER_AS_POSIVE_OR_NEGETIVE(signed int number)
{
    if(number>32768)
    {
        number=65536 - number;
        number=0 - number;
    }
    
    return number;   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***CONFIGURATING THE PIC***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CALCULATE_PERCENTAGE(unsigned int part,unsigned int total)
{
    /*Return number from 0% to 100%*/
    
    float cal;
    
    cal=(part * 100.0) / total;  
    precentage_calculation_data=(int) cal; 
}