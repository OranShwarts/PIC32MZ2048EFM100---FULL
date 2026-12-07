//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                  PIC32MZ2048EFM100   -   PWM                                             //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * PWM can used as DAC.
 * PWM EXPLAIN:
 *                                     <-                period              ->
 *                                     <-    duty cycle     ->
 *                                     ______________________                   __________
 *                                    |                      |                 |                      
 *                             _______|                      |_________________|
 *                                    0
 * 
 * Voltgage we wish for = vdd / duty cycle = 3.3v / 2   (duty cycle 50%) = 1.65v
 * Voltgage we wish for = vdd / duty cycle = 3.3v / 10  (duty cycle 10%) = 0.33v
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------------------***FUNCTIONS LIST***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/oc/plib_oc.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/tmr/plib_tmr.h"
/*
 * LIBRARY FUNCTIONS (more can be find in the PDF):
 * 
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * |                    FUNCTION                                                    |                           DESCRIPTION                         |
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * void PLIB_OC_Disable(OC_MODULE_ID index);                                Disable the Output Compare module.
 * void PLIB_OC_Enable(OC_MODULE_ID index);                                 Enables the Output Compare module.
 * void PLIB_OC_TimerSelect(OC_MODULE_ID index,OC_16BIT_TIMERS tmr);        Selects a clock source for the Output Compare module.
 * void PLIB_OC_ModeSelect(OC_MODULE_ID index,OC_COMPARE_MODES cmpMode);    Selects the compare mode for the Output Compare module.
 * void PLIB_OC_BufferSizeSelect(OC_MODULE_ID index,OC_BUFFER_SIZE size);   Sets the buffer size and pulse width to 16-bits or 32-bits.
 * void PLIB_OC_Buffer16BitSet(OC_MODULE_ID index,uint16_t val16Bit);       Sets a 16-bit primary compare value for compare operations.
 * void PLIB_OC_PulseWidth16BitSet(OC_MODULE_ID index,uint16_t pulseWidth); Sets a 16-bit pulse width for Output Compare module output.
 * 
 * From 'TIMER DRIVER':
 * void PLIB_TMR_Start(TMR_MODULE_ID index);                                        Starts/enables the indexed timer.
 * void PLIB_TMR_Stop(TMR_MODULE_ID index);                                         Stops/disables the indexed timer.
 * void PLIB_TMR_ClockSourceSelect(TMR_MODULE_ID index,TMR_CLOCK_SOURCE source);    Selects the clock source.
 * void PLIB_TMR_ClockSourceExternalSyncDisable(TMR_MODULE_ID index);               Disables the clock synchronization of the external input.
 * void PLIB_TMR_PrescaleSelect(TMR_MODULE_ID index, TMR_PRESCALE prescale);        Selects the clock prescaler.
 * void PLIB_TMR_Period16BitSet(TMR_MODULE_ID index, uint16_t period);              Sets the 16-bit period value.
 * void PLIB_TMR_Counter16BitClear(TMR_MODULE_ID index);                            Clears the 16-bit timer value.  
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*Lists the possible 'index':
OC_ID_1,
OC_ID_2,
OC_ID_3,
OC_ID_4,
OC_ID_5,
OC_ID_6,
OC_ID_7,
OC_ID_8,
OC_ID_9
 */
/*Lists the possible 'tmr':
OC_TIMER_16BIT_TMR2,
OC_TIMER_16BIT_TMR3
 */ 
/*Lists the possible 'cmpMode':
OC_COMPARE_PWM_MODE_WITH_FAULT_PROTECTION,
OC_COMPARE_PWM_MODE_WITHOUT_FAULT_PROTECTION,
OC_COMPARE_PWM_EDGE_ALIGNED_MODE
 */
/*Lists the possible 'size':
OC_BUFFER_SIZE_16BIT,
OC_BUFFER_SIZE_32BIT
 */
///////////////////////////////////////////////////////////////
/*
 * The formula to calculate a frequency (PRy configures the PWM frequency):
 * 
 * PR2 = ( PBclk / (frequency * TIMER_PRESCALE) ) - 1;
 */

//IMPORTANT NOTE: there are more frequency that can be made, just calculate with the formulas above (don't take float numbers!).

/*
PWM table:
-----------------------------------
| frequency (Hz) | TIMER_PRESCALE |   
-----------------------------------
25                  32
100                 16
125                 16
200                 8
250                 8
400                 8
500                 8
800                 8
1000                8
1250                8
1600                1
2000                1
2500                1
3200                1
4000                1
5000                1
6400                1
8000                1
10000               1
12500               1
16000               1
20000               1
25000               1
32000               1
40000               1
50000               1
62500               1
80000               1
100000              1
 */

///////////////////////////////////////
//PWM_1 setting (from the table above):
#define PWM_1_use_OC_module     OC_ID_1
#define PWM_1_use_TIMER_module  TMR_ID_2
#define PWM_1_TIMER_PRESCALE    1
#define PWM_1_FREQUENCY         16000

//PWM_2 setting (from the table above):
#define PWM_2_use_OC_module     OC_ID_3
#define PWM_2_use_TIMER_module  TMR_ID_3
#define PWM_2_TIMER_PRESCALE    1
#define PWM_2_FREQUENCY         16000
///////////////////////////////////////
unsigned int PR2_data,PR3_data;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PWM_1_INITIAL(void);
void PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(unsigned char duty_cycle);
void PIC32MZ2048EFM100_PWM_2_INITIAL(void);
void PIC32MZ2048EFM100_PWM_2_SET_DUTY_CYCLE(unsigned char duty_cycle);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PWM_1_INITIAL(void)
{
    /*Using TIMER_2, 16 bit*/ 
    
    PLIB_OC_Disable(PWM_1_use_OC_module);
    
    PLIB_TMR_Stop(PWM_1_use_TIMER_module);
    PLIB_TMR_Counter16BitClear(PWM_1_use_TIMER_module);   //Reset
    PLIB_TMR_ClockSourceSelect(PWM_1_use_TIMER_module,TMR_CLOCK_SOURCE_PERIPHERAL_CLOCK);
    switch(PWM_1_TIMER_PRESCALE)
    {
        case 1:   PLIB_TMR_PrescaleSelect(PWM_1_use_TIMER_module,TMR_PRESCALE_VALUE_1);   break;
        case 2:   PLIB_TMR_PrescaleSelect(PWM_1_use_TIMER_module,TMR_PRESCALE_VALUE_2);   break; 
        case 4:   PLIB_TMR_PrescaleSelect(PWM_1_use_TIMER_module,TMR_PRESCALE_VALUE_4);   break;
        case 8:   PLIB_TMR_PrescaleSelect(PWM_1_use_TIMER_module,TMR_PRESCALE_VALUE_8);   break; 
        case 16:  PLIB_TMR_PrescaleSelect(PWM_1_use_TIMER_module,TMR_PRESCALE_VALUE_16);  break;
        case 32:  PLIB_TMR_PrescaleSelect(PWM_1_use_TIMER_module,TMR_PRESCALE_VALUE_32);  break; 
        case 64:  PLIB_TMR_PrescaleSelect(PWM_1_use_TIMER_module,TMR_PRESCALE_VALUE_64);  break;
        case 256: PLIB_TMR_PrescaleSelect(PWM_1_use_TIMER_module,TMR_PRESCALE_VALUE_256); break;          
    }

    PR2_data=( PIC_PBCLK / (PWM_1_FREQUENCY * PWM_1_TIMER_PRESCALE) ) - 1;  //The formula above
    PLIB_TMR_Period16BitSet(PWM_1_use_TIMER_module,PR2_data);
    
    PLIB_OC_TimerSelect(PWM_1_use_OC_module,OC_TIMER_16BIT_TMR2);    
    PLIB_OC_ModeSelect(PWM_1_use_OC_module,OC_COMPARE_PWM_MODE_WITHOUT_FAULT_PROTECTION);
    PLIB_OC_BufferSizeSelect(PWM_1_use_OC_module,OC_BUFFER_SIZE_16BIT);
    PLIB_OC_Buffer16BitSet(PWM_1_use_OC_module,50); //Duty cycle=50% (initial)              -like 'OC?R' register
    
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(0);    //On (can be from 0 to 100)
            
    PLIB_TMR_Start(PWM_1_use_TIMER_module);
    PLIB_OC_Enable(PWM_1_use_OC_module);
    
    printf("\rPWM_1 FREQUENCY: %luHz",(PIC_PBCLK/(PWM_1_TIMER_PRESCALE*(PR2_data+1))));
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(unsigned char duty_cycle)
{
    unsigned int OCRS_data;
    
    OCRS_data=(PR2_data + 1) * ((float)duty_cycle / 100);
    PLIB_OC_PulseWidth16BitSet(PWM_1_use_OC_module,OCRS_data);//                           -like 'OC?RS' register    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PWM_2_INITIAL(void)
{
    /*Using TIMER_3, 16 bit*/  
    
    PLIB_OC_Disable(PWM_2_use_OC_module);
    
    PLIB_TMR_Stop(PWM_2_use_TIMER_module);
    PLIB_TMR_Counter16BitClear(PWM_2_use_TIMER_module);   //Reset
    PLIB_TMR_ClockSourceSelect(PWM_2_use_TIMER_module,TMR_CLOCK_SOURCE_PERIPHERAL_CLOCK);
    switch(PWM_2_TIMER_PRESCALE)
    {
        case 1:   PLIB_TMR_PrescaleSelect(PWM_2_use_TIMER_module,TMR_PRESCALE_VALUE_1);   break;
        case 2:   PLIB_TMR_PrescaleSelect(PWM_2_use_TIMER_module,TMR_PRESCALE_VALUE_2);   break; 
        case 4:   PLIB_TMR_PrescaleSelect(PWM_2_use_TIMER_module,TMR_PRESCALE_VALUE_4);   break;
        case 8:   PLIB_TMR_PrescaleSelect(PWM_2_use_TIMER_module,TMR_PRESCALE_VALUE_8);   break; 
        case 16:  PLIB_TMR_PrescaleSelect(PWM_2_use_TIMER_module,TMR_PRESCALE_VALUE_16);  break;
        case 32:  PLIB_TMR_PrescaleSelect(PWM_2_use_TIMER_module,TMR_PRESCALE_VALUE_32);  break; 
        case 64:  PLIB_TMR_PrescaleSelect(PWM_2_use_TIMER_module,TMR_PRESCALE_VALUE_64);  break;
        case 256: PLIB_TMR_PrescaleSelect(PWM_2_use_TIMER_module,TMR_PRESCALE_VALUE_256); break;          
    }

    PR3_data=( PIC_PBCLK / (PWM_2_FREQUENCY * PWM_2_TIMER_PRESCALE) ) - 1;  //The formula above
    PLIB_TMR_Period16BitSet(PWM_2_use_TIMER_module,PR3_data);    
    
    PLIB_OC_TimerSelect(PWM_2_use_OC_module,OC_TIMER_16BIT_TMR2);    
    PLIB_OC_ModeSelect(PWM_2_use_OC_module,OC_COMPARE_PWM_MODE_WITHOUT_FAULT_PROTECTION);
    PLIB_OC_BufferSizeSelect(PWM_2_use_OC_module,OC_BUFFER_SIZE_16BIT);
    PLIB_OC_Buffer16BitSet(PWM_2_use_OC_module,0xff);
    
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(0);    //On (can be from 0 to 100)
            
    PLIB_TMR_Start(PWM_2_use_TIMER_module);
    PLIB_OC_Enable(PWM_2_use_OC_module);
    
    printf("\rPWM_2 FREQUENCY: %luHz",(PIC_PBCLK/(PWM_2_TIMER_PRESCALE*(PR3_data+1))));
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PWM_2_SET_DUTY_CYCLE(unsigned char duty_cycle)
{
    unsigned int OCRS_data;
    
    OCRS_data=(PR3_data + 1) * ((float)duty_cycle / 100);
    PLIB_OC_PulseWidth16BitSet(PWM_2_use_OC_module,OCRS_data);//                           -like 'OC?RS' register     
}

  

