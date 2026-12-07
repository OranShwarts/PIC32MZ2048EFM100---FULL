//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                           PIC32MZ2048EFM100 - RTCC MCP7940N (I2C)                                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/rtcc/plib_rtcc.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/int/plib_int.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/devcon/plib_devcon.h"

/*
 * IMPORTANT:
 * Used SPEED: 100Khz, 400Khz (=using this)
 *
 * All data saved by battery beckup
 *
 * PULLUP RESISTORS (recommended, but workes with 10Khom for all speeds!):
 * 10 khom for 100 kHz
 * 2  khom for 400 kHz and 1 MHz
 * 
 * MCP7940N functions:
 * Time and Date                    - use
 * Configuration and Trimming       - use
 * Alarm 0                          - unused
 * Alarm 1                          - unused
 * Power-Fail/Power-Up Time-Stamps  - use (The time-stamp module captures the time when primary power is lost and when it is restored)
 * SRAM (64 Bytes)                  - unused
 * 
 * We use the MCP7940N to keep Time and Date when POWER IS DOWN, in normal, we use the internal PIC32 RTCC! 
 * On power-up we update the PIC32's RTCC with MCP7940N's data.
 * If we setting the PIC32's RTCC, after that we set the MCP7940N also.
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*******************************************************************************************************/
#define RTCC_MCP7940N_use_I2C_module    I2C_ID_1            //Change the I2C used with this device
/*******************************************************************************************************/    
#define RTCC_MCP7940N_ADDRESS               0b11011110  //The 'slave' address for MCP7940N
////////////////////////////////////////////
//MEMORY MAP OF THE DEVICE:
//                                                        bit7     bit6     bit5     bit4     bit3     bit2     bit1     bit0
#define RTCC_MCP7940N_address_WATCH_SECONDS     0x00    //ST       SECTEN2  SECTEN1  SECTEN0  SECONE3  SECONE2  SECONE1  SECONE0
#define RTCC_MCP7940N_address_WATCH_MINUTES     0x01    //-        MINTEN2  MINTEN1  MINTEN0  MINONE3  MINONE2  MINONE1  MINONE0
#define RTCC_MCP7940N_address_WATCH_HOURS       0x02    //-        12/24    HRTEN1   HRTEN0   HRONE3   HRONE2   HRONE1   HRONE0
#define RTCC_MCP7940N_address_WATCH_WEEKDAY     0x03    //-        -        OSCRUN   PWRFAIL  VBATEN   WKDAY2   WKDAY1   WKDAY0
#define RTCC_MCP7940N_address_WATCH_DAY         0x04    //-        -        DATETEN1 DATETEN0 DATEONE3 DATEONE2 DATEONE1 DATEONE0
#define RTCC_MCP7940N_address_WATCH_MONTH       0x05    //-        -        LPYR     MTHTEN0  MTHONE3  MTHONE2  MTHONE1  MTHONE0
#define RTCC_MCP7940N_address_WATCH_YEAR        0x06    //YRTEN3   YRTEN2   YRTEN1   YRTEN0   YRONE3   YRONE2   YRONE1   YRONE0
/////////////////////////////////////////////
#define RTCC_MCP7940N_address_CONTROL           0x07    //OUT      SQWEN    ALM1EN   ALM0EN   EXTOSC   CRSTRIM  SQWFS1   SQWFS0
#define RTCC_MCP7940N_address_OSCTRIM           0x08    //SIGN     TRIMVAL6 TRIMVAL5 TRIMVAL4 TRIMVAL3 TRIMVAL2 TRIMVAL1 TRIMVAL0
/////////////////////////////////////////////
#define RTCC_MCP7940N_address_PWRDN_MINUTES     0x18    //-        MINTEN2  MINTEN1  MINTEN0  MINONE3  MINONE2  MINONE1  MINONE0
#define RTCC_MCP7940N_address_PWRDN_HOURS       0x19    //-        12/24    HRTEN1   HRTEN0   HRONE3   HRONE2   HRONE1   HRONE0
#define RTCC_MCP7940N_address_PWRDN_DAY         0x1a    //-        -        DATETEN1 DATETEN0 DATEONE3 DATEONE2 DATEONE1 DATEONE0
#define RTCC_MCP7940N_address_PWRDN_MNT_WDAY    0x1b    //WKDAY2   WKDAY1   WKDAY0   MTHTEN0  MTHONE3  MTHONE2  MTHONE1  MTHONE0
/////////////////////////////////////////////
#define RTCC_MCP7940N_address_PWRUP_MINUTES     0x1c    //-        MINTEN2  MINTEN1  MINTEN0  MINONE3  MINONE2  MINONE1  MINONE0
#define RTCC_MCP7940N_address_PWRUP_HOURS       0x1d    //-        12/24    HRTEN1   HRTEN0   HRONE3   HRONE2   HRONE1   HRONE0
#define RTCC_MCP7940N_address_PWRUP_DAY         0x1e    //-        -        DATETEN1 DATETEN0 DATEONE3 DATEONE2 DATEONE1 DATEONE0
#define RTCC_MCP7940N_address_PWRUP_MNT_WDAY    0x1f    //WKDAY2   WKDAY1   WKDAY0   MTHTEN0  MTHONE3  MTHONE2  MTHONE1  MTHONE0
/////////////////////////////////////////////
#define RTCC_MCP7940N_time_stamp_POWER_DOWN     1
#define RTCC_MCP7940N_time_stamp_POWER_UP       2
/////////////////////////////////////////////
unsigned char rtccmcp7940n_oscillator_flag=0;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RTCCMCP7940N_WRITE_BYTE(unsigned char internal_address,unsigned char data);
unsigned char RTCCMCP7940N_READ_BYTE(unsigned char internal_address);
///////////////////////////////////////
void RTCCMCP7940N_CHECK_IF_RUNNING(void);
void RTCCMCP7940N_DOWNLOAD_TIME_and_DATE_from_PIC32(void);
void RTCCMCP7940N_UPLOAD_TIME_and_DATE_to_PIC32(void);
void RTCCMCP7940N_READ_TIME_STAMP(unsigned char mode);
void RTCCMCP7940N_RESET_TIME_STAMP(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***MCP7940N WRITE BYTE***  ///////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RTCCMCP7940N_WRITE_BYTE(unsigned char internal_address,unsigned char data)
{
    PIC32MZ2048EFM100_I2C_START(RTCC_MCP7940N_use_I2C_module);                              //send Start
    PIC32MZ2048EFM100_I2C_ADDRESS(RTCC_MCP7940N_use_I2C_module,RTCC_MCP7940N_ADDRESS,I2C_WRITE);    //Send slave address - write operation
    PIC32MZ2048EFM100_I2C_WRITE(RTCC_MCP7940N_use_I2C_module,internal_address);              //Send address 
    PIC32MZ2048EFM100_I2C_WRITE(RTCC_MCP7940N_use_I2C_module,data);
    PIC32MZ2048EFM100_I2C_STOP_with_250msec_DELAY(RTCC_MCP7940N_use_I2C_module);             //Send Stop
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***MCP7940N READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char RTCCMCP7940N_READ_BYTE(unsigned char internal_address)
{
    unsigned char data;

    PIC32MZ2048EFM100_I2C_START(RTCC_MCP7940N_use_I2C_module);                              //send Start
    PIC32MZ2048EFM100_I2C_ADDRESS(RTCC_MCP7940N_use_I2C_module,RTCC_MCP7940N_ADDRESS,I2C_WRITE);    //Send slave address - write operation
    PIC32MZ2048EFM100_I2C_WRITE(RTCC_MCP7940N_use_I2C_module,internal_address);              //Send address
    PIC32MZ2048EFM100_I2C_RESTART(RTCC_MCP7940N_use_I2C_module);                            //send Restart
    PIC32MZ2048EFM100_I2C_ADDRESS(RTCC_MCP7940N_use_I2C_module,RTCC_MCP7940N_ADDRESS,I2C_READ);     //Send slave address - read operation
    data=PIC32MZ2048EFM100_I2C_READ(RTCC_MCP7940N_use_I2C_module,I2C_NACK);//NACK-stop
    PIC32MZ2048EFM100_I2C_STOP_with_250msec_DELAY(RTCC_MCP7940N_use_I2C_module);             //Send Stop

    return data;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***MCP7940N READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RTCCMCP7940N_CHECK_IF_RUNNING(void)
{
    unsigned char check_oscillator=0,counter;
    
    rtccmcp7940n_oscillator_flag=0; //Reset flag
    
    for(counter=0;counter<10 && rtccmcp7940n_oscillator_flag==0;counter++)
    {
        check_oscillator=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_SECONDS);
        check_oscillator=check_oscillator & 0x80;
        printf("\rST=%x",check_oscillator);
        
        if(check_oscillator==0x80)  //Check if 'ST'='1' - Oscillator enabled 
        {
            rtccmcp7940n_oscillator_flag=1; //MCP7940N Oscillator is enabled        
        }
    }
    
    if(rtccmcp7940n_oscillator_flag==1)
    {
        printf("\rMCP7940N is running");
    }
    else
    {
        printf("\rMCP7940N isn't running");
    }    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***MCP7940N READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RTCCMCP7940N_DOWNLOAD_TIME_and_DATE_from_PIC32(void)
{
    unsigned char check_oscillator=0,temp;
    
    /*Stop the oscillator*/
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_SECONDS,0x00);  //'ST'='0' - Oscillator disabled
    do
    {
        //I2C_delay_between_COMMANDS;        
        check_oscillator=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_WEEKDAY);
        check_oscillator=check_oscillator * 0x40;   //Delete all except 'OSCRUN' bit
    }
    while(check_oscillator==0x40); //Wait to 'OSCRUN'='0' - Oscillator is disabled and doesn't run

    /*Upload the TIME and DATE from internal RTCC PIC32*/ 
    temp=PLIB_RTCC_RTCMinuteGet(RTCC_ID_0);
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_MINUTES,temp);
    temp=PLIB_RTCC_RTCHourGet(RTCC_ID_0);
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_HOURS,temp);
    temp=PLIB_RTCC_RTCWeekDayGet(RTCC_ID_0);
    temp=temp + 0x08;   //'VBATEN'='1' - VBAT input is enabled
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_WEEKDAY,temp);    
    temp=PLIB_RTCC_RTCDayGet(RTCC_ID_0);
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_DAY,temp);   
    temp=PLIB_RTCC_RTCMonthGet(RTCC_ID_0);
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_MONTH,temp);   
    temp=PLIB_RTCC_RTCYearGet(RTCC_ID_0);   
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_YEAR,temp);
    
    //Control registers
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_CONTROL,0x40);    //'SQWEN'='1' - Enable Square Wave Clock Output mode, 'SQWFS'='00' - 1Hz     
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_OSCTRIM,0x00);    //Unused
    
    /*Start the oscillator*/
    temp=PLIB_RTCC_RTCSecondGet(RTCC_ID_0);
    temp=temp + 0x80;   //'ST'='1' - Oscillator enabled
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_SECONDS,temp);   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***MCP7940N READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RTCCMCP7940N_UPLOAD_TIME_and_DATE_to_PIC32(void)
{
    unsigned char temp;
    
    /*Disable PIC32's RTCC*/
    PLIB_INT_Disable(INT_ID_0); //Disable all interrupts to the CPU
        
    PLIB_RTCC_WriteEnable(RTCC_ID_0);   //0xaa996655 and 0x556699aa to the SYSKET in MCU32
    PLIB_RTCC_Disable(RTCC_ID_0);
    while(PLIB_RTCC_RTCSyncStatusGet(RTCC_ID_0));  //Wait for clock to turn off

    /*Read MCP7940N registers and write to PIC32's RTCC*/
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_HOURS);
    PLIB_RTCC_RTCHourSet(RTCC_ID_0,temp);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_MINUTES);
    PLIB_RTCC_RTCMinuteSet(RTCC_ID_0,temp);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_SECONDS);
    temp=temp & 0x7f;   //Delete 'ST'
    PLIB_RTCC_RTCSecondSet(RTCC_ID_0,temp);   
    
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_DAY);    
    PLIB_RTCC_RTCDaySet(RTCC_ID_0,temp);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_MONTH);
    temp=temp & 0x1f;   //Delete 'LPYR'   
    PLIB_RTCC_RTCMonthSet(RTCC_ID_0,temp);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_YEAR);
    PLIB_RTCC_RTCYearSet(RTCC_ID_0,temp);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_WEEKDAY);
    temp=temp & 0x07;   //Delete 'OSCRUN', 'PWRFAIL', 'VBATEN'   
    PLIB_RTCC_RTCWeekDaySet(RTCC_ID_0,temp);
    
    /*Enable PIC32's RTCC*/    
    PLIB_RTCC_Enable(RTCC_ID_0); 
    while(!PLIB_RTCC_RTCSyncStatusGet(RTCC_ID_0));  //Wait for clock to turn on
    
    PLIB_INT_Enable(INT_ID_0); //Enable all interrupts to the CPU
    PLIB_INT_MultiVectorSelect(INT_ID_0); 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***MCP7940N READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RTCCMCP7940N_READ_TIME_STAMP(unsigned char mode)
{
    unsigned char temp,min_l,min_h,hour_l,hour_h,day_l,day_h,mon_l,mon_h,wday;       
    
    if(mode==RTCC_MCP7940N_time_stamp_POWER_DOWN){  temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_PWRDN_MINUTES);   }
    else                                         {  temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_PWRUP_MINUTES);   }
    min_h=temp & 0xf0;
    min_h=min_h>>4;
    min_h=min_h + 0x30; //Convert to ascii            
    min_l=temp & 0x0f;
    min_l=min_l + 0x30; //Convert to ascii
    
    if(mode==RTCC_MCP7940N_time_stamp_POWER_DOWN){  temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_PWRDN_HOURS);   }
    else                                         {  temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_PWRUP_HOURS);   }    
    hour_h=temp & 0xf0;
    hour_h=hour_h>>4;
    hour_h=hour_h + 0x30; //Convert to ascii            
    hour_l=temp & 0x0f;
    hour_l=hour_l + 0x30; //Convert to ascii
    
    if(mode==RTCC_MCP7940N_time_stamp_POWER_DOWN){  temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_PWRDN_DAY);   }
    else                                         {  temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_PWRUP_DAY);   }    
    day_h=temp & 0xf0;
    day_h=day_h>>4;
    day_h=day_h + 0x30; //Convert to ascii            
    day_l=temp & 0x0f;
    day_l=day_l + 0x30; //Convert to ascii
    
    if(mode==RTCC_MCP7940N_time_stamp_POWER_DOWN){  temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_PWRDN_MNT_WDAY);   }
    else                                         {  temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_PWRUP_MNT_WDAY);   }     
    mon_h=temp & 0x10;
    mon_h=mon_h>>4;
    mon_h=mon_h + 0x30; //Convert to ascii            
    mon_l=temp & 0x0f;
    mon_l=mon_l + 0x30; //Convert to ascii
    wday=temp & 0xe0;
    wday=wday>>5;  
    
    if(mode==RTCC_MCP7940N_time_stamp_POWER_DOWN){  printf("\rLAST TIME THAT THE SYSTEM POWER DOWN: on ");  }
    else                                         {  printf("\rLAST TIME THAT THE SYSTEM POWER UP: on ");    }
    switch(wday)
    {
        case 0: printf("SUNDAY ");  break;
        case 1: printf("MONDAY ");  break;
        case 2: printf("TUESDY ");  break;
        case 3: printf("WEDNES ");  break;
        case 4: printf("THURSD ");  break;
        case 5: printf("FRIDAY ");  break;
        case 6: printf("SUTURD ");  break;        
    }
    printf("%c%c/%c%c at %c%c:%c%c",day_h,day_l,mon_h,mon_l,hour_h,hour_l,min_h,min_l);
    
    /*Ask if to reset the time stamp - ONLY AFTER RESET THE MCP7940N WILL SAVE THE NEW TIMES*/    
    printf("\rDo you want to resrt the TIME STAMP? (Y/N)");
    do
    {
        temp=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
    }
    while(temp=='\0');
    if(temp=='Y')
    {
        RTCCMCP7940N_RESET_TIME_STAMP();    
    }           
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***MCP7940N READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RTCCMCP7940N_RESET_TIME_STAMP(void)
{
    unsigned char temp;    
    
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_WEEKDAY);
    temp=temp & 0x0f;   //Stay as is 'VBATEN' and week day, write 'PWRFAIL'='0' ro resete time stamp
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_WEEKDAY,temp);
    
    printf("\rMCP7940N time stamp RESET!");
}

