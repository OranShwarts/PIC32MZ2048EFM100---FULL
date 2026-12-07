//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                  PIC32MZ2048EFM100   -   COUNTER UP/COUNTER DOWN (using RTCC)                            //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define COUNTER_PIN                         P_RD0   //RTCC output pin
////////////////////////////////////////////
/*Pushbottons*/
#define COUNTER_SW_START__CONTINUE__SET     RTCC_SW_WATCH_SET   //Operation: START/CONTINUE 
#define COUNTER_SW_PAUSE__UP                RTCC_SW_ALARM_SET   //Operation: PAUSE/UP
#define COUNTER_SW_RESET__DOWN              RTCC_SW_UP          //Operation: RESET/DOWN
#define COUNTER_SW_EXIT__BUZZER             RTCC_SW_DOWN        //Operation: EXIT/BUZZER enable/disable
////////////////////////////////////////////
/*Modes of operation*/
#define COUNTER_MODE_UP                     1
#define COUNTER_MODE_DOWN                   2
/*Who sets the time*/
#define COUNTER_USER_SETS                   1   //For counter up and down
#define COUNTER_SOFTWARE_SETS               2   //For counter down only
//////////////////////////////////////////
unsigned char counter_hours=0,  counter_minutes=0,  counter_seconds=0;
unsigned char start_hours=0,    start_minutes=0,    start_seconds=0;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_COUNTER_APPLICATION(unsigned char set,unsigned char mode,unsigned char hours,unsigned char minutes,unsigned char seconds);
unsigned char PIC32MZ2048EFM100_COUNTER_UP(unsigned char buzzer_flag);
unsigned char PIC32MZ2048EFM100_COUNTER_DOWN(unsigned char buzzer_flag);
signed char PIC32MZ2048EFM100_COUNTER_DOWN_SET_HOURS(void);
signed char PIC32MZ2048EFM100_COUNTER_DOWN_SET_MINUTES(void);
signed char PIC32MZ2048EFM100_COUNTER_DOWN_SET_SECONDS(void);
signed char PIC32MZ2048EFM100_COUNTER_DOWN_SET_PARAMETER(signed char number,unsigned char limit_high,unsigned char limit_low);
void PIC32MZ2048EFM100_COUNTER_RESET(unsigned char set,unsigned char mode);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_COUNTER_APPLICATION(unsigned char set,unsigned char mode,unsigned char hours,unsigned char minutes,unsigned char seconds)
{
    unsigned char end_sign=0,exit_flag=0,buzzer_flag=1;
    signed char number;
  
    /*Set buzzer volume*/
    //CPU_BUZZER(BUZZER_VOLUME_20);

    /*Reset the time*/
    counter_hours=0;  counter_minutes=0;  counter_seconds=0;
    
    switch(mode)
    {
        case COUNTER_MODE_UP:
            LCD1602_CLEAR();
            LCD1602_SET_CURSOR(1,0);
            LCD1602_WRITE_STRING("   COUNTER UP   ");
            LCD1602_SET_CURSOR(2,0);
            LCD1602_WRITE_STRING("START       EXIT");
            break;
        case COUNTER_MODE_DOWN:
            LCD1602_CLEAR();
            LCD1602_SET_CURSOR(1,0);
            LCD1602_WRITE_STRING("  COUNTER DOWN  ");
            if(set==COUNTER_USER_SETS)
            {
                LCD1602_SET_CURSOR(2,0);
                LCD1602_WRITE_STRING("SET         EXIT");
            }
            else    //If software sets the time
            {
                /*Save the software time to the variable here*/
                counter_hours=hours;        start_hours=hours;                
                counter_minutes=minutes;    start_minutes=minutes;        
                counter_seconds=seconds;    start_seconds=seconds;       
        
                LCD1602_SET_CURSOR(2,0);
                LCD1602_WRITE_STRING("START       EXIT"); 
            }
            break;
    } 

    /*
     * Counter up:      start the counter or exit.
     * Counter down:    set the counter (start point) or exit
     */
  
    while(COUNTER_SW_START__CONTINUE__SET==0 && COUNTER_SW_EXIT__BUZZER==0);
        
    LCD1602_CLEAR();     
                          
    if(COUNTER_SW_START__CONTINUE__SET==1)
    {
        /*
         * Counter down:    set the counter (start point)
         */
        if(set==COUNTER_USER_SETS && mode==COUNTER_MODE_DOWN)   //Do only if the two options are correct
        {                            
            LCD1602_SET_CURSOR(1,0);                            
            LCD1602_WRITE_STRING("    00:00:00    ");
            LCD1602_SET_CURSOR(2,0);
            LCD1602_WRITE_STRING("UP          DOWN");
            
            number=PIC32MZ2048EFM100_COUNTER_DOWN_SET_HOURS();
            start_hours=number;       counter_hours=number;
            
            number=PIC32MZ2048EFM100_COUNTER_DOWN_SET_MINUTES();
            start_minutes=number;     counter_minutes=number;
            
            number=PIC32MZ2048EFM100_COUNTER_DOWN_SET_SECONDS();
            start_seconds=number;     counter_seconds=number;                                    
        }
        
        while(exit_flag==0)
        {
            LCD1602_SET_CURSOR(2,0);
            LCD1602_WRITE_STRING(" PRESS TO PAUSE ");
            
            if(buzzer_flag==1)
            {
                LCD1602_SET_CURSOR(1,15);
                LCD1602_WRITE_CUSTOM_CHARACTER(COUNTER_BUZZER);
            }
            
            do
            {
                /*Enable or disable buzzer*/
                if(COUNTER_SW_EXIT__BUZZER==1)
                {
                  buzzer_flag=!buzzer_flag; //Every push on this pushbottons turn on/off
                  
                  if(buzzer_flag==1)    //If buzzer enable' print on lcd the a 'sign'
                  {
                      LCD1602_SET_CURSOR(1,15);
                      LCD1602_WRITE_CUSTOM_CHARACTER(COUNTER_BUZZER);
                  }
                  else
                  {
                      LCD1602_SET_CURSOR(1,15);
                      LCD1602_WRITE_CHAR(' ');
                  }
                }
            
                /////////////////////////////////////////////////Count                
                //Print on lcd:  
                LCD1602_SET_CURSOR(1,4);
                LCD1602_WRITE_CHAR((counter_hours/10)+0x30);    //Hours MSB
                LCD1602_WRITE_CHAR((counter_hours%10)+0x30);    //Hours LSB
                LCD1602_WRITE_CHAR(':');
                LCD1602_WRITE_CHAR((counter_minutes/10)+0x30);  //Minutes MSB
                LCD1602_WRITE_CHAR((counter_minutes%10)+0x30);  //Minutes LSB
                LCD1602_WRITE_CHAR(':');
                LCD1602_WRITE_CHAR((counter_seconds/10)+0x30);  //Seconds MSB
                LCD1602_WRITE_CHAR((counter_seconds%10)+0x30);  //Seconds LSB
            
                //The RTCC output pin pulse (clocks): 
                //             ____(1)____
                //             |         |
                //_____(0)_____|         |_____(0)_____
                //
                while(COUNTER_PIN==0);
                while(COUNTER_PIN==1);
            
                switch(mode)
                {
                    case COUNTER_MODE_UP:   end_sign=PIC32MZ2048EFM100_COUNTER_UP(buzzer_flag);   break;
                    case COUNTER_MODE_DOWN: end_sign=PIC32MZ2048EFM100_COUNTER_DOWN(buzzer_flag); break;   
                }                
            }
            while(COUNTER_SW_PAUSE__UP==0 && end_sign==0);
            /////////////////////////////////////////////////
            
            //If 'pause' pressed and the counter not at the limit (99:59:59) (HH:MM:SS):
            if(COUNTER_SW_PAUSE__UP==1 && end_sign==0)
            {
                LCD1602_SET_CURSOR(1,1);
                LCD1602_WRITE_CHAR('(');LCD1602_WRITE_CHAR('P');LCD1602_WRITE_CHAR(')');
                LCD1602_SET_CURSOR(1,12);
                LCD1602_WRITE_CHAR('(');LCD1602_WRITE_CHAR('P');LCD1602_WRITE_CHAR(')');                
                LCD1602_SET_CURSOR(2,0);
                LCD1602_WRITE_STRING("CON.   R    EXIT");

                while(COUNTER_SW_START__CONTINUE__SET==0 && COUNTER_SW_RESET__DOWN==0 && COUNTER_SW_EXIT__BUZZER==0);               
                
                if(COUNTER_SW_START__CONTINUE__SET==1)
                {
                    LCD1602_SET_CURSOR(1,1);
                    LCD1602_WRITE_CHAR(' ');LCD1602_WRITE_CHAR(' ');LCD1602_WRITE_CHAR(' ');
                    LCD1602_SET_CURSOR(1,12);
                    LCD1602_WRITE_CHAR(' ');LCD1602_WRITE_CHAR(' ');LCD1602_WRITE_CHAR(' ');
                }
                
                if(COUNTER_SW_RESET__DOWN==1)
                {
                    PIC32MZ2048EFM100_COUNTER_RESET(set,mode);   
                }
            
                if(COUNTER_SW_EXIT__BUZZER==1)
                {
                    exit_flag=1;    //Exit from this application    
                }
            }
            
            //If the counter at the limit (99:59:59) (HH:MM:SS):
            if(end_sign==1)
            {
                LCD1602_CLEAR();                
                LCD1602_SET_CURSOR(1,0);
                LCD1602_WRITE_STRING("    XX:XX:XX    ");
                LCD1602_SET_CURSOR(2,0);
                LCD1602_WRITE_STRING("RESET       EXIT");                
                
                while(COUNTER_SW_RESET__DOWN==0 && COUNTER_SW_EXIT__BUZZER==0);
                                
                if(COUNTER_SW_RESET__DOWN==1)
                {
                    PIC32MZ2048EFM100_COUNTER_RESET(set,mode);
                }
            
                if(COUNTER_SW_EXIT__BUZZER==1)
                {
                    exit_flag=1;    //Exit from this application    
                }    
            }
        }        
    }
    
    LCD1602_CLEAR();
    
    /*Set buzzer volume*/
    //CPU_BUZZER(BUZZER_VOLUME_60);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char PIC32MZ2048EFM100_COUNTER_UP(unsigned char buzzer_flag)
{
    /*Every time come here, the counter increament by 1*/
    unsigned char end_sign=0;
    
    counter_seconds++;    
    if(counter_seconds==60)
    {
        if(buzzer_flag==1)
        {
            BUZZER_MAKE_SOUND();
        }                    
        
        counter_seconds=0;
        counter_minutes++;                    
        if(counter_minutes==60)
        {
            counter_minutes=0;
            counter_hours++;
            if(counter_hours==100)
            {
                end_sign=1;                      
            }
        }
    }

    return end_sign;
}
unsigned char PIC32MZ2048EFM100_COUNTER_DOWN(unsigned char buzzer_flag)
{
    /*Every time come here, the counter decreament by 1*/
    unsigned char end_sign=0;
    
    if((counter_seconds-1)<0)
    {
        if(buzzer_flag==1)
        {
            BUZZER_MAKE_SOUND();
        }
        
        if((counter_minutes-1)<0)
        {
            if((counter_hours-1)<0)
            {
                end_sign=1; 
            }
            else
            {
                counter_seconds=59;
                counter_minutes=59;
                counter_hours--;   
            }
        }
        else
        {
            counter_seconds=59;
            counter_minutes--;
        }
    }
    else
    {
        counter_seconds--;         
    }

    return end_sign;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
signed char PIC32MZ2048EFM100_COUNTER_DOWN_SET_HOURS(void)
{
    signed char number=0;
    
    do  
    {
        PIC32MZ2048EFM100_delay_mSECONDS(200);
        LCD1602_SET_CURSOR(1,4);
        LCD1602_WRITE_CHAR('_');LCD1602_WRITE_CHAR('_');
        PIC32MZ2048EFM100_delay_mSECONDS(200);
                
        number=PIC32MZ2048EFM100_COUNTER_DOWN_SET_PARAMETER(number,100,0);    
                
        LCD1602_SET_CURSOR(1,4);
        LCD1602_WRITE_CHAR((number/10)+0x30);LCD1602_WRITE_CHAR((number%10)+0x30);
    }
    while(COUNTER_SW_START__CONTINUE__SET==0);

    return number;
}
signed char PIC32MZ2048EFM100_COUNTER_DOWN_SET_MINUTES(void)
{
    signed char number=0;
    
    do  
    {
        PIC32MZ2048EFM100_delay_mSECONDS(200);
        LCD1602_SET_CURSOR(1,7);
        LCD1602_WRITE_CHAR('_');LCD1602_WRITE_CHAR('_');
        PIC32MZ2048EFM100_delay_mSECONDS(200);
                
        number=PIC32MZ2048EFM100_COUNTER_DOWN_SET_PARAMETER(number,60,0);    
                
        LCD1602_SET_CURSOR(1,7);
        LCD1602_WRITE_CHAR((number/10)+0x30);LCD1602_WRITE_CHAR((number%10)+0x30);
    }
    while(COUNTER_SW_START__CONTINUE__SET==0);

    return number;    
}
signed char PIC32MZ2048EFM100_COUNTER_DOWN_SET_SECONDS(void)
{
    signed char number=0;
    
    do  
    {
        PIC32MZ2048EFM100_delay_mSECONDS(200);
        LCD1602_SET_CURSOR(1,10);
        LCD1602_WRITE_CHAR('_');LCD1602_WRITE_CHAR('_');
        PIC32MZ2048EFM100_delay_mSECONDS(200);
                
        number=PIC32MZ2048EFM100_COUNTER_DOWN_SET_PARAMETER(number,60,0);    
                
        LCD1602_SET_CURSOR(1,10);
        LCD1602_WRITE_CHAR((number/10)+0x30);LCD1602_WRITE_CHAR((number%10)+0x30);
    }
    while(COUNTER_SW_START__CONTINUE__SET==0);

    return number;     
}
signed char PIC32MZ2048EFM100_COUNTER_DOWN_SET_PARAMETER(signed char number,unsigned char limit_high,unsigned char limit_low)
{
    if(COUNTER_SW_PAUSE__UP==1)
    {
        number++;
            
        if(number==limit_high)
        {
            number=limit_low;
        }
    }

    if(COUNTER_SW_RESET__DOWN==1)
    {
        number--;
        if(number==limit_low-1)
        {
            number=limit_high-1;
        }
    } 
    
    return number;
}
void PIC32MZ2048EFM100_COUNTER_RESET(unsigned char set,unsigned char mode)
{
    signed char number; 
    
    if(set==COUNTER_USER_SETS)
    {
        switch(mode)
        {
            case COUNTER_MODE_UP:
                //Reset the counter to 00:00:00
                counter_hours=0;counter_minutes=0;counter_seconds=0;
                    
                LCD1602_CLEAR(); 
                LCD1602_SET_CURSOR(1,0);
                LCD1602_WRITE_STRING("      RESET     ");
                LCD1602_SET_CURSOR(2,0);
                LCD1602_WRITE_STRING("START       EXIT");
    
                while(COUNTER_SW_START__CONTINUE__SET==0 && COUNTER_SW_EXIT__BUZZER==0);                              
                break;
            case COUNTER_MODE_DOWN: 
                LCD1602_CLEAR(); 
                LCD1602_SET_CURSOR(1,0);
                LCD1602_WRITE_STRING("      RESET     ");
                LCD1602_SET_CURSOR(2,0);
                LCD1602_WRITE_STRING("SET    R    EXIT");
                            
                while(COUNTER_SW_START__CONTINUE__SET==0 && COUNTER_SW_RESET__DOWN==0 && COUNTER_SW_EXIT__BUZZER==0);

                if(COUNTER_SW_START__CONTINUE__SET==1)  //Set a new start
                {
                    LCD1602_CLEAR(); 
                    LCD1602_SET_CURSOR(1,0);                            
                    LCD1602_WRITE_STRING("    00:00:00    ");                                
                    LCD1602_SET_CURSOR(2,0);
                    LCD1602_WRITE_STRING("UP          DOWN");
            
                    number=PIC32MZ2048EFM100_COUNTER_DOWN_SET_HOURS();
                    start_hours=number;       counter_hours=number;
            
                    number=PIC32MZ2048EFM100_COUNTER_DOWN_SET_MINUTES();
                    start_minutes=number;     counter_minutes=number;
            
                    number=PIC32MZ2048EFM100_COUNTER_DOWN_SET_SECONDS();
                    start_seconds=number;     counter_seconds=number; 
                }
                            
                if(COUNTER_SW_RESET__DOWN==1)   //Reset the counter to the last start
                {
                    counter_hours=      start_hours;
                    counter_minutes=    start_minutes;
                    counter_seconds=    start_seconds;  
                }
                break;
        } 
    }
    else    //If software sets the time
    {
        LCD1602_CLEAR(); 
        LCD1602_SET_CURSOR(1,0);
        LCD1602_WRITE_STRING("      RESET     ");
        LCD1602_SET_CURSOR(2,0);
        LCD1602_WRITE_STRING("START       EXIT");
        
        counter_hours=      start_hours;
        counter_minutes=    start_minutes;
        counter_seconds=    start_seconds; 
        
        while(COUNTER_SW_START__CONTINUE__SET==0 && COUNTER_SW_EXIT__BUZZER==0); 
    }
} 