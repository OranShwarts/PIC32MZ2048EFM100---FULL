//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                   PIC32MZ2048EFM100   -   AM2302 (DHT22) and DS18B20                                     //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * AM2302 and DS18B20 are TEMPRATURE sensors (AM2302 also HUMIDITY).
 * AM2302 (DHT22): VCC=3.3v   temprature range=(-40) to 80   temprature accuracy=(-+1)   humidity range=0 to 100%   humidity accuarcy=(-+2)   delay between reads=2sec
 * DS18B20:        VCC=3.3v   temprature range=(-55) to 125  temprature accuracy=(-+0.5) delay between reads=750msec
 * DS18B20 NOTE: Don't connect few ds18b20 on the same PIC's pin, because you won't be able to reconize from which of the sensors 
 * you got the temprature/data. You just have the ROM CODEs, not the place!
*/

#include <string.h> 
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/ports/plib_ports.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define TEMPRATURE_SENSOR_select_PIN            P_RB7   //Choose here the pin used to control the RELAY to switch between the 2 sensors 
#define AM2302_SENSOR                           TEMPRATURE_SENSOR_select_PIN=0;
#define DS18B20_SENSOR                          TEMPRATURE_SENSOR_select_PIN=1;
////////////////////////////////////////////////
#define TEMPRATURE_SENSOR_read_PIN              P_RA10   //Choose here the pin used to read the data from the 2 sensors 
#define TEMPRATURE_SENSOR_direction_input_PIN   PLIB_PORTS_PinDirectionInputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_9);    //RG9
#define TEMPRATURE_SENSOR_direction_output_PIN  PLIB_PORTS_PinDirectionOutputSet(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_9);     //RG9 
////////////////////////////////////////////////
#define DS18B20_ROM_command_SKIP_ROM                    0xcc
#define DS18B20_ROM_command_ALARM_SEARCH                0xec
///////////////
#define DS18B20_SCRATCHPAD_command_READ_POWER_SUPPLY    0xb4
#define DS18B20_SCRATCHPAD_command_CONVERT_T            0x44
#define DS18B20_SCRATCHPAD_command_WRITE_SCRATCHPAD     0x4e
#define DS18B20_SCRATCHPAD_command_READ_SCRATCHPAD      0xbe
#define DS18B20_SCRATCHPAD_command_COPY_SCRATCHPAD      0x48
#define DS18B20_SCRATCHPAD_command_RECALL_E2            0xb8
///////////////
#define DS18B20_SET     P_RC3
#define DS18B20_UP      P_RG15
#define DS18B20_DOWN    P_RG8
//**************************************************************
unsigned char am2302_data[42]="0";
unsigned char am2302_temprature[5]="0";
unsigned char am2302_humidity[5]="0";
///////////////////////////
unsigned char ds18b20_temprature[7]="0";
unsigned char ds18b20_temprature_limit_high[7]="0";
unsigned char ds18b20_temprature_limit_low[7]="0";
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void AM2302_READ_SENSOR(void);
unsigned char AM2302_START_and_RESPONSE(void);
void AM2302_READ_40bit_DATA(void);
unsigned char AM2302_TIME_OF_PULSE(unsigned char voltage_now,unsigned int time_limit_in_usec);
///////////////////////////
void DS18B20_TEST_COMMUNICATION(void);                  //For test only: write TH+TL+CONFIG and read the scratchpad (TH+TL+CONFIG) 
void DS18B20_KIND_OF_POWER_SUPLY(void);                 //Check the way the DS18B20 is connected (normal/parasite)
void DS18B20_SET_HIGH_LIMIT_and_LOW_LIMIT_ALARMS(void); //Set the limits
void DS18B20_READ_DATA_IN_EEPROM_and_SCRATCHPAD(void);  //Read the data saved in the EEPROM
void DS18B20_READ_SENSOR(void);                         //Read temprature
unsigned char DS18B20_CHECK_IF_ALARM_ACTIVATED(void);   //Check if the temprature is beyond/below the limits ('0'-no alarm, '1'-alarm)
///////////
unsigned char DS18B20_START_and_RESPONSE(void);
void DS18B20_WRITE_BIT(unsigned char data);
void DS18B20_WRITE_BYTE(unsigned char data);
unsigned char DS18B20_READ_BIT(void);
unsigned char DS18B20_READ_BYTE(void);
unsigned char DS18B20_SET_ALARM(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void AM2302_READ_SENSOR(void)
{
    unsigned char flag,place,time,humidity_high,humidity_low,temprature_high,temprature_low,parity;
    unsigned int temp;

    flag=AM2302_START_and_RESPONSE();
    if(flag==1)
    {
        //printf("\rAM2302 START+RESPONSE - GOOD");
        
        AM2302_READ_40bit_DATA();
                
        time=AM2302_TIME_OF_PULSE(0,55);
        if(time<55)
        {
            place=0;
            for(;place<8;place++) {  humidity_high=(humidity_high<<1) + am2302_data[place];     }//printf("\rhumidity_high=%x",humidity_high);
            for(;place<16;place++){  humidity_low=(humidity_low<<1) + am2302_data[place];       }//printf("\rhumidity_low=%x",humidity_low);        
            for(;place<24;place++){  temprature_high=(temprature_high<<1) + am2302_data[place]; }//printf("\rtemprature_high=%x",temprature_high);        
            for(;place<32;place++){  temprature_low=(temprature_low<<1) + am2302_data[place];   }//printf("\rtemprature_low=%x",temprature_low);        
            for(;place<40;place++){  parity=(parity<<1) + am2302_data[place];                   }//printf("\rparity=%x",parity);

            flag=(humidity_high + humidity_low + temprature_high + temprature_low) & 0xff;
            //printf("\rflag= %x",flag);
            if(flag==parity)
            {
                temp=(temprature_high<<8) + temprature_low;
                am2302_temprature[0]=(temp/100) + 0x30;          //Save character: x _._
                am2302_temprature[1]=((temp%100) / 10) + 0x30;   //Save character: _ x._
                am2302_temprature[2]='.';                                       
                am2302_temprature[3]=((temp%100) % 10) + 0x30;   //Save character: _ _.x                  

                temp=(humidity_high<<8) + humidity_low;
                am2302_humidity[0]=(temp/100) + 0x30;            //Save character: x _._
                am2302_humidity[1]=((temp%100) / 10) + 0x30;     //Save character: _ x._ 
                am2302_humidity[2]='.';                 
                am2302_humidity[3]=((temp%100) % 10) + 0x30;     //Save character: _ _.x   
                
                printf("\ram2302_temprature= %s",am2302_temprature);
                printf("\ram2302_humidity  = %s",am2302_humidity);                
            }
            else
            {
                printf("\rAM2302 PARITY ERROR");    
            }
        }
        else
        {
            printf("\rCouldn't communicate with AM2302=LAST PULSE ERROR");    
        }            
    }
    else
    {
        printf("\rCouldn't communicate with AM2302=START/RESPONE ERROR");    
    }        
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char AM2302_START_and_RESPONSE(void)
{
    unsigned char flag=0,time;
    
    /*PIC controlls the data line*/
    TEMPRATURE_SENSOR_direction_output_PIN;
    
    /*PIC sends a START request*/
    TEMPRATURE_SENSOR_read_PIN=0;
    PIC32MZ2048EFM100_delay_mSECONDS(18);   //'0', 18 milisecons from 20 miliseconds max     
    TEMPRATURE_SENSOR_read_PIN=1;
    PIC32MZ2048EFM100_delay_uSECONDS(10);   //'1', 10 microseconds from 20 microseconds min, to let the AM2302 to react
    
    /*PIC releases the data line - AM2302 controlls the data line*/    
    TEMPRATURE_SENSOR_direction_input_PIN;

    /*Wait the AM2302 will send the RESPONSE*/
    time=AM2302_TIME_OF_PULSE(1,200); 
    if(time<200)
    {
        /*AM2302 sends the RESPONSE*/
        time=AM2302_TIME_OF_PULSE(0,85);        //'0', 85 microseconds max
        if(time<85)
        {
            time=AM2302_TIME_OF_PULSE(1,85);    //'1', 85 microseconds max
            if(time<85)
            {
                flag=1;
            }            
        }
    }
    
    return flag;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void AM2302_READ_40bit_DATA(void)
{
    unsigned char time,place;
    
    for(place=0;place<40;place++)
    {
        /*Wait the AM2302 will send '1' in the DATA bit*/
        while(TEMPRATURE_SENSOR_read_PIN==0);
        time=AM2302_TIME_OF_PULSE(1,75);    //The time of pulse for '1'
        if(time<=30)
        {
            am2302_data[place]=0;
        }
        else
        {
            am2302_data[place]=1;
        }
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char AM2302_TIME_OF_PULSE(unsigned char voltage_now,unsigned int time_limit_in_usec)
{
    unsigned char time=0;
    
    /*Count the time in microseconds of the pulse, untill a voltage change or the limit time*/
    do
    {
        DELAY_1usec;
        time++;
    }
    while(TEMPRATURE_SENSOR_read_PIN==voltage_now && time<=time_limit_in_usec);    //Check for 5 seconds max, if not idle-AM2302 has an error 

    return time;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void DS18B20_TEST_COMMUNICATION(void)
{
    unsigned char flag,data,buffer[11]="0";
    
    flag=DS18B20_START_and_RESPONSE();
    if(flag==1)
    {           
        printf("\rTEST_COMMUNICATION: now writing...");
        DS18B20_WRITE_BYTE(DS18B20_ROM_command_SKIP_ROM);
        DS18B20_WRITE_BYTE(DS18B20_SCRATCHPAD_command_WRITE_SCRATCHPAD);
        DS18B20_WRITE_BYTE(0x55);    //TH 
        DS18B20_WRITE_BYTE(0xaa);    //TL 
        DS18B20_WRITE_BYTE(0x7f);    //CONFIG (12 bits resolution)
                
        flag=DS18B20_START_and_RESPONSE();
        if(flag==1)
        {
            printf("now reading...");
            DS18B20_WRITE_BYTE(DS18B20_ROM_command_SKIP_ROM);           
            DS18B20_WRITE_BYTE(DS18B20_SCRATCHPAD_command_READ_SCRATCHPAD);
            for(data=0;data<9;data++)
            {
                buffer[data]=DS18B20_READ_BYTE();    
            }
                    
            if(buffer[2]==0x55 && buffer[3]==0xaa && buffer[4]==0x7f)
            {
                printf("SUCCESS!");    
            }
            else
            {
                printf("ERROR!");                        
            }
        }
                
        DS18B20_START_and_RESPONSE();
    }    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void DS18B20_KIND_OF_POWER_SUPLY(void)
{
    unsigned char flag,data;    
            
    flag=DS18B20_START_and_RESPONSE();
    if(flag==1)
    {            
        printf("\rKIND_OF_POWER_SUPLY:");
        DS18B20_WRITE_BYTE(DS18B20_ROM_command_SKIP_ROM);       
        DS18B20_WRITE_BYTE(DS18B20_SCRATCHPAD_command_READ_POWER_SUPPLY);
        data=DS18B20_READ_BIT();
        if(data==1)
        {
            printf("\rNORMAL POWER MODE (CORRECT)");   
        }
        else
        {
            printf("\rPARASITE POWER MODE (INCORRECT)");   
        }
                
        DS18B20_START_and_RESPONSE();
    }    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void DS18B20_SET_HIGH_LIMIT_and_LOW_LIMIT_ALARMS(void)
{
    unsigned char flag,data,temprature_TH,temprature_TL;    
            
    printf("\rSET_HIGH_LIMIT_and_LOW_LIMIT_ALARMS:");           
    printf("\rSET_HIGH_LIMIT_ALARM:");         
    temprature_TH=DS18B20_SET_ALARM();printf("\rtemprature_TH=%d",temprature_TH);
    printf("\rSET_LOW_LIMIT_ALARM:"); 
    temprature_TL=DS18B20_SET_ALARM();printf("\rtemprature_TL=%d",temprature_TL);
          
    flag=DS18B20_START_and_RESPONSE();
    if(flag==1)
    {
        DS18B20_WRITE_BYTE(DS18B20_ROM_command_SKIP_ROM);
        DS18B20_WRITE_BYTE(DS18B20_SCRATCHPAD_command_WRITE_SCRATCHPAD);
        DS18B20_WRITE_BYTE(temprature_TH);   
        DS18B20_WRITE_BYTE(temprature_TL);    
        DS18B20_WRITE_BYTE(0x7f);    //CONFIG (12 bits resolution)    
                
        flag=DS18B20_START_and_RESPONSE();
        if(flag==1)
        {
            /*
             * VERY IMPORTANT!!!
             * On power-up, the DS18B20 copies the data from EEPROM to the scratchpad automatically!
             * Mean, when you set TH + TL and save into EEPROM, ths DS18B20 will trigger by them always, untill you change them!
             * When not saving into EEPROM, on the next power-up the DS18B20 looses the data. 
             */
            printf("\rDo you want to save data into DS18B20's EEPROM? (Y/N)");
            do
            {
                data=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
            }
            while(data=='\0');
            if(data=='Y')
            {
                printf("\rSaving to EEPROM: now writing...");
                DS18B20_WRITE_BYTE(DS18B20_ROM_command_SKIP_ROM);
                DS18B20_WRITE_BYTE(DS18B20_SCRATCHPAD_command_COPY_SCRATCHPAD);
                        
                data=0; //Reset
                do
                {
                    data=DS18B20_READ_BIT();    
                }
                while(data==0);
                printf("done");
            }
            else
            {
                printf("\rData unsaved into EEPROM");                      
            }
        }
        
        DS18B20_START_and_RESPONSE();
    }    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void DS18B20_READ_DATA_IN_EEPROM_and_SCRATCHPAD(void)
{
    unsigned char flag,data,buffer[11]="0";
    
    /*Using this option will change the scratchpad (TH+TL+CONFIG from the EEPROM copies to the scratchpad)*/
            
    flag=DS18B20_START_and_RESPONSE();
    if(flag==1)
    {            
        printf("\rREAD_DATA_IN_EEPROM_and_SCRATCHPAD:");
        DS18B20_WRITE_BYTE(DS18B20_ROM_command_SKIP_ROM);
        DS18B20_WRITE_BYTE(DS18B20_SCRATCHPAD_command_RECALL_E2);
                
        data=0; //Reset
        do
        {
            data=DS18B20_READ_BIT();    
        }
         while(data==0);
        printf("done"); 
                
        /*Read the scrathpad to show the data*/
        flag=DS18B20_START_and_RESPONSE();
        if(flag==1)
        {
            printf("\rnow reading...");
            DS18B20_WRITE_BYTE(DS18B20_ROM_command_SKIP_ROM);
            DS18B20_WRITE_BYTE(DS18B20_SCRATCHPAD_command_READ_SCRATCHPAD);
            for(data=0;data<9;data++)
            {
                buffer[data]=DS18B20_READ_BYTE();    
            }          
            ///////////////////////////////////////////////
            switch(buffer[4])
            {
                case 0x1f:  printf("\rResulotion: 9 bit");   break;
                case 0x3f:  printf("\rResulotion: 10 bit");  break;
                case 0x5f:  printf("\rResulotion: 11 bit");  break;
                case 0x7f:  printf("\rResulotion: 12 bit");  break;
                default:    printf("\rerror");               break;
            }
            ///////////////////////////////////////////////                    
            /*ALARM HIGH*/
            if(buffer[2]>125) //Negetive area
            {
                buffer[2]=(~buffer[2]) & 0x00ff;         
                ds18b20_temprature_limit_high[0]='-';
            }
            else            //Positive area
            {
                ds18b20_temprature_limit_high[0]='+';              
            }
                
            ds18b20_temprature_limit_high[1]=(buffer[2]/100) + 0x30;        //Save character: x _ _
            ds18b20_temprature_limit_high[2]=((buffer[2]%100) / 10) + 0x30; //Save character: _ x _
            ds18b20_temprature_limit_high[3]=((buffer[2]%100) % 10) + 0x30; //Save character: _ _ x
            printf("\rALARM HIGH: %s",ds18b20_temprature_limit_high);             
            ///////////////////////////////////////////////                     
            /*ALARM LOW*/
            if(buffer[3]>125) //Negetive area
            {
                buffer[3]=(~buffer[3]) & 0x00ff;         
                ds18b20_temprature_limit_low[0]='-';               
            }
            else            //Positive area
            {
                ds18b20_temprature_limit_low[0]='+';              
            }
                
            ds18b20_temprature_limit_low[1]=(buffer[3]/100) + 0x30;        //Save character: x _ _
            ds18b20_temprature_limit_low[2]=((buffer[3]%100) / 10) + 0x30; //Save character: _ x _
            ds18b20_temprature_limit_low[3]=((buffer[3]%100) % 10) + 0x30; //Save character: _ _ x
            printf("\rALARM LOW: %s",ds18b20_temprature_limit_low);                    
        }
                
        DS18B20_START_and_RESPONSE();
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void DS18B20_READ_SENSOR(void)
{    
    unsigned char flag,data,buffer[11]="0",area;
    unsigned int temprature,temp;
    float a;
    
    flag=DS18B20_START_and_RESPONSE();
    if(flag==1)
    {                
        DS18B20_WRITE_BYTE(DS18B20_ROM_command_SKIP_ROM);
        DS18B20_WRITE_BYTE(DS18B20_SCRATCHPAD_command_CONVERT_T);
        data=0; //Reset
        do
        {
            data=DS18B20_READ_BIT();    
        }
        while(data==0);
        PIC32MZ2048EFM100_delay_mSECONDS(750);  //This is the time that takes to DS18B20 with 12 bits resolution to measure temprature
        
        flag=DS18B20_START_and_RESPONSE();
        if(flag==1)
        {
            DS18B20_WRITE_BYTE(DS18B20_ROM_command_SKIP_ROM);
            DS18B20_WRITE_BYTE(DS18B20_SCRATCHPAD_command_READ_SCRATCHPAD);
            for(data=0;data<9;data++)
            {
                buffer[data]=DS18B20_READ_BYTE();   
            }
                        
            flag=DS18B20_START_and_RESPONSE();
            if(flag==1)
            {
                temprature=(buffer[1]<<8) + buffer[0];
                area=(temprature>>11) * 0x0001;  //Delete all bits except the 'sign' bit
                if(area==0) //Positive
                {
                    ds18b20_temprature[0]='+';
                    temp=(temprature & 0x07f0) / 16;                //Take: x x x ._ _                 
                    ds18b20_temprature[1]=(temp/100) + 0x30;        //Save character: x _ _._ _
                    ds18b20_temprature[2]=((temp%100) / 10) + 0x30; //Save character: _ x _._ _
                    ds18b20_temprature[3]=((temp%100) % 10) + 0x30; //Save character: _ _ x._ _
                    ds18b20_temprature[4]='.';
                
                    a=temprature & 0x000f;                          //Take: _ _ _.x x
                    data=(a/16) * 100;        
                    ds18b20_temprature[5]=(data/10) + 0x30;         //Save character: _ _ _.x _
                    ds18b20_temprature[6]=(data%10) + 0x30;         //Save character: _ _ _._ x
                    
                    printf("\rds18b20_temprature= %s",ds18b20_temprature);                    
                }
                else        //Negetive
                {
                    ds18b20_temprature[0]='-';
                    temp=(((~temprature) & 0x0000ffff)  & 0x07f0) / 16;  //Convert '0' to '1, '1' to '0' (make 'NOT'), take: x x x ._ _
                    ds18b20_temprature[1]=(temp/10) + 0x30;         //Save character: x _._ _
                    ds18b20_temprature[2]=(temp%10) + 0x30;         //Save character: _ x._ 
                    ds18b20_temprature[3]='.';
                
                    a=((temprature & 0x000f) + 1) / 16;             //Take: _ _ _.x x
                    a=a * 100;
                    data=a;                    
                    ds18b20_temprature[4]=(data/10) + 0x30;         //Save character: _ _.x _
                    ds18b20_temprature[5]=(data%10) + 0x30;         //Save character: _ _.x _                    
                    ds18b20_temprature[6]='\0';

                    printf("\rds18b20_temprature= %s",ds18b20_temprature);                 
                }
            }
            else
            {
                printf("\rDS18B20 READ TEMPRATURE - ERROR");        
            }             
        }
        else
        {
            printf("\rDS18B20 CONVERT TEMPRATURE - ERROR");        
        }        
    } 
    else
    {
        printf("\rDS18B20 START+RESPONSE - ERROR");        
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char DS18B20_CHECK_IF_ALARM_ACTIVATED(void)
{
    /*An alarm condition is defined as a temperature higher than TH or lower than TL*/
    
    unsigned char flag=0,data,buffer1[5]="0",buffer2[5]="0",ans=0;
    signed char compare=0;
    
    printf("\rALARM HIGH: %s",ds18b20_temprature_limit_high);        
    printf("\rALARM LOW: %s",ds18b20_temprature_limit_low);  
    
    flag=DS18B20_START_and_RESPONSE();
    if(flag==1)
    {                
        DS18B20_WRITE_BYTE(DS18B20_ROM_command_ALARM_SEARCH);
        data=DS18B20_READ_BYTE();   //'fe'-alarm, 'ff'-no alarm  
        if(data==0xfe)
        {
            printf("\rALARM:");              
            
            /*We make a 'SEARCH ROM algorithem'*/
            DS18B20_READ_BIT();
            DS18B20_READ_BIT();
            DS18B20_WRITE_BIT(1);   //The first byte must be 28h(=00101000), so we send '1' logy as incorrect ROM CODE

            flag=DS18B20_START_and_RESPONSE();
            if(flag==1)
            {
                /*Now check what cause the alarm*/
                buffer1[1]=ds18b20_temprature[1];buffer1[2]=ds18b20_temprature[2];buffer1[3]=ds18b20_temprature[3];
                if(ds18b20_temprature[0]=='-')
                {
                    buffer1[0]=0x30;        //As '-'
                    if(ds18b20_temprature_limit_high[0]=='-')
                    {
                        buffer2[0]=0x30;        //As '-'
                    }
                    else
                    {
                        buffer2[0]=0x31;        //As '+'
                    }                
                    buffer2[1]=ds18b20_temprature_limit_high[1];buffer2[2]=ds18b20_temprature_limit_high[2];buffer2[3]=ds18b20_temprature_limit_high[3];                
                
                    compare=strcmp(buffer1,buffer2);   //Compare the temprature with high limit
                    if(compare==0 || compare<0)  //If the temprature is equal or higher that the high limit
                    {
                        printf("higher than the HIGH LIMIT");
                        ans=2; //Sign the temprature is higher that the high limit
                    }
                    else    //The temprature is lower than the high limit, so check with low limit
                    {
                        if(ds18b20_temprature_limit_low[0]=='-')
                        {
                            buffer2[0]=0x30;        //As '-'
                        }
                        else
                        {
                            buffer2[0]=0x31;        //As '+'
                        }                
                        buffer2[1]=ds18b20_temprature_limit_low[1];buffer2[2]=ds18b20_temprature_limit_low[2];buffer2[3]=ds18b20_temprature_limit_low[3];
                
                        compare=strcmp(buffer1,buffer2);   //Compare the temprature with low limit
                        if(compare==0 || compare>0)  //If the temprature is equal or lower that the low limit
                        {
                            printf("lower than the LOW LIMIT");
                            ans=1; //Sign the temprature is lower that the low limit
                        }
                    }                    
                }
                /////////////////////////////////////////////////
                else
                {
                    buffer1[0]=0x31;        //As '+'
                    if(ds18b20_temprature_limit_high[0]=='-')
                    {
                        buffer2[0]=0x30;        //As '-'
                    }
                    else
                    {
                        buffer2[0]=0x31;        //As '+'
                    }                
                    buffer2[1]=ds18b20_temprature_limit_high[1];buffer2[2]=ds18b20_temprature_limit_high[2];buffer2[3]=ds18b20_temprature_limit_high[3];                
                
                    compare=strcmp(buffer1,buffer2);   //Compare the temprature with high limit
                    if(compare==0 || compare>0)  //If the temprature is equal or higher that the high limit
                    {
                        printf("higher than the HIGH LIMIT");
                        ans=2; //Sign the temprature is higher that the high limit
                    }
                    else    //The temprature is lower than the high limit, so check with low limit
                    {
                        if(ds18b20_temprature_limit_low[0]=='-')
                        {
                            buffer2[0]=0x30;        //As '-'
                        }
                        else
                        {
                            buffer2[0]=0x31;        //As '+'
                        }                
                        buffer2[1]=ds18b20_temprature_limit_low[1];buffer2[2]=ds18b20_temprature_limit_low[2];buffer2[3]=ds18b20_temprature_limit_low[3];
                
                        compare=strcmp(buffer1,buffer2);   //Compare the temprature with low limit
                        if(compare==0 || compare<0)  //If the temprature is equal or lower that the low limit
                        {
                            printf("lower than the LOW LIMIT");
                            ans=1; //Sign the temprature is lower that the low limit
                        }
                    }                    
                }
            }
            else
            {
                printf("\rDS18B20 START+RESPONSE - ERROR");    
            }
        }
        else
        {
            printf("\rNO ALARM");
            ans=0; //Sign as no alarm
        }
    }
    else
    {
        printf("\rDS18B20 START+RESPONSE - ERROR");    
    }    
    
    return ans;    //'0'-no alarm, '1'-alarm low, '2'-alarm high
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char DS18B20_START_and_RESPONSE(void)
{
    unsigned char flag=0,time;

    /*PIC controlls the data line*/
    TEMPRATURE_SENSOR_direction_output_PIN;
    
    /*PIC sends a START request*/
    TEMPRATURE_SENSOR_read_PIN=0;
    PIC32MZ2048EFM100_delay_uSECONDS(480);   //'0'    
    
    /*PIC releases the data line - DS18B20 controlls the data line*/    
    TEMPRATURE_SENSOR_direction_input_PIN;
    PIC32MZ2048EFM100_delay_uSECONDS(60);   //'1', 15-60usec
    
    /*DS18B20 sends response*/
    if(TEMPRATURE_SENSOR_read_PIN==0)
    {
        time=AM2302_TIME_OF_PULSE(0,240);    //The time of response of DS18B20
        if(time<240)
        {
            flag=1;
        }
    }
    
    PIC32MZ2048EFM100_delay_uSECONDS(480);  //Delay for initializtion procedure complete
    
    return flag;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void DS18B20_WRITE_BIT(unsigned char data)
{    
    /*PIC controlls the data line*/
    TEMPRATURE_SENSOR_direction_output_PIN;
        
    TEMPRATURE_SENSOR_read_PIN=0;   //'0'        
        
    if(data==0)    //WRITE '0'
    {
        PIC32MZ2048EFM100_delay_uSECONDS(60);   //Time that '0'
        
        /*PIC releases the data line - DS18B20 controlls the data line*/    
        TEMPRATURE_SENSOR_direction_input_PIN; 
            
        PIC32MZ2048EFM100_delay_uSECONDS(1);   //Delay between bits            
    }
    else            //WRITE '1'
    {
        PIC32MZ2048EFM100_delay_uSECONDS(1);   //Time that '0'

        /*PIC releases the data line - DS18B20 controlls the data line*/    
        TEMPRATURE_SENSOR_direction_input_PIN; 
            
        PIC32MZ2048EFM100_delay_uSECONDS(60);   //Delay between bits          
    }        
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void DS18B20_WRITE_BYTE(unsigned char data)
{
    unsigned char place,check;
    
    for(place=0;place<8;place++)
    {
        check=data & 0x01;
        data=data>>1;
            
        /*PIC controlls the data line*/
        TEMPRATURE_SENSOR_direction_output_PIN;
        
        TEMPRATURE_SENSOR_read_PIN=0;   //'0'        
        
        if(check==0)    //WRITE '0'
        {
            PIC32MZ2048EFM100_delay_uSECONDS(60);   //Time that '0'
        
            /*PIC releases the data line - DS18B20 controlls the data line*/    
            TEMPRATURE_SENSOR_direction_input_PIN; 
            
            PIC32MZ2048EFM100_delay_uSECONDS(1);   //Delay between bits            
        }
        else            //WRITE '1'
        {
            PIC32MZ2048EFM100_delay_uSECONDS(1);   //Time that '0'

            /*PIC releases the data line - DS18B20 controlls the data line*/    
            TEMPRATURE_SENSOR_direction_input_PIN; 
            
            PIC32MZ2048EFM100_delay_uSECONDS(60);   //Delay between bits          
        }      
    }   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char DS18B20_READ_BIT(void)
{
    unsigned char data;
    
    /*PIC controlls the data line*/
    TEMPRATURE_SENSOR_direction_output_PIN;
    
    TEMPRATURE_SENSOR_read_PIN=0;   //'0'            
    PIC32MZ2048EFM100_delay_uSECONDS(2);   //Time that '0' 
    
    /*PIC releases the data line - DS18B20 controlls the data line*/    
    TEMPRATURE_SENSOR_direction_input_PIN;
    PIC32MZ2048EFM100_delay_uSECONDS(10);//
    if(TEMPRATURE_SENSOR_read_PIN==0)   //READ '0' 
    {
        data=0;    
    }
    else                                //READ '1'
    {
        data=1;
    }
            
    PIC32MZ2048EFM100_delay_uSECONDS(60);   //Delay between bits 
    
    return data;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char DS18B20_READ_BYTE(void)
{
    unsigned char place,data=0;
    
    for(place=0;place<8;place++)
    {
        /*PIC controlls the data line*/
        TEMPRATURE_SENSOR_direction_output_PIN;
        
        TEMPRATURE_SENSOR_read_PIN=0;   //'0'            
        PIC32MZ2048EFM100_delay_uSECONDS(2);   //Time that '0'
    
        /*PIC releases the data line - DS18B20 controlls the data line*/    
        TEMPRATURE_SENSOR_direction_input_PIN;
        PIC32MZ2048EFM100_delay_uSECONDS(10);
        
        if(TEMPRATURE_SENSOR_read_PIN==0)   //READ '0' 
        {
            data=data+ (0<<place);    
        }
        else                                //READ '1'
        {
            data=data+ (1<<place);
        }
            
        PIC32MZ2048EFM100_delay_uSECONDS(60);   //Delay between bits 
    }
    
    return data;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char DS18B20_SET_ALARM(void)
{
    signed char temprature_limit=0;  
    unsigned char real,keep,buffer[5]="0";
    
    do
    {
        if(DS18B20_UP==1)
        {
            if(temprature_limit==125)
            {
                temprature_limit=201;
            }
            else
            {
                temprature_limit++; 
            }
        }

        if(DS18B20_DOWN==1)
        {
            real=temprature_limit;
            if(real==201)
            {
                temprature_limit=125;
            }
            else
            {
                temprature_limit--; 
            }            
        }

        printf("\rtemprature_limit= %d",temprature_limit);
        PIC32MZ2048EFM100_delay_mSECONDS(100);        
  
        real=temprature_limit;
        if(real>125)
        {
            real--;
            keep=(~real) & 0x00ff; 
            buffer[0]='-';
        }
        else
        {
            keep=real;
            buffer[0]='+';           
        }
        
        printf("\rreal= %x",real);
        buffer[1]=(keep/100) + 0x30;        //Save character: x _ _
        buffer[2]=((keep%100) / 10) + 0x30; //Save character: _ x _
        buffer[3]=((keep%100) % 10) + 0x30; //Save character: _ _ x 
        printf("\rbuffer= %s",buffer);        
    }
    while(DS18B20_SET==0);  
    
    return real;    
}