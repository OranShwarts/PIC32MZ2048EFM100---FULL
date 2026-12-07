//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            PIC32MZ2048EFM100   -   RTCC                                                  //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------------------***FUNCTIONS LIST***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/rtcc/plib_rtcc.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/int/plib_int.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/devcon/plib_devcon.h"
/*
 * LIBRARY FUNCTIONS (more can be find in the PDF):
 * 
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * |                    FUNCTION                                                    |                           DESCRIPTION                         |
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * void PLIB_RTCC_WriteEnable(RTCC_MODULE_ID index);                                Enables writing to the specific RTCC module's value registers.
 * void PLIB_RTCC_Disable(RTCC_MODULE_ID index);                                    Disables the specific RTCC module on the device.
 * void PLIB_RTCC_Enable(RTCC_MODULE_ID index);                                     Enables the specific RTCC module on the device.
 * bool PLIB_RTCC_RTCSyncStatusGet(RTCC_MODULE_ID index);                           The function returns the synchronization status bit.
 * Example:    while(!PLIB_RTCC_RTCSyncStatusGet(RTCC_ID_0));                       - wait untill the flag sets (WATCH FOR '!')
 * void PLIB_RTCC_RTCTimeSet(RTCC_MODULE_ID index,uint32_t data);                   Writes to the specific RTCC module's Time register.
 * Example:    PLIB_RTCC_RTCTimeSet(RTCC_ID_0,0x04153300);                          - Time = (04) 4 hours, (15) 15 minutes, (33) and 33 seconds
 * void PLIB_RTCC_RTCDateSet(RTCC_MODULE_ID index,uint32_t data);                   Writes to the specific RTCC module's Date register.
 * Example:    PLIB_RTCC_RTCDateSet(RTCC_ID_0,0x06102705);                          - Date = (06) 2006, (10) oct, (27) 27 on oct, (05) and Friday
 * void PLIB_RTCC_ClockOutputEnable(RTCC_MODULE_ID index);                          Enables the specific RTCC module's output pin.
 * void PLIB_RTCC_OutputSelect(RTCC_MODULE_ID index,RTCC_OUTPUT_SELECT data);       Selects which signal will be presented on the RTCC pin.
 * void PLIB_RTCC_DriftCalibrateSet(RTCC_MODULE_ID index,uint16_t calibrationbits); Sets the specific RTCC module's drift calibration bits.
 * uint32_t PLIB_RTCC_RTCHourGet(RTCC_MODULE_ID index);                             Returns the contents of the Hours bits in the specific RTCC module's Time register.
 * uint32_t PLIB_RTCC_RTCMinuteGet(RTCC_MODULE_ID index);                           Returns the contents of the Minutes bits in the specific RTCC module's Time register.
 * uint32_t PLIB_RTCC_RTCSecondGet(RTCC_MODULE_ID index);                           Returns the contents of the Seconds bits in the specific RTCC device's Time register.
 * uint32_t PLIB_RTCC_RTCDayGet(RTCC_MODULE_ID index);                              Returns the contents of the Days bits in the specific RTCC module's Date register.
 * uint32_t PLIB_RTCC_RTCMonthGet(RTCC_MODULE_ID index);                            Returns the contents of the Months bits in the specific RTCC module's Date register.
 * uint32_t PLIB_RTCC_RTCYearGet(RTCC_MODULE_ID index);                             Returns the contents of the Year bits in the specific RTCC module's Date register.
 * uint32_t PLIB_RTCC_RTCWeekDayGet(RTCC_MODULE_ID index);                          Returns the contents of the WeekDay bits in the specific RTCC module's Date register.
 * void PLIB_RTCC_RTCHourSet(RTCC_MODULE_ID index,uint32_t hour);                   Writes the contents of the Hours bits in the specific RTCC module's Time register.
 * void PLIB_RTCC_RTCMinuteSet(RTCC_MODULE_ID index,uint32_t minute);               Writes the contents of Minutes bits in the specific RTCC module's Time register.
 * void PLIB_RTCC_RTCSecondSet(RTCC_MODULE_ID index,uint32_t second);               Writes the contents of Seconds bits in the specific RTCC module's Time register.
 * void PLIB_RTCC_RTCDaySet(RTCC_MODULE_ID index,uint32_t day);                     Writes to the specific RTCC module's Date register.
 * void PLIB_RTCC_RTCMonthSet(RTCC_MODULE_ID index,uint32_t month);                 Writes to the specific RTCC module's Date register.
 * void PLIB_RTCC_RTCYearSet(RTCC_MODULE_ID index,uint32_t year);                   Writes to the specific RTCC module's Date register.
 * void PLIB_RTCC_RTCWeekDaySet(RTCC_MODULE_ID index,uint32_t weekday);             Writes to the specific RTCC module's Date register.
 * 
 * For ALARM mode:
 * void PLIB_RTCC_AlarmDisable(RTCC_MODULE_ID index);                               Disables the specific RTCC module's alarm.
 * void PLIB_RTCC_AlarmEnable(RTCC_MODULE_ID index);                                Enables the specific RTCC module's alarm.
 * void PLIB_RTCC_AlarmChimeDisable(RTCC_MODULE_ID index);                          Disables the specific RTCC module's chime. (alarm not forever)
 * void PLIB_RTCC_AlarmChimeEnable(RTCC_MODULE_ID index);                           Enables the specific RTCC module's chime. (alarm forever)
 * void PLIB_RTCC_AlarmHourSet(RTCC_MODULE_ID index,uint32_t hour);                 The function returns the contents of Hours bits in the specific RTCC module's Alarm Time register.
 * void PLIB_RTCC_AlarmMinuteSet(RTCC_MODULE_ID index,uint32_t minute);             Returns the contents of the Minutes bits in the specific RTCC module's Alarm Time register.
 * void PLIB_RTCC_AlarmSecondSet(RTCC_MODULE_ID index,uint32_t second);             Returns the contents of Seconds bits in the specific RTCC module's Alarm Time register.
 * void PLIB_RTCC_AlarmDaySet(RTCC_MODULE_ID index,uint32_t day);                   Writes to the specific RTCC module's Alarm Date value register.
 * void PLIB_RTCC_AlarmMonthSet(RTCC_MODULE_ID index,uint32_t month);               Writes to the specific RTCC module's Alarm Date register.
 * void PLIB_RTCC_AlarmWeekDaySet(RTCC_MODULE_ID index,uint32_t weekday);           Writes to the specific RTCC module's Alarm Date register.
 * void PLIB_RTCC_AlarmMaskModeSelect(RTCC_MODULE_ID index,RTCC_ALARM_MASK_CONFIGURATION data); Sets the specific RTCC module's alarm mask Configuration bits.
 * void PLIB_RTCC_AlarmRepeatCountSet(RTCC_MODULE_ID index,uint8_t data);           Sets the specific RTCC module's alarm repeat counter.
 * void PLIB_RTCC_AlarmTimeSet(RTCC_MODULE_ID index,uint32_t data);                 Writes to the specific RTCC module's Alarm Time register.
 * void PLIB_RTCC_AlarmDateSet(RTCC_MODULE_ID index,uint32_t data);                 Writes to the specific RTCC module's Alarm Date register.
 * uint32_t PLIB_RTCC_AlarmMonthGet(RTCC_MODULE_ID index);                          Returns the contents of the Month bits in the specific RTCC module's Alarm Date register.
 * bool PLIB_RTCC_AlarmSyncStatusGet(RTCC_MODULE_ID index);                         The function returns the synchronization status bit.
 * Example:    while(PLIB_RTCC_AlarmSyncStatusGet(RTCC_ID_0));                      - wait untill the flag sets (clock off)
 * 
 * From 'INTERRUPTS DRIVER':
 * void PLIB_INT_Disable(INT_MODULE_ID index);                                                                  Disables the generation of interrupts to the CPU.
 * void PLIB_INT_Enable(INT_MODULE_ID index);                                                                   Enables the generation of interrupts to the CPU.
 * void PLIB_INT_MultiVectorSelect(INT_MODULE_ID index);                                                        Configures the Interrupt Controller for Multiple Vector mode.
 * void PLIB_INT_SourceDisable(INT_MODULE_ID index, INT_SOURCE source);                                         Disables the interrupt source
 * void PLIB_INT_SourceEnable(INT_MODULE_ID index, INT_SOURCE source);                                          Enables the interrupt source.
 * void PLIB_INT_SourceFlagClear(INT_MODULE_ID index, INT_SOURCE source);                                       Clears the status of the interrupt flag for the selected source.
 * void PLIB_INT_VectorPrioritySet(INT_MODULE_ID index,INT_VECTOR vector,INT_PRIORITY_LEVEL priority);          Sets the priority of the interrupt vector.
 * void PLIB_INT_VectorSubPrioritySet(INT_MODULE_ID index,INT_VECTOR vector,INT_SUBPRIORITY_LEVEL subPriority); Sets the sub-priority of the interrupt vector. 
 * 
 * From 'DEVICE CONTROL DRIVER':
 * void PLIB_DEVCON_SystemUnlock(DEVCON_ID_0);                                  Executes the system unlock sequence. 
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*Lists the possible 'index':
RTCC_ID_0 
 */
/*Lists the possible 'RTCC_OUTPUT_SELECT data':
RTCC_OUTPUT_SECONDS_CLOCK,
RTCC_OUTPUT_ALARM_PULSE
 */
/*Lists the possible 'RTCC_ALARM_MASK_CONFIGURATION data'
RTCC_ALARM_EVERY_HALF_SECOND,
RTCC_ALARM_EVERY_SECOND,
RTCC_ALARM_EVERY_10_SECONDS,
RTCC_ALARM_EVERY_MINUTE,
RTCC_ALARM_EVERY_10_MINUTES,
RTCC_ALARM_EVERY_HOUR,
RTCC_ALARM_ONCE_A_DAY,
RTCC_ALARM_ONCE_A_WEEK,
RTCC_ALARM_ONCE_A_MONTH,
RTCC_ALARM_ONCE_A_YEAR
 */

/*RTCC pushbottons*/
#define RTCC_SW_WATCH_SET   P_RC3
#define RTCC_SW_ALARM_SET   P_RC4
#define RTCC_SW_UP          P_RG15
#define RTCC_SW_DOWN        P_RG8
//////////////////////////////////
#define RTCC_SETTING_WATCH  1
#define RTCC_SETTING_ALARM  2

unsigned char rtcc_time[6];
unsigned char rtcc_date[7];
unsigned char rtcc_alarm_flag=0;

#include "PIC32MZ2048EFM100 RTCC_SETTING.h"
#include "PIC32MZ2048EFM100 RTCC_ALARM.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_RTCC(void);
void PIC32MZ2048EFM100_RTCC_PRINT_DATA(void);
void PIC32MZ2048EFM100_RTCC_SETTING(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_RTCC(void)
{    
    PLIB_INT_Disable(INT_ID_0); //Disable all interrupts to the CPU
    
    /*Unlock System*/
    PLIB_DEVCON_SystemUnlock(DEVCON_ID_0);
    PLIB_RTCC_WriteEnable(RTCC_ID_0);   //0xaa996655 and 0x556699aa to the SYSKET in MCU32
    
    /*Setting time & date*/
    PLIB_RTCC_Disable(RTCC_ID_0);
    while(PLIB_RTCC_RTCSyncStatusGet(RTCC_ID_0));  //Wait for clock to turn off
    PLIB_RTCC_RTCTimeSet(RTCC_ID_0,0x00000000); //Reset time to:   00:00:00
    PLIB_RTCC_RTCDateSet(RTCC_ID_0,0x00010100); //Reset date to:   01/01/2000,sunday
    
    PLIB_RTCC_DriftCalibrateSet(RTCC_ID_0,0);   //Clear
    PLIB_RTCC_AlarmDisable(RTCC_ID_0);
    
    /*RTCC output pin - RD0*/
    PLIB_RTCC_OutputSelect(RTCC_ID_0,RTCC_OUTPUT_SECONDS_CLOCK);
    PLIB_RTCC_ClockOutputEnable(RTCC_ID_0);    
    
    PLIB_INT_Enable(INT_ID_0); //Enable all interrupts to the CPU
    PLIB_INT_MultiVectorSelect(INT_ID_0); 

    LCD1602_CLEAR();
    LCD1602_SET_CURSOR(1,10);
    LCD1602_WRITE_STRING("A-of");
    
    //PIC32MZ2048EFM100_RTCC_PRINT_DATA();
    
    //PIC32MZ2048EFM100_RTCC_WATCH_SETTING();   //Setting the time + date and than ENABLE the RTCC
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_RTCC_PRINT_DATA(void)
{
    /*
     * IMPORTANT: 
     * BCD code is 4 bits, from number 0 to 9.
     * The ascii code (+0x30) is for lcd like 1602 or 12864, for TFT delete the (+0x30)!
     */
    
    unsigned char temp;

    //TIME:
    temp=PLIB_RTCC_RTCHourGet(RTCC_ID_0);   
    rtcc_time[1]=(temp & 0x0f)+0x30;       //LSB of hours, delete 4 high bits, '+30h' to convert from BCD to ascii
    rtcc_time[0]=((temp & 0xf0)>>4)+0x30;  //MSB of hours, delete 4 low bits, '+30h' to convert from BCD to ascii
    temp=PLIB_RTCC_RTCMinuteGet(RTCC_ID_0);   
    rtcc_time[3]=(temp & 0x0f)+0x30;       //LSB of minutes, delete 4 high bits, '+30h' to convert from BCD to ascii
    rtcc_time[2]=((temp & 0xf0)>>4)+0x30;  //MSB of minutes, delete 4 low bits, '+30h' to convert from BCD to ascii
    temp=PLIB_RTCC_RTCSecondGet(RTCC_ID_0);   
    rtcc_time[5]=(temp & 0x0f)+0x30;       //LSB of seconds, delete 4 high bits, '+30h' to convert from BCD to ascii
    rtcc_time[4]=((temp & 0xf0)>>4)+0x30;  //MSB of seconds, delete 4 low bits, '+30h' to convert from BCD to ascii

    //Print on lcd:  
    LCD1602_SET_CURSOR(1,0);
    LCD1602_WRITE_CHAR(rtcc_time[0]);
    LCD1602_WRITE_CHAR(rtcc_time[1]);
    LCD1602_WRITE_CHAR(':');
    LCD1602_WRITE_CHAR(rtcc_time[2]);
    LCD1602_WRITE_CHAR(rtcc_time[3]);
    LCD1602_WRITE_CHAR(':');
    LCD1602_WRITE_CHAR(rtcc_time[4]);
    LCD1602_WRITE_CHAR(rtcc_time[5]);

    //DATE:
    temp=PLIB_RTCC_RTCDayGet(RTCC_ID_0);   
    rtcc_date[1]=(temp & 0x0f)+0x30;        //LSB of day, delete 4 high bits, '+30h' to convert from BCD to ascii
    rtcc_date[0]=((temp & 0xf0)>>4)+0x30;   //MSB of day, delete 4 low bits, '+30h' to convert from BCD to ascii
    temp=PLIB_RTCC_RTCMonthGet(RTCC_ID_0);   
    rtcc_date[3]=(temp & 0x0f)+0x30;        //LSB of month, delete 4 high bits, '+30h' to convert from BCD to ascii
    rtcc_date[2]=((temp & 0xf0)>>4)+0x30;   //MSB of month, delete 4 low bits, '+30h' to convert from BCD to ascii
    temp=PLIB_RTCC_RTCYearGet(RTCC_ID_0);   
    rtcc_date[5]=(temp & 0x0f)+0x30;        //LSB of year, delete 4 high bits, '+30h' to convert from BCD to ascii
    rtcc_date[4]=((temp & 0xf0)>>4)+0x30;   //MSB of year, delete 4 low bits, '+30h' to convert from BCD to ascii
    temp=PLIB_RTCC_RTCWeekDayGet(RTCC_ID_0);   
    rtcc_date[6]=temp & 0x0f;               //LSB of weekday, delete 4 high bits 
    
    //Print on lcd:  
    LCD1602_SET_CURSOR(2,0);
    LCD1602_WRITE_CHAR(rtcc_date[0]);
    LCD1602_WRITE_CHAR(rtcc_date[1]);
    LCD1602_WRITE_CHAR('/');
    LCD1602_WRITE_CHAR(rtcc_date[2]);
    LCD1602_WRITE_CHAR(rtcc_date[3]);
    LCD1602_WRITE_CHAR('/');
    LCD1602_WRITE_CHAR(rtcc_date[4]);
    LCD1602_WRITE_CHAR(rtcc_date[5]); 
    
    switch(rtcc_date[6])    //Weekday
    {
        case 0:  LCD1602_WRITE_STRING(" SUNDAY"); break;
        case 1:  LCD1602_WRITE_STRING(" MONDAY"); break; 
        case 2:  LCD1602_WRITE_STRING(" TUESDY"); break;
        case 3:  LCD1602_WRITE_STRING(" WEDNES"); break; 
        case 4:  LCD1602_WRITE_STRING(" THURSD"); break;
        case 5:  LCD1602_WRITE_STRING(" FRIDAY"); break; 
        case 6:  LCD1602_WRITE_STRING(" SUTURD"); break;        
    }
    
    if(rtcc_alarm_flag==1)
    {
        LCD1602_SET_CURSOR(1,10);
        LCD1602_WRITE_STRING("A-on");
    }
    else
    {
        LCD1602_SET_CURSOR(1,10);
        LCD1602_WRITE_STRING("A-of");       
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_RTCC_SETTING(void)
{
    if(RTCC_SW_WATCH_SET==1)
    {
        PIC32MZ2048EFM100_RTCC_WATCH_SETTING();
        RTCCMCP7940N_DOWNLOAD_TIME_and_DATE_from_PIC32();
    }
    if(RTCC_SW_ALARM_SET==1)
    {
        PIC32MZ2048EFM100_RTCC_ALARM_SETTING(); 
    }
}

