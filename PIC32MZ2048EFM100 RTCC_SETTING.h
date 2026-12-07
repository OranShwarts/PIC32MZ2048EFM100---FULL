//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         PIC32MZ2048EFM100   -   RTCC SETTING                                             //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define RTCC_HOURS          1
#define RTCC_MINUTES        2
#define RTCC_SECONDS        3
#define RTCC_DAYS           4
#define RTCC_MONTHS         5
#define RTCC_YEARS          6
#define RTCC_DAY_ON_WEEK    7
/////////////////////////////
#define RTCC_DELAY_BETWEEN_SETTING  PIC32MZ2048EFM100_delay_mSECONDS(200);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_RTCC_WATCH_SETTING(void);
void PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(unsigned char setting_mode,unsigned char mode,unsigned char limit_high,unsigned char limit_low);
void PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER_VIEW(unsigned char mode,unsigned char parameter_MSB,unsigned char parameter_LSB);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_RTCC_WATCH_SETTING(void)
{
    unsigned char check_year,check_month;
        
    PLIB_INT_Disable(INT_ID_0); //Disable all interrupts to the CPU
        
    PLIB_RTCC_WriteEnable(RTCC_ID_0);   //0xaa996655 and 0x556699aa to the SYSKET in MCU32
    PLIB_RTCC_Disable(RTCC_ID_0);
    while(PLIB_RTCC_RTCSyncStatusGet(RTCC_ID_0));  //Wait for clock to turn off

    PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_HOURS,24,0);  //User select parameter + save in internal register
    RTCC_DELAY_BETWEEN_SETTING;
    PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_MINUTES,60,0);  //User select parameter + save in internal register
    RTCC_DELAY_BETWEEN_SETTING;
    PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_SECONDS,60,0);  //User select parameter + save in internal register
    RTCC_DELAY_BETWEEN_SETTING;
    PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_YEARS,100,0);  //User select parameter + save in internal register
    RTCC_DELAY_BETWEEN_SETTING;
    PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_MONTHS,13,1);  //User select parameter + save in internal register
    RTCC_DELAY_BETWEEN_SETTING;

    //Every 4 years, February have only 28 days!
    check_year=PLIB_RTCC_RTCYearGet(RTCC_ID_0);
    check_year=check_year%4;    //Divide the year by 4 and take the 'sheherit' 
                
    check_month=PLIB_RTCC_RTCMonthGet(RTCC_ID_0);
    
    if(check_year==0 && check_month==2) //Check if the year divide by 4 and if it's February (2)
    {
        PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,30,1); //February, every 4 years
    }
    else
    {
        switch(check_month)
        {
            case 1: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,32,1);  break;  //January
            case 2: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,29,1);  break;  //February
            case 3: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,32,1);  break;  //March
            case 4: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,31,1);  break;  //April
            case 5: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,32,1);  break;  //May
            case 6: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,31,1);  break;  //June
            case 7: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,32,1);  break;  //July
            case 8: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,32,1);  break;  //August
            case 9: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,31,1);  break;  //September
            case 10:PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,32,1);  break;  //October
            case 11:PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,31,1);  break;  //November
            case 12:PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAYS,32,1);  break;  //December
        }
    }

    RTCC_DELAY_BETWEEN_SETTING;
    PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_WATCH,RTCC_DAY_ON_WEEK,7,0);  //User select parameter + save in internal register

    PLIB_RTCC_Enable(RTCC_ID_0); 
    while(!PLIB_RTCC_RTCSyncStatusGet(RTCC_ID_0));  //Wait for clock to turn on
    
    PLIB_INT_Enable(INT_ID_0); //Enable all interrupts to the CPU
    PLIB_INT_MultiVectorSelect(INT_ID_0);   
}
void PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(unsigned char setting_mode,unsigned char mode,unsigned char limit_high,unsigned char limit_low)
{
    /*
     * IMPORTANT: 
     * The ascii code (+0x30) is for lcd like 1602 or 12864, for TFT delete the (+0x30)!
     */
    
    signed char number=limit_low;
    unsigned char parameter_MSB,parameter_LSB,temp;
    
    /////////////////////////////////////////////////////////////////////////////
    do  //Read pushbottons
    {
        RTCC_DELAY_BETWEEN_SETTING;   
        PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER_VIEW(mode,0x5f,0x5f);//The sign of '_' - ascii
        RTCC_DELAY_BETWEEN_SETTING;
            
        if(RTCC_SW_UP==1)
        {
            number++;
            if(number==limit_high)
            {
                number=limit_low;
            }
        }

        if(RTCC_SW_DOWN==1)
        {
            number--;
            if(number==limit_low-1)
            {
                number=limit_high-1;
            }
        }
    
        parameter_MSB=number/10;     parameter_LSB=number%10;
        
        /////////////////////////////////////////////////////////////////////////////
        
        if(mode!=RTCC_DAY_ON_WEEK)
        {
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER_VIEW(mode,parameter_MSB+0x30,parameter_LSB+0x30);
        }
        else    //DAY ON WEEK only
        {
            LCD1602_SET_CURSOR(2,8);
            
            switch(parameter_LSB)
            {
                case 0:  LCD1602_WRITE_STRING(" SUNDAY"); break;
                case 1:  LCD1602_WRITE_STRING(" MONDAY"); break; 
                case 2:  LCD1602_WRITE_STRING(" TUESDY"); break;
                case 3:  LCD1602_WRITE_STRING(" WEDNES"); break; 
                case 4:  LCD1602_WRITE_STRING(" THURSD"); break;
                case 5:  LCD1602_WRITE_STRING(" FRIDAY"); break; 
                case 6:  LCD1602_WRITE_STRING(" SUTURD"); break;  
            }   
        }
    }
    while(RTCC_SW_WATCH_SET==0);
    /////////////////////////////////////////////////////////////////////////////
    
    temp=(parameter_MSB<<4)+parameter_LSB;  //Stick the high and low to a full number
    
    if(setting_mode==RTCC_SETTING_WATCH)    //Saving to registers - watch
    {        
        switch(mode)    
        {
            case RTCC_HOURS:        PLIB_RTCC_RTCHourSet   (RTCC_ID_0,temp);  break;
            case RTCC_MINUTES:      PLIB_RTCC_RTCMinuteSet (RTCC_ID_0,temp);  break;
            case RTCC_SECONDS:      PLIB_RTCC_RTCSecondSet (RTCC_ID_0,temp);  break;
            case RTCC_DAYS:         PLIB_RTCC_RTCDaySet    (RTCC_ID_0,temp);  break;
            case RTCC_MONTHS:       PLIB_RTCC_RTCMonthSet  (RTCC_ID_0,temp);  break;
            case RTCC_YEARS:        PLIB_RTCC_RTCYearSet   (RTCC_ID_0,temp);  break;
            case RTCC_DAY_ON_WEEK:  PLIB_RTCC_RTCWeekDaySet(RTCC_ID_0,temp);  break;
        }
    }
    if(setting_mode==RTCC_SETTING_ALARM)    //Saving to registers - alarm
    {        
        switch(mode)    
        {
            case RTCC_HOURS:        PLIB_RTCC_AlarmHourSet   (RTCC_ID_0,temp);  break;
            case RTCC_MINUTES:      PLIB_RTCC_AlarmMinuteSet (RTCC_ID_0,temp);  break;
            case RTCC_SECONDS:      PLIB_RTCC_AlarmSecondSet (RTCC_ID_0,temp);  break;
            case RTCC_DAYS:         PLIB_RTCC_AlarmDaySet    (RTCC_ID_0,temp);  break;
            case RTCC_MONTHS:       PLIB_RTCC_AlarmMonthSet  (RTCC_ID_0,temp);  break;
            case RTCC_DAY_ON_WEEK:  PLIB_RTCC_AlarmWeekDaySet(RTCC_ID_0,temp);  break;
        }                                    
    }
}
void PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER_VIEW(unsigned char mode,unsigned char parameter_MSB,unsigned char parameter_LSB)
{
    switch(mode)
    {
        case RTCC_HOURS:        rtcc_time[0]=parameter_MSB;   rtcc_time[1]=parameter_LSB;   
                                LCD1602_SET_CURSOR(1,0);
                                LCD1602_WRITE_CHAR(rtcc_time[0]);
                                LCD1602_WRITE_CHAR(rtcc_time[1]);
                                break;
        case RTCC_MINUTES:      rtcc_time[2]=parameter_MSB;   rtcc_time[3]=parameter_LSB;  
                                LCD1602_SET_CURSOR(1,3);
                                LCD1602_WRITE_CHAR(rtcc_time[2]);
                                LCD1602_WRITE_CHAR(rtcc_time[3]);
                                break;
        case RTCC_SECONDS:      rtcc_time[4]=parameter_MSB;   rtcc_time[5]=parameter_LSB;   
                                LCD1602_SET_CURSOR(1,6);
                                LCD1602_WRITE_CHAR(rtcc_time[4]);
                                LCD1602_WRITE_CHAR(rtcc_time[5]);
                                break;
        case RTCC_DAYS:         rtcc_date[0]=parameter_MSB;   rtcc_date[1]=parameter_LSB; 
                                LCD1602_SET_CURSOR(2,0);
                                LCD1602_WRITE_CHAR(rtcc_date[0]);
                                LCD1602_WRITE_CHAR(rtcc_date[1]);
                                break; 
        case RTCC_MONTHS:       rtcc_date[2]=parameter_MSB;   rtcc_date[3]=parameter_LSB;  
                                LCD1602_SET_CURSOR(2,3);
                                LCD1602_WRITE_CHAR(rtcc_date[2]);
                                LCD1602_WRITE_CHAR(rtcc_date[3]);
                                break;
        case RTCC_YEARS:        rtcc_date[4]=parameter_MSB;   rtcc_date[5]=parameter_LSB;   
                                LCD1602_SET_CURSOR(2,6);
                                LCD1602_WRITE_CHAR(rtcc_date[4]);
                                LCD1602_WRITE_CHAR(rtcc_date[5]);
                                break; 
        case RTCC_DAY_ON_WEEK:  rtcc_date[6]=parameter_MSB;                      
                                LCD1602_SET_CURSOR(2,9);
                                LCD1602_WRITE_CHAR(rtcc_date[6]);
                                LCD1602_WRITE_CHAR(rtcc_date[6]);
                                LCD1602_WRITE_CHAR(rtcc_date[6]);
                                LCD1602_WRITE_CHAR(rtcc_date[6]);
                                LCD1602_WRITE_CHAR(rtcc_date[6]);
                                LCD1602_WRITE_CHAR(rtcc_date[6]);                                
                                break;
    }    
}
