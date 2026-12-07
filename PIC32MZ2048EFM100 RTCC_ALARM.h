//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         PIC32MZ2048EFM100   -   RTCC ALARM                                               //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define RTCC_ALARM_MODE_HALF_SECOND         1
#define RTCC_ALARM_MODE_EVERY_SECOND        2
#define RTCC_ALARM_MODE_EVERY_10_SECONDS    3
#define RTCC_ALARM_MODE_EVERY_MINUTE        4    
#define RTCC_ALARM_MODE_EVERY_10_MINUTES    5
#define RTCC_ALARM_MODE_EVERY_HOUR          6    
#define RTCC_ALARM_MODE_ONCE_A_DAY          7    
#define RTCC_ALARM_MODE_ONCE_A_WEEK         8   
#define RTCC_ALARM_MODE_ONCE_A_MONTH        9    
#define RTCC_ALARM_MODE_ONCE_A_YEAR         10
//////////////////////////////////////////////
unsigned char rtcc_alarm_repeats_flag=0;
unsigned char rtcc_alarm_repeats=1;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_RTCC_ALARM_SETTING(void);
void PIC32MZ2048EFM100_RTCC_ALARM_SETTING_MODE_SELECT(unsigned char alarm_mode);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_RTCC_ALARM_SETTING(void)
{
    unsigned char alarm_mode=1,temp;
    
    LCD1602_CLEAR();
    LCD1602_SET_CURSOR(1,0);
    LCD1602_WRITE_STRING(" SETTING ALARM? ");
    LCD1602_SET_CURSOR(2,0);
    LCD1602_WRITE_STRING("UP-YES   DOWN-NO");
    
    while(RTCC_SW_UP==0 && RTCC_SW_DOWN==0);
    
    if(RTCC_SW_UP==1)
    {
        PLIB_INT_Disable(INT_ID_0); //Disable all interrupts to the CPU
        
        PLIB_RTCC_WriteEnable(RTCC_ID_0);   //0xaa996655 and 0x556699aa to the SYSKET in MCU32
        PLIB_RTCC_AlarmDisable(RTCC_ID_0);
        PLIB_RTCC_AlarmChimeDisable(RTCC_ID_0);
        
        while(PLIB_RTCC_AlarmSyncStatusGet(RTCC_ID_0));//Wait for clock to turn off
        
        PLIB_RTCC_AlarmTimeSet(RTCC_ID_0,0x00000000); //Reset time to:   00:00:00
        PLIB_RTCC_AlarmDateSet(RTCC_ID_0,0x00010100); //Reset date to:   01/01/2000,sunday   
        
        LCD1602_CLEAR();
        LCD1602_SET_CURSOR(1,0);
        LCD1602_WRITE_STRING("ALARM OPERATION:");
        LCD1602_SET_CURSOR(2,0);
        LCD1602_WRITE_STRING("UP-FOR. DOWN-ONE");

        while(RTCC_SW_UP==0 && RTCC_SW_DOWN==0);
        
        if(RTCC_SW_UP==1)   /*Alarm forever*/
        {
            PLIB_RTCC_AlarmRepeatCountSet(RTCC_ID_0,0);
            PLIB_RTCC_AlarmChimeEnable(RTCC_ID_0);  //Alarm forever 
            
            rtcc_alarm_repeats_flag=1;  //Sign as forever
        }
        else                /*Alarm one time/repeat*/
        {
            LCD1602_CLEAR();
            LCD1602_SET_CURSOR(1,0);
            LCD1602_WRITE_STRING("NO. OF REPEATS: ");
            
            rtcc_alarm_repeats=1;   //Reset
            
            do
            {
                LCD1602_SET_CURSOR(2,0);
                temp=rtcc_alarm_repeats/100;
                LCD1602_WRITE_CHAR(temp+0x30);
                temp=rtcc_alarm_repeats/10;
                temp=temp%10;                
                LCD1602_WRITE_CHAR(temp+0x30);
                temp=rtcc_alarm_repeats%10;                
                LCD1602_WRITE_CHAR(temp+0x30);
                
                PIC32MZ2048EFM100_delay_mSECONDS(200);  
                
                if(RTCC_SW_UP==1 && rtcc_alarm_repeats<256)
                {
                    rtcc_alarm_repeats++;
                }
                if(RTCC_SW_DOWN==1 && rtcc_alarm_repeats>1)
                {
                    rtcc_alarm_repeats--; 
                }
            }
            while(RTCC_SW_ALARM_SET==0);
            
            PLIB_RTCC_AlarmRepeatCountSet(RTCC_ID_0,(rtcc_alarm_repeats-1)); //'0' is one repeat! '1' is two repeats!...
            PLIB_RTCC_AlarmChimeDisable(RTCC_ID_0); //Alarm not forever (define by the 'repeat counter')

            rtcc_alarm_repeats_flag=0;  //Sign as not forever (defined by the 'rtcc_alarm_repeats')           
        }
        
        LCD1602_CLEAR();
        LCD1602_SET_CURSOR(1,0);
        LCD1602_WRITE_STRING(" SET ALARM MODE ");

        do
        {
            PIC32MZ2048EFM100_delay_mSECONDS(200);
            LCD1602_SET_CURSOR(2,0);
            
            switch(alarm_mode)
            {
                case RTCC_ALARM_MODE_HALF_SECOND:       LCD1602_WRITE_STRING("HALF_SECOND     ");   break;
                case RTCC_ALARM_MODE_EVERY_SECOND:      LCD1602_WRITE_STRING("EVERY_SECOND    ");   break;
                case RTCC_ALARM_MODE_EVERY_10_SECONDS:  LCD1602_WRITE_STRING("EVERY_10_SECONDS");   break;
                case RTCC_ALARM_MODE_EVERY_MINUTE:      LCD1602_WRITE_STRING("EVERY_MINUTE    ");   break; 
                case RTCC_ALARM_MODE_EVERY_10_MINUTES:  LCD1602_WRITE_STRING("EVERY_10_MINUTES");   break;
                case RTCC_ALARM_MODE_EVERY_HOUR:        LCD1602_WRITE_STRING("EVERY_HOUR      ");   break; 
                case RTCC_ALARM_MODE_ONCE_A_DAY:        LCD1602_WRITE_STRING("ONCE_A_DAY      ");   break;
                case RTCC_ALARM_MODE_ONCE_A_WEEK:       LCD1602_WRITE_STRING("ONCE_A_WEEK     ");   break;
                case RTCC_ALARM_MODE_ONCE_A_MONTH:      LCD1602_WRITE_STRING("ONCE_A_MONTH    ");   break;
                case RTCC_ALARM_MODE_ONCE_A_YEAR:       LCD1602_WRITE_STRING("ONCE_A_YEAR     ");   break;                
            }
            
            if(RTCC_SW_UP==1 && alarm_mode<10)
            {
                alarm_mode++;
            }
            if(RTCC_SW_DOWN==1 && alarm_mode>1)
            {
                alarm_mode--; 
            }
        }
        while(RTCC_SW_ALARM_SET==0);
        
        /*Setting the alarm mode*/
        PIC32MZ2048EFM100_RTCC_ALARM_SETTING_MODE_SELECT(alarm_mode);    

        while(PLIB_RTCC_AlarmSyncStatusGet(RTCC_ID_0));//Wait for clock to turn off
        
        PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_RTCC);
        PLIB_INT_VectorPrioritySet(INT_ID_0,INT_VECTOR_RTCC,INT_PRIORITY_LEVEL1);          
        PLIB_INT_VectorSubPrioritySet(INT_ID_0,INT_VECTOR_RTCC,INT_SUBPRIORITY_LEVEL0);
        PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_RTCC);
        
        PLIB_RTCC_AlarmEnable(RTCC_ID_0);
        
        PLIB_INT_Enable(INT_ID_0); //Enable all interrupts to the CPU
        PLIB_INT_MultiVectorSelect(INT_ID_0);
        
        rtcc_alarm_flag=1;
        
        LCD1602_CLEAR();
        LCD1602_SET_CURSOR(1,10);
        LCD1602_WRITE_STRING("A-on");
    }
    else
    {
        PLIB_INT_SourceDisable(INT_ID_0,INT_SOURCE_RTCC);
        PLIB_RTCC_AlarmDisable(RTCC_ID_0);
        
        rtcc_alarm_flag=0;
        
        LCD1602_CLEAR();
        LCD1602_SET_CURSOR(1,10);
        LCD1602_WRITE_STRING("A-of");
    }   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_RTCC_ALARM_SETTING_MODE_SELECT(unsigned char alarm_mode)
{
    unsigned char check_month;
               
    switch(alarm_mode)
    {
        case RTCC_ALARM_MODE_HALF_SECOND:               //Interrupt heppen when RTCC match: XX:XX:XX (HH:MM:SS) ('X' - doesn't mind)
            PLIB_RTCC_AlarmMaskModeSelect(RTCC_ID_0,RTCC_ALARM_EVERY_HALF_SECOND);
            break;
        case RTCC_ALARM_MODE_EVERY_SECOND:              //Interrupt heppen when RTCC match: XX:XX:XX (HH:MM:SS) ('X' - doesn't mind)       
            PLIB_RTCC_AlarmMaskModeSelect(RTCC_ID_0,RTCC_ALARM_EVERY_SECOND);            
            break;
        case RTCC_ALARM_MODE_EVERY_10_SECONDS:          //Interrupt heppen when RTCC match: XX:XX:X0 (HH:MM:SS) ('X' - doesn't mind)   
            PLIB_RTCC_AlarmSecondSet(RTCC_ID_0,0x00); 
            PLIB_RTCC_AlarmMaskModeSelect(RTCC_ID_0,RTCC_ALARM_EVERY_10_SECONDS);            
            break;
        case RTCC_ALARM_MODE_EVERY_MINUTE:              //Interrupt heppen when RTCC match: XX:XX:00 (HH:MM:SS) ('X' - doesn't mind)      
            PLIB_RTCC_AlarmSecondSet(RTCC_ID_0,0x00);         
            PLIB_RTCC_AlarmMaskModeSelect(RTCC_ID_0,RTCC_ALARM_EVERY_MINUTE);
            break; 
        case RTCC_ALARM_MODE_EVERY_10_MINUTES:          //Interrupt heppen when RTCC match: XX:X0:00 (HH:MM:SS) ('X' - doesn't mind) 
            PLIB_RTCC_AlarmMinuteSet(RTCC_ID_0,0x00); 
            PLIB_RTCC_AlarmSecondSet(RTCC_ID_0,0x00);
            PLIB_RTCC_AlarmMaskModeSelect(RTCC_ID_0,RTCC_ALARM_EVERY_10_MINUTES);            
            break;
        case RTCC_ALARM_MODE_EVERY_HOUR:
            LCD1602_CLEAR();        
            PIC32MZ2048EFM100_RTCC_PRINT_DATA();
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_MINUTES,60,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_SECONDS,60,0);  //User select parameter + save in internal register  
            PLIB_RTCC_AlarmMaskModeSelect(RTCC_ID_0,RTCC_ALARM_EVERY_HOUR);            
            break; 
        case RTCC_ALARM_MODE_ONCE_A_DAY:
            LCD1602_CLEAR();        
            PIC32MZ2048EFM100_RTCC_PRINT_DATA();            
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_HOURS,24,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_MINUTES,60,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_SECONDS,60,0);  //User select parameter + save in internal register   
            PLIB_RTCC_AlarmMaskModeSelect(RTCC_ID_0,RTCC_ALARM_ONCE_A_DAY);            
            break;
        case RTCC_ALARM_MODE_ONCE_A_WEEK:
            LCD1602_CLEAR();        
            PIC32MZ2048EFM100_RTCC_PRINT_DATA();            
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_HOURS,24,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_MINUTES,60,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_SECONDS,60,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAY_ON_WEEK,7,0);  //User select parameter + save in internal register   
            PLIB_RTCC_AlarmMaskModeSelect(RTCC_ID_0,RTCC_ALARM_ONCE_A_WEEK);            
            break;
        case RTCC_ALARM_MODE_ONCE_A_MONTH:
            LCD1602_CLEAR();        
            PIC32MZ2048EFM100_RTCC_PRINT_DATA();            
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_HOURS,24,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_MINUTES,60,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_SECONDS,60,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,29,1);   //The lowest limit ('29')   
            PLIB_RTCC_AlarmMaskModeSelect(RTCC_ID_0,RTCC_ALARM_ONCE_A_MONTH);            
            break;
        case RTCC_ALARM_MODE_ONCE_A_YEAR:
            LCD1602_CLEAR();        
            PIC32MZ2048EFM100_RTCC_PRINT_DATA();            
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_HOURS,24,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_MINUTES,60,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_SECONDS,60,0);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;
            PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_MONTHS,13,1);  //User select parameter + save in internal register
            RTCC_DELAY_BETWEEN_SETTING;

            //Culculating the DAYS every MONTH:
            check_month=PLIB_RTCC_AlarmMonthGet(RTCC_ID_0);

            switch(check_month)
            {
                case 1: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,32,1);  break;  //January
                case 2: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,29,1);  break;  //February
                case 3: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,32,1);  break;  //March
                case 4: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,31,1);  break;  //April
                case 5: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,32,1);  break;  //May
                case 6: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,31,1);  break;  //June
                case 7: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,32,1);  break;  //July
                case 8: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,32,1);  break;  //August
                case 9: PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,31,1);  break;  //September
                case 10:PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,32,1);  break;  //October
                case 11:PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,31,1);  break;  //November
                case 12:PIC32MZ2048EFM100_RTCC_SETTING_PARAMETER(RTCC_SETTING_ALARM,RTCC_DAYS,32,1);  break;  //December
            }   
            PLIB_RTCC_AlarmMaskModeSelect(RTCC_ID_0,RTCC_ALARM_ONCE_A_YEAR);            
            break;   
    } 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void __ISR(_RTCC_VECTOR, ipl1AUTO) _IntHandlerRTCC(void)
{
    /*************************************************************************************************/
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    /*************************************************************************************************/
    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_RTCC);
    
    //CPU_BUZZER(BUZZER_VOLUME_60);
    
    if(rtcc_alarm_repeats_flag==0)  //Check if the alarm set as 'one-time-alarm/repeat' (not forever)
    {
        rtcc_alarm_repeats--;   //Count the times the alarm heppens
        
        if(rtcc_alarm_repeats==0)
        {
            rtcc_alarm_flag=0;  //Print on lcd: no alarm            
        }
    }
     
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_RTCC);   
}