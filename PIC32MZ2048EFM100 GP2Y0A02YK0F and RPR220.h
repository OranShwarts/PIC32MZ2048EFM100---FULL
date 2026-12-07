//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                     PIC32MZ2048EFM100   -   GP2Y0A02YK0F and RPR220                                      //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * GP2Y0A02YK0F and RPR220 are DETECTION sensors.
 * GP2Y0A02YK0F: VCC=5v     Vout=0.5 to 2.75v   Output kind=analog  detect area=15 to 150 cm / 0.3937 to 59 inch                    delay between reads=50msec
 * RPR220:       VCC=3.3v   Vout=0 to 3.3v      Output kind=analog  detect area=0 to 5 cm [can detect BLACK ('0') or WHITE ('1')]   delay between reads=none
*/

#include "math.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define GP2Y0A02YK0F_SENSOR             PIC_ADC_CHOOSE_input_1;
#define RPR220_SENSOR                   PIC_ADC_CHOOSE_input_2;
/*We use to read the sensors the ADC pin AN5 (RB10) with CD4051B*/
//**************************************************************
/*
 * GP2Y0A02YK0F:
 * Highest voltage on ADC is 3.3v.
 * Resolution of the ADC is 12 bits (2^12=4096).
 * Every change on the ADC data is 1 from 4096, so: 3.3v/4096=0.000805v
 * Now if we read the ADC and get some data like 2500 (from 4096): 2500*0.000805v=2.0125v
 * 
 * Voltage	Centimeters
 * 2.75     15
 * 2.55     20
 * 2        30
 * 1.55     40
 * 1.25     50
 * 1.15     60
 * 0.9      70
 * 0.8      80
 * 0.75     90
 * 0.65     100
 * 0.6      110
 * 0.55     120
 * 0.5      130
 * 0.455	140
 * 0.45     150
 * 
 * VERY IMPORTANT: place the sensor 15cm behind the front of the end of case' so the sensor will detect correctlly every object!
 */
#define GP2Y0A02YK0F_SET                RTCC_SW_ALARM_SET   
#define GP2Y0A02YK0F_UP                 RTCC_SW_UP          
#define GP2Y0A02YK0F_DOWN               RTCC_SW_DOWN
////////////////////////////////
#define GP2Y0A02YK0F_read_in_cm          1
#define GP2Y0A02YK0F_read_in_mm          2
#define GP2Y0A02YK0F_read_in_inch        3
////////////////////////////////
float gp2y0a02yk0f_adjustment=-0.7; //It's the best value
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GP2Y0A02YK0F_READ_SENSOR(unsigned char mode);
void GP2Y0A02YK0F_CONFIGURATION(unsigned char mode);
//////////////
unsigned char RPR220_READ_SENSOR(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GP2Y0A02YK0F_READ_SENSOR(unsigned char mode)
{ 
    unsigned int data;
    float volts,distance;
    
    /*Read the ADC pin*/
    data=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN5,adc_dont_check,adc_dont_check); //Read RB10 pin
    
    volts=data*0.000805;  //Calculate the true voltage 
    distance=65*pow(volts,gp2y0a02yk0f_adjustment)-10;    //'pow' is a c function, '65' is 65cm at 1v (from the graph from the datasheet), '-10' is consts

    switch(mode)
    {
        case GP2Y0A02YK0F_read_in_cm:    
            if(distance>=15 && distance<=150)
            {
                LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("  RANGE IN cm:  ");
                LCD1602_SET_CURSOR(2,0);LCD1602_WRITE_16_BIT_NUMBER(distance);  //Print the data
            }
            else
            {
                LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("  OUT OF RANGE  "); 
                LCD1602_SET_CURSOR(2,0);LCD1602_WRITE_STRING("                ");                 
            }
            break;
        case GP2Y0A02YK0F_read_in_mm:    
            distance=distance*10;   //Convert cm to mm 
            if(distance>=150 && distance<=1500)
            {
                LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("  RANGE IN mm:  ");
                LCD1602_SET_CURSOR(2,0);LCD1602_WRITE_16_BIT_NUMBER(distance);  //Print the data
            }
            else
            {
                LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("  OUT OF RANGE  "); 
                LCD1602_SET_CURSOR(2,0);LCD1602_WRITE_STRING("                ");                 
            }                        
            break;                        
        case GP2Y0A02YK0F_read_in_inch:  
            distance=distance*0.3937;   //Conver cm to inch 
            if(distance>=0.3937 && distance<=59)
            {
                LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING(" RANGE IN inch: ");
                LCD1602_SET_CURSOR(2,0);LCD1602_WRITE_16_BIT_NUMBER(distance);  //Print the data
            }
            else
            {
                LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("  OUT OF RANGE  "); 
                LCD1602_SET_CURSOR(2,0);LCD1602_WRITE_STRING("                ");                 
            }                        
            break;                        
    }             
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GP2Y0A02YK0F_CONFIGURATION(unsigned char mode)
{
    unsigned int data;
    float volts,distance;    
    
    switch(mode)
    {
        case GP2Y0A02YK0F_read_in_cm:    printf("\rConfigure the  GP2Y0A02YK0F sensor for 100cm");   break;
        case GP2Y0A02YK0F_read_in_mm:    printf("\rConfigure the  GP2Y0A02YK0F sensor for 1000mm");  break;
        case GP2Y0A02YK0F_read_in_inch:  printf("\rConfigure the  GP2Y0A02YK0F sensor for 40inch");  break;        
    }

    printf("\rUP   DOWN   SET");   
    gp2y0a02yk0f_adjustment=-0.7;
    printf("\rsensor_set= %4.2f",gp2y0a02yk0f_adjustment);
  
    while(GP2Y0A02YK0F_SET==0)
    {
        if(GP2Y0A02YK0F_UP==1)
        {
            gp2y0a02yk0f_adjustment=gp2y0a02yk0f_adjustment + 0.05;
            if(gp2y0a02yk0f_adjustment==3.05)
            {
                gp2y0a02yk0f_adjustment=-1;
            }
            printf("\rsensor_set= %4.2f",gp2y0a02yk0f_adjustment);
        }
        if(GP2Y0A02YK0F_DOWN==1)
        {
            gp2y0a02yk0f_adjustment=gp2y0a02yk0f_adjustment - 0.05;
            if(gp2y0a02yk0f_adjustment==-3.05)
            {
                gp2y0a02yk0f_adjustment=-1;
            }
            printf("\rsensor_set= %4.2f",gp2y0a02yk0f_adjustment);
        }
            
        /*Read the ADC pin*/
        data=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN5,adc_dont_check,adc_dont_check); //Read RB10 pin
    
        volts = data*0.000805; ;
        distance = 65*pow(volts,gp2y0a02yk0f_adjustment)-10;
        
        switch(mode)
        {
            case GP2Y0A02YK0F_read_in_cm:
                if(distance>=90 &&distance <=110)
                {
                    LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("  Set to 100cm   "); 
                }
                else
                {
                    LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("    NOT 100cm    ");   
                }
                
                LCD1602_SET_CURSOR(2,0);LCD1602_WRITE_16_BIT_NUMBER(distance);  //Print the data 
                break;
            case GP2Y0A02YK0F_read_in_mm:
                distance=distance*10;   //Convert cm to mm 
                if(distance>=900 &&distance <=1100)
                {
                    LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("  Set to 1000mm  "); 
                }
                else
                {
                    LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("    NOT 1000mm   ");   
                }
                
                LCD1602_SET_CURSOR(2,0);LCD1602_WRITE_16_BIT_NUMBER(distance);  //Print the data 
                break;
             case GP2Y0A02YK0F_read_in_inch:
                distance=distance*0.3937;   //Conver cm to inch
                if(distance>=35 &&distance <=43)
                {
                    LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("  Set to 40inch  "); 
                }
                else
                {
                    LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("    NOT 40inch   ");   
                }
                
                LCD1602_SET_CURSOR(2,0);LCD1602_WRITE_16_BIT_NUMBER(distance);  //Print the data 
                break;               
        }

        PIC32MZ2048EFM100_delay_mSECONDS(50);
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char RPR220_READ_SENSOR(void)
{
    unsigned int data;
    
    /*Read the ADC pin*/
    data=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN5,adc_dont_check,adc_dont_check); //Read RB10 pin 

    if(data>3000)   //As '1'
    {
        //CPU_BUZZER(BUZZER_VOLUME_60);
        data=1;
    }
    else
    {
        data=0;
    }
    
    return data;
}

