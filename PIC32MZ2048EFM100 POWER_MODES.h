//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            PIC32MZ2048EFM100   -   POWER MODES                                           //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
REFERENCE BETWEEN 'SLEEP' AND 'IDLE':

    CHARACTERISTIC  |       SLEEP MODE          |       IDLE MODE
 -------------------|---------------------------|---------------------------
 * POWER            |lowest power               |low power
 * CPU              |halted                     |halted
 * SYSCLK           |shut down                  |enabled
 * WAKE-UP DELAY    |yes                        |no
 * PERIPHERALS      |only few operate           |all oparete (as normal)
 * I/O PINS         |continue (as normal)       |continue (as normal)
 * WAKE-UP REASONS  |interrupts,device reset    |interrupts,device reset
 *
 * IMPORTANT:
 * DON'T EVER PUT THE 'PIC32MZ2048EFM144_POWER_MODE_SET(...)' FUNCTION IN INTERRUPT FUNCTION!!!
*/

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------------------***FUNCTIONS LIST***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/power/plib_power.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/devcon/plib_devcon.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/osc/plib_osc.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/ports/plib_ports.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/oc/plib_oc.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/rtcc/plib_rtcc.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/tmr/plib_tmr.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/usart/plib_usart.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/spi/plib_spi.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/i2c/plib_i2c.h"




/*
 * LIBRARY FUNCTIONS (more can be find in the PDF):
 * 
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * |                    FUNCTION                                                    |                           DESCRIPTION                         |
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * void PLIB_POWER_ClearIdleStatus(POWER_MODULE_ID index); Clears the Idle mode status of the device.
 * void PLIB_POWER_ClearSleepStatus(POWER_MODULE_ID index); Clear the Sleep mode status bit of the device.
 * 
 * From 'DEVICE CONTROL DRIVER':
 * void PLIB_DEVCON_SystemLock(DEVCON_ID_0);                         Executes the system lock sequence.
 * void PLIB_DEVCON_SystemUnlock(DEVCON_ID_0);                                  Executes the system unlock sequence.
 * 
 * From 'OSCILLATOR DRIVER':
 * void PLIB_OSC_OnWaitActionSet(OSC_ID_0,OSC_OPERATION_ON_WAIT onWait); Selects the operation to be performed when a WAIT instruction is executed. 
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*Lists the possible 'index':
POWER_ID_0 
 */
/*Lists the possible 'onWait':
OSC_ON_WAIT_IDLE,
OSC_ON_WAIT_SLEEP
 */

#define POWER_MODE_SLEEP        1
#define POWER_MODE_IDLE         2
/////////////////////////////////
#define IDLE_CONTINUE_OPERATION 0
#define IDLE_STOP_OPERATION     1
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_POWER_MODE_SET(unsigned char power_mode);
void PIC32MZ2048EFM100_POWER_MODE_IDLE_SETTING(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***SETTING POWER MODE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_POWER_MODE_SET(unsigned char power_mode)
{
    PLIB_POWER_ClearIdleStatus(POWER_ID_0); //Reset the flag
    PLIB_POWER_ClearSleepStatus(POWER_ID_0);//Reset the flag
                
    //CPU_STATUS_LEDS(SYSTEM_ON_LOW_POWER);
    
    switch(power_mode)
    {
        case POWER_MODE_SLEEP:            
            LCD1602_CLEAR();
            LCD1602_SET_CURSOR(1,0);
            LCD1602_WRITE_STRING(" SLEEP MODE...  ");
            PIC32MZ2048EFM100_delay_SECONDS(3);
            LCD1602_CLEAR();
            
            /*All peripherals (except RTCC, PORTS and CN's) are disable*/
            PLIB_DEVCON_SystemUnlock(DEVCON_ID_0);
            PLIB_OSC_OnWaitActionSet(OSC_ID_0,OSC_ON_WAIT_SLEEP);   //SLEEP mode Enable
            PLIB_DEVCON_SystemLock(DEVCON_ID_0);            
            asm volatile("wait");       //enter SLEEP mode
            /*
             * The CPU wait here untill 'WAKE-UP' heppens,
             * than RESTART the whole code.
             */           
            break;
        case POWER_MODE_IDLE:
            /*Peripherals list - enable/disable in IDLE mode*/
            #define CN_channel_A_on_IDLE    IDLE_CONTINUE_OPERATION
            #define CN_channel_B_on_IDLE    IDLE_CONTINUE_OPERATION
            #define CN_channel_C_on_IDLE    IDLE_CONTINUE_OPERATION
            #define CN_channel_D_on_IDLE    IDLE_CONTINUE_OPERATION
            #define CN_channel_E_on_IDLE    IDLE_CONTINUE_OPERATION
            #define CN_channel_F_on_IDLE    IDLE_CONTINUE_OPERATION
            #define CN_channel_G_on_IDLE    IDLE_CONTINUE_OPERATION
            #define ADC_on_IDLE             IDLE_CONTINUE_OPERATION
            #define RTCC_on_IDLE            IDLE_CONTINUE_OPERATION
            #define UART_2_on_IDLE          IDLE_CONTINUE_OPERATION
            #define UART_4_on_IDLE          IDLE_CONTINUE_OPERATION
            #define SPI_1_on_IDLE           IDLE_CONTINUE_OPERATION
            #define SPI_2_on_IDLE           IDLE_CONTINUE_OPERATION
            #define I2C_1_on_IDLE           IDLE_CONTINUE_OPERATION            

            /////////////////////////////////////////////////           
            LCD1602_CLEAR();
            LCD1602_SET_CURSOR(1,0);
            LCD1602_WRITE_STRING(" IDLE MODE...   ");
            PIC32MZ2048EFM100_delay_SECONDS(3);
            LCD1602_CLEAR();
            
            PIC32MZ2048EFM100_POWER_MODE_IDLE_SETTING();
                
            PLIB_DEVCON_SystemUnlock(DEVCON_ID_0);                
            PLIB_OSC_OnWaitActionSet(OSC_ID_0,OSC_ON_WAIT_IDLE);    //IDLE mode Enable
            PLIB_DEVCON_SystemLock(DEVCON_ID_0);            
            asm volatile("wait");       //enter IDLE mode
            /*
             * The CPU wait here untill 'WAKE-UP' heppens,
             * than CONTINUE from this point.
             */
            LCD1602_SET_CURSOR(1,0);
            LCD1602_WRITE_STRING(" NORMAL MODE... ");
            PIC32MZ2048EFM100_delay_SECONDS(3);
            LCD1602_CLEAR();
            break;
    }
    
    //CPU_STATUS_LEDS(SYSTEM_READY);
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  DON'T CHANGE THIS FUNCTIONS!!   ////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_POWER_MODE_IDLE_SETTING(void)
{
    if(CN_channel_A_on_IDLE==IDLE_CONTINUE_OPERATION){  PLIB_PORTS_ChangeNoticeInIdlePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A);  }
    else{                                               PLIB_PORTS_ChangeNoticeInIdlePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A); }
    /////////////////////////////////////////////////////////////////////////////////////////////////
    if(CN_channel_B_on_IDLE==IDLE_CONTINUE_OPERATION){  PLIB_PORTS_ChangeNoticeInIdlePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B);  }
    else{                                               PLIB_PORTS_ChangeNoticeInIdlePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B); }
    /////////////////////////////////////////////////////////////////////////////////////////////////
    if(CN_channel_C_on_IDLE==IDLE_CONTINUE_OPERATION){  PLIB_PORTS_ChangeNoticeInIdlePerPortEnable(PORTS_ID_0,PORT_CHANNEL_C);  }
    else{                                               PLIB_PORTS_ChangeNoticeInIdlePerPortDisable(PORTS_ID_0,PORT_CHANNEL_C); }
    /////////////////////////////////////////////////////////////////////////////////////////////////
    if(CN_channel_D_on_IDLE==IDLE_CONTINUE_OPERATION){  PLIB_PORTS_ChangeNoticeInIdlePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D);  }
    else{                                               PLIB_PORTS_ChangeNoticeInIdlePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D); }
    /////////////////////////////////////////////////////////////////////////////////////////////////
     if(CN_channel_E_on_IDLE==IDLE_CONTINUE_OPERATION){ PLIB_PORTS_ChangeNoticeInIdlePerPortEnable(PORTS_ID_0,PORT_CHANNEL_E);  }
    else{                                               PLIB_PORTS_ChangeNoticeInIdlePerPortDisable(PORTS_ID_0,PORT_CHANNEL_E); }
    /////////////////////////////////////////////////////////////////////////////////////////////////
    if(CN_channel_F_on_IDLE==IDLE_CONTINUE_OPERATION){  PLIB_PORTS_ChangeNoticeInIdlePerPortEnable(PORTS_ID_0,PORT_CHANNEL_F);  }
    else{                                               PLIB_PORTS_ChangeNoticeInIdlePerPortDisable(PORTS_ID_0,PORT_CHANNEL_F); }
    /////////////////////////////////////////////////////////////////////////////////////////////////
    if(CN_channel_G_on_IDLE==IDLE_CONTINUE_OPERATION){  PLIB_PORTS_ChangeNoticeInIdlePerPortEnable(PORTS_ID_0,PORT_CHANNEL_G);  }
    else{                                               PLIB_PORTS_ChangeNoticeInIdlePerPortDisable(PORTS_ID_0,PORT_CHANNEL_G); }
    /////////////////////////////////////////////////////////////////////////////////////////////////   
    if(RTCC_on_IDLE==IDLE_CONTINUE_OPERATION){          PLIB_RTCC_StopInIdleDisable(RTCC_ID_0);                                 }
    else{                                               PLIB_RTCC_StopInIdleEnable(RTCC_ID_0);                                  } 
    /////////////////////////////////////////////////////////////////////////////////////////////////
    if(UART_2_on_IDLE==IDLE_CONTINUE_OPERATION){        PLIB_USART_StopInIdleDisable(USART_ID_2);                               }   
    else{                                               PLIB_USART_StopInIdleEnable(USART_ID_2);                                }
    /////////////////////////////////////////////////////////////////////////////////////////////////
    if(UART_4_on_IDLE==IDLE_CONTINUE_OPERATION){        PLIB_USART_StopInIdleDisable(USART_ID_4);                               }   
    else{                                               PLIB_USART_StopInIdleEnable(USART_ID_4);                                }    
    /////////////////////////////////////////////////////////////////////////////////////////////////
    if(SPI_1_on_IDLE==IDLE_CONTINUE_OPERATION) {        PLIB_SPI_StopInIdleDisable(SPI_ID_1);                                   }   
    else{                                               PLIB_SPI_StopInIdleEnable(SPI_ID_1);                                    } 
    /////////////////////////////////////////////////////////////////////////////////////////////////
    if(SPI_2_on_IDLE==IDLE_CONTINUE_OPERATION) {        PLIB_SPI_StopInIdleDisable(SPI_ID_2);                                   }   
    else{                                               PLIB_SPI_StopInIdleEnable(SPI_ID_2);                                    }     
    /////////////////////////////////////////////////////////////////////////////////////////////////
    if(I2C_1_on_IDLE==IDLE_CONTINUE_OPERATION) {        PLIB_I2C_StopInIdleDisable(I2C_ID_1);                                   }   
    else{                                               PLIB_I2C_StopInIdleEnable(I2C_ID_1);                                    }
    
}