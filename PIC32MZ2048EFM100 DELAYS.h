//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            PIC32MZ2048EFM100   -   DELAYS                                                //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "C:/microchip/harmony/v1_07_01/framework/peripheral/tmr/plib_tmr.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/int/plib_int.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*Delays without TIMERS*/
unsigned long long delay_count;
//Delay macro:
#define DELAY_10nsec    for(delay_count=0;  delay_count<1;              delay_count++){}
#define DELAY_30nsec    for(delay_count=0;  delay_count<3;              delay_count++){}
#define DELAY_50nsec    for(delay_count=0;  delay_count<5;              delay_count++){}
#define DELAY_100nsec   for(delay_count=0;  delay_count<10;             delay_count++){}
#define DELAY_200nsec   for(delay_count=0;  delay_count<20;             delay_count++){}
#define DELAY_300nsec   for(delay_count=0;  delay_count<30;             delay_count++){}
#define DELAY_1usec     for(delay_count=0;  delay_count<100;            delay_count++){}
#define DELAY_10usec    for(delay_count=0;  delay_count<1000;           delay_count++){}
#define DELAY_50usec    for(delay_count=0;  delay_count<5000;           delay_count++){}
#define DELAY_100usec   for(delay_count=0;  delay_count<10000;           delay_count++){}
#define DELAY_1msec     for(delay_count=0;  delay_count<100000;         delay_count++){}
#define DELAY_1sec      for(delay_count=0;  delay_count<100000000;      delay_count++){}  //Calculation: 1sec= Pclk/2 cycles= 200,000,000/2 = 100,000,000
#define DELAY_1min      for(delay_count=0;  delay_count<6000000000;     delay_count++){}

////////////////////////
/*Delays with TIMERS*/
//(The values and registers setting can be calculate by the program 'MikroElectronika - Timer Calculator')
//Delay 32bit timers:
#define DELAY_TIMER32bit_TIMERS_4_5     1
#define DELAY_TIMER32bit_TIMERS_6_7     2
#define DELAY_TIMER32bit_TIMERS_8_9     3
//Interrupt mode:
#define DELAY_TIMER32bit_INT_ENABLE     1
#define DELAY_TIMER32bit_INT_DISABLE    2
//Time category:
#define DELAY_TIMER32bit_mSECONDS       1
#define DELAY_TIMER32bit_SECONDS        2
#define DELAY_TIMER32bit_MINUTES        3
#define DELAY_TIMER32bit_HOURS          4
//Time consts to calculate the period (PR4 master TIMER and PR5 slave TIMER as example):
/*
 * The formula to calculate the data to insert to the function 'PLIB_TMR_Period16BitSet()' for 1 milisecond:
 * ---------------------------------------------------------------------------------------------------------
 * PBCLK time period * Prescale * PR4_PR5 = time (in seconds)
 *      1/100MHz         256         ?      0.001 (for 1 milisec)
 *       10nsec          256         ?      0.001
 *                            ||
 *                           \||/
 *                            \/
 * PR4_PR5 = 0.001 / (10nsec * 256) = 390
 * 
 * The formula to calculate the data to insert to the function 'PLIB_TMR_Period16BitSet()' for 1 second:
 * -----------------------------------------------------------------------------------------------------
 * PBCLK time period * Prescale * PR4_PR5 = time (in seconds)
 *      1/100MHz         256         ?        1 (for 1 sec)
 *       10nsec          256         ?        1 
 *                            ||
 *                           \||/
 *                            \/
 * PR4_PR5 = 1 / (10nsec * 256) = 390,625
 * 
 * The formula to calculate the data to insert to the function 'PLIB_TMR_Period16BitSet()' for 1 minute:
 * -----------------------------------------------------------------------------------------------------
 * PBCLK time period * Prescale * PR4_PR5 = time (in seconds)
 *      1/100MHz         256         ?        60 (for 1 min)
 *       10nsec          256         ?        60 
 *                            ||
 *                           \||/
 *                            \/
 * PR4_PR5 = 60 / (10nsec * 256) = 23,437,500
 * 
 * The formula to calculate the data to insert to the function 'PLIB_TMR_Period16BitSet()' for 1 hour:
 * ---------------------------------------------------------------------------------------------------
 * PBCLK time period * Prescale * PR4_PR5 = time (in seconds)
 *      1/100MHz         256         ?      3600 (for 1 hour)
 *       10nsec          256         ?           3600 
 *                            ||
 *                           \||/
 *                            \/
 * PR4_PR5 = 3600 / (10nsec * 256) = 1,406,250,000
 */
#define DELAY_TIMER32bit_1_msec         390         //Limit is 11,012,736 miliseconds, (2^32) / 390
#define DELAY_TIMER32bit_1_sec          390625      //Limit is 10,995 seconds,         (2^32) / 390625
#define DELAY_TIMER32bit_1_min          23437500    //Limit is 183 minutes,            (2^32) / 23437500
#define DELAY_TIMER32bit_1_hour         1406250000  //Limit is 3 hours,                (2^32) / 1406250000
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * We are NOT using any TIMER for this delays!
 * Without interrupt.
 *
 * For 200Mhz ONLY!!!
 */
void PIC32MZ2048EFM100_delay_uSECONDS(unsigned long time);
void PIC32MZ2048EFM100_delay_mSECONDS(unsigned long time);
void PIC32MZ2048EFM100_delay_SECONDS(unsigned long time);
void PIC32MZ2048EFM100_delay_MINUTES(unsigned long time);

/*
 * Using 32bit TIMERS: TIMER_4 + TIMER_5 / TIMER_6 + TIMER_7 / TIMER_8 + TIMER_9
 * With/without interrupt.
 */
void PIC32MZ2048EFM100_DELAY_USING_32BIT_TIMER(unsigned char timer_32bit,unsigned char mode,unsigned char time_category,unsigned long time);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_delay_uSECONDS(unsigned long time)
{
    for(;time>0;time--)
    {
        DELAY_1usec;   
    }
}
void PIC32MZ2048EFM100_delay_mSECONDS(unsigned long time)
{
    for(;time>0;time--)
    {
        DELAY_1msec;   
    }
}
void PIC32MZ2048EFM100_delay_SECONDS(unsigned long time)
{
    for(;time>0;time--)
    {
        DELAY_1sec;   
    }
}
void PIC32MZ2048EFM100_delay_MINUTES(unsigned long time)
{
    for(;time>0;time--)
    {
        DELAY_1min;   
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_DELAY_USING_32BIT_TIMER(unsigned char timer_32bit,unsigned char mode,unsigned char time_category,unsigned long time)
{
    unsigned char timer_master,timer_slave,timer_slave_int;

    /*Choose the 32bit timer*/
    switch(timer_32bit)
    {
        case DELAY_TIMER32bit_TIMERS_4_5:
            timer_master   =TMR_ID_4;           //Control  
            timer_slave    =TMR_ID_5;           //Interrupt configuration
            timer_slave_int=INT_SOURCE_TIMER_5; //Interrupt 
            break;
        case DELAY_TIMER32bit_TIMERS_6_7:
            timer_master   =TMR_ID_6;           //Control
            timer_slave    =TMR_ID_7;           //Interrupt configuration
            timer_slave_int=INT_SOURCE_TIMER_7; //Interrupt 
            break;
        case DELAY_TIMER32bit_TIMERS_8_9:
            timer_master   =TMR_ID_8;           //Control
            timer_slave    =TMR_ID_9;           //Interrupt configuration
            timer_slave_int=INT_SOURCE_TIMER_9; //Interrupt 
            break;            
    }
    
    /*Configure the master-timer*/
    PLIB_TMR_Stop(timer_master);  
    PLIB_TMR_Mode32BitEnable(timer_master);
    PLIB_TMR_PrescaleSelect(timer_master,TMR_PRESCALE_VALUE_256);   //Consts value - Every 256 clock from PBCLK the TIMER increments by 1
    PLIB_TMR_ClockSourceSelect(timer_master,TMR_CLOCK_SOURCE_PERIPHERAL_CLOCK);
    PLIB_TMR_GateDisable(timer_master);
    
    /*Reset the 32bit timer*/
    PLIB_TMR_Counter16BitClear(timer_master);
    PLIB_TMR_Counter16BitClear(timer_slave);
    
    /*Calculate the period - the value to compare to TIMER to make the interrupt*/ 
    switch(time_category)
    {
        case DELAY_TIMER32bit_mSECONDS: time=DELAY_TIMER32bit_1_msec * time;    break;
        case DELAY_TIMER32bit_SECONDS:  time=DELAY_TIMER32bit_1_sec  * time;    break;
        case DELAY_TIMER32bit_MINUTES:  time=DELAY_TIMER32bit_1_min  * time;    break;
        case DELAY_TIMER32bit_HOURS:    time=DELAY_TIMER32bit_1_hour * time;    break;         
    }
    
    PLIB_TMR_Period16BitSet(timer_master,time); //Low 16 bits
    PLIB_TMR_Period16BitSet(timer_slave,(time>>16)); //High 16 bits   
    
    PLIB_INT_SourceFlagClear(INT_ID_0,timer_slave_int); 
    /*Choose the interrupt mode*/
    if(mode==DELAY_TIMER32bit_INT_DISABLE)  //Without interrupt
    {
        PLIB_INT_SourceDisable(INT_ID_0,timer_slave_int); 
        PLIB_TMR_Start(timer_master);
        while(!PLIB_INT_SourceFlagGet(INT_ID_0,timer_slave_int));    //Wait untill flag set
        PLIB_INT_SourceFlagClear(INT_ID_0,timer_slave_int);   
        PLIB_TMR_Stop(timer_master); 
    }
    else                                    //With interrupt
    {
        switch(timer_32bit)
        {
            case DELAY_TIMER32bit_TIMERS_4_5:
                PLIB_INT_VectorPrioritySet(INT_ID_0,_TIMER_5_VECTOR,INT_PRIORITY_LEVEL1);       //Set the interrupt priority: 1(small) - 7(high)          
                PLIB_INT_VectorSubPrioritySet(INT_ID_0,_TIMER_5_VECTOR,INT_SUBPRIORITY_LEVEL0); //Set the interrupt sub priority: 0(small) - 3(high)   
                break;
            case DELAY_TIMER32bit_TIMERS_6_7:
                PLIB_INT_VectorPrioritySet(INT_ID_0,_TIMER_7_VECTOR,INT_PRIORITY_LEVEL1);       //Set the interrupt priority: 1(small) - 7(high)           
                PLIB_INT_VectorSubPrioritySet(INT_ID_0,_TIMER_7_VECTOR,INT_SUBPRIORITY_LEVEL0); //Set the interrupt sub priority: 0(small) - 3(high) 
                break;
            case DELAY_TIMER32bit_TIMERS_8_9:
                PLIB_INT_VectorPrioritySet(INT_ID_0,_TIMER_9_VECTOR,INT_PRIORITY_LEVEL1);       //Set the interrupt priority: 1(small) - 7(high)           
                PLIB_INT_VectorSubPrioritySet(INT_ID_0,_TIMER_9_VECTOR,INT_SUBPRIORITY_LEVEL0); //Set the interrupt sub priority: 0(small) - 3(high) 
                break;         
        } 
        PLIB_INT_SourceEnable(INT_ID_0,timer_slave_int);
        PLIB_INT_Enable(INT_ID_0);
        PLIB_INT_MultiVectorSelect(INT_ID_0); 
        
        PLIB_TMR_Start(timer_master);        
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void __ISR(_TIMER_5_VECTOR,ipl1AUTO) _IntHandlertimer_4_5_Instance0(void)
{
    /*************************************************************************************************/
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    /*************************************************************************************************/
    
    if(PLIB_INT_SourceFlagGet(INT_ID_0,INT_SOURCE_TIMER_5))
    {
        PLIB_INT_SourceDisable(INT_ID_0,INT_SOURCE_TIMER_5); 
        PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_TIMER_5);
        PLIB_TMR_Stop(TMR_ID_4); 
//CPU_standby_green_LED=0;
        //Write here the code...
        printf("\rtimer 4 5");
    }

    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_TIMER_5);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void __ISR(_TIMER_7_VECTOR,ipl1AUTO) _IntHandlertimer_6_7_Instance0(void)
{
    /*************************************************************************************************/
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    /*************************************************************************************************/
    
    if(PLIB_INT_SourceFlagGet(INT_ID_0,INT_SOURCE_TIMER_7))
    {
        PLIB_INT_SourceDisable(INT_ID_0,INT_SOURCE_TIMER_7); 
        PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_TIMER_7);
        PLIB_TMR_Stop(TMR_ID_6);        
        //Write here the code...
        printf("\rtimer 6 7");        
    }

    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_TIMER_7);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void __ISR(_TIMER_9_VECTOR,ipl1AUTO) _IntHandlertimer_8_9_Instance0(void)
{
    /*************************************************************************************************/
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    /*************************************************************************************************/
    
    if(PLIB_INT_SourceFlagGet(INT_ID_0,INT_SOURCE_TIMER_9))
    {
        PLIB_INT_SourceDisable(INT_ID_0,INT_SOURCE_TIMER_9); 
        PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_TIMER_9);
        PLIB_TMR_Stop(TMR_ID_8);         
        //Write here the code...
        printf("\rtimer 8 9");        
    }

    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_TIMER_9);
}









