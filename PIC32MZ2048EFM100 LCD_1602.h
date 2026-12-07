//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                           PIC32MZ2048EFM100   -   LCD 1602                                               //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-------------------------------------------------------------------------------------------------------------***EXAMPLE***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
LCD1602_CLEAR();
LCD1602_SET_CURSOR(1,0);
LCD1602_WRITE_STRING(" LCD 1602 TEST  ");
LCD1602_SET_CURSOR(2,0);
LCD1602_WRITE_STRING("abcdefghijklmnop");
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*Because the speed of PIC32MZ2048EFM144 is vary fast (200MHz), we need this delay (LCD1602 react is slower)*/
#define LCD1602_write_delay PIC32MZ2048EFM100_delay_uSECONDS(1);
//Define the pins for LCD_1602:
#define LCD1602_RS  P_RA5
#define LCD1602_EN  P_RE5
#define LCD1602_D4  P_RE6
#define LCD1602_D5  P_RE7
#define LCD1602_D6  P_RC1
#define LCD1602_D7  P_RC2
/////////////////////////
//Set the names for 8 CUSTOM CHARACTERS:
//(The names can be change)
#define BATTERY_0X      1
#define BATTERY_0       2
#define BATTERY_25      3
#define BATTERY_50      4
#define BATTERY_75      5
#define BATTERY_100     6
#define POWER_SOURCE    7
#define COUNTER_BUZZER  8
/////////////////////////
static const unsigned char lcd1602_custom_character[]={
//Character 1 - BATTERY 0% + X
14	,
31	,
17	,
27	,
21	,
27	,
17	,
31	,

//Character 2 - BATTERY 0%
14	,
31	,
17	,
17	,
17	,
17	,
17	,
31	,

//Character 3 - BATTERY 25%
14	,
31	,
17	,
17	,
17	,
17	,
31	,
31	,

//Character 4 - BATTERY 50%
14	,
31	,
17	,
17	,
31	,
31	,
31	,
31	,

//Character 5 - BATTERY 75%
14	,
31	,
17	,
31	,
31	,
31	,
31	,
31	,

//Character 6 - BATTERY 100%
14	,
31	,
31	,
31	,
31	,
31	,
31	,
31	,

//Character 7 - POWER SOURCE
7	,
3	,
5	,
8	,
31	,
2	,
4	,
8	,

//Character 8 - COUNTER BUZZER
20	,
14	,
7	,
31	,
7	,
14	,
20	,
0			
        
};
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_INITIAL(void);
void LCD1602_PORT(unsigned char data);
void LCD1602_WRITE_COMMAND(unsigned char data);
void LCD1602_SAVE_CUSTOM_CHARACTER(void);
void LCD1602_CLEAR(void);
void LCD1602_SET_CURSOR(unsigned char line,unsigned char place);
void LCD1602_WRITE_CHAR(unsigned char data);
void LCD1602_WRITE_STRING(unsigned char *data);
void LCD1602_SHIFT_RIGHT(void);
void LCD1602_SHIFT_LEFT(void);
void LCD1602_WRITE_CUSTOM_CHARACTER(unsigned char custom);
void LCD1602_WRITE_16_BIT_NUMBER(unsigned int number);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***INITIAL LCD 1602 FOR 4 BITS***  ///////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_INITIAL(void)
{
    LCD1602_PORT(0x00);				//0x00 data
    LCD1602_RS=0;					//choose IR register (command)
    PIC32MZ2048EFM100_delay_mSECONDS(20);   //wait to voltage on lcd 1602 be 4.5v

    LCD1602_WRITE_COMMAND(0x03);	//initial command
    PIC32MZ2048EFM100_delay_mSECONDS(5);
    LCD1602_WRITE_COMMAND(0x03);	//initial command
    PIC32MZ2048EFM100_delay_mSECONDS(11);
    LCD1602_WRITE_COMMAND(0x03);	//initial command

    LCD1602_WRITE_COMMAND(0x02);    //function set
    LCD1602_WRITE_COMMAND(0x02);
    LCD1602_WRITE_COMMAND(0x08);
    LCD1602_WRITE_COMMAND(0x00);
    LCD1602_WRITE_COMMAND(0x0C);    //display on,cursor off,blink off
    LCD1602_WRITE_COMMAND(0x00);
    LCD1602_WRITE_COMMAND(0x06);    //entry mode, set increment

    LCD1602_SAVE_CUSTOM_CHARACTER();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***THE PORT FROM PIC TO LCD 1602***  /////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_PORT(unsigned char data)
{
    if(data&1)
    {
        LCD1602_D4=1;LCD1602_write_delay;
    }
    else
    {
        LCD1602_D4=0;LCD1602_write_delay;
    }
    if(data&2)
    {
        LCD1602_D5=1;LCD1602_write_delay;
    }
    else
    {
        LCD1602_D5=0;LCD1602_write_delay;
    }
    if(data&4)
    {
        LCD1602_D6=1;LCD1602_write_delay;
    }
    else
    {
        LCD1602_D6=0;LCD1602_write_delay;
    }
    if(data&8)
    {
        LCD1602_D7=1;LCD1602_write_delay;
    }
    else
    {
        LCD1602_D7=0;LCD1602_write_delay;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***COMMAND TO LCD 1602 - WRITE COMMAND***  ///////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_WRITE_COMMAND(unsigned char data)
{
    LCD1602_RS=0;             //choose IR register (command)
    LCD1602_PORT(data);       //data transfer
    LCD1602_EN=1;             //E = '1' (E must change from '1' to '0' to enable the lcd 1602)
    PIC32MZ2048EFM100_delay_mSECONDS(4);
    LCD1602_EN=0;             //E = '0'
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***SAVE CUSTOM CHARACTER TO INTERNAL MEMORY (CGRAM) IN LCD 1602***  //////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_SAVE_CUSTOM_CHARACTER(void)
{
    unsigned char place;

    LCD1602_WRITE_COMMAND(0x04);    //Set CGRAM Address
    LCD1602_WRITE_COMMAND(0x00);

    for(place=0;place<63;place++)
    {
        LCD1602_WRITE_CHAR(lcd1602_custom_character[place]);    //Save the 8 characters in CGRAM
    }   
       
    LCD1602_WRITE_COMMAND(0x00);    //Return to Home
    LCD1602_WRITE_COMMAND(0x02);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***COMMAND TO LCD 1602 - CLEAR DISPLAY***  ///////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_CLEAR(void)
{
    LCD1602_WRITE_COMMAND(0);
    LCD1602_WRITE_COMMAND(1);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***PLACE CURSOR IN LCD 1602***  //////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_SET_CURSOR(unsigned char line,unsigned char place)
{
    unsigned char a,b,c;

    if(line==1)
    {
        a=0x80+place;
        b=a>>4;								//shift the data to D4-D7
        c=(0x80+place)&0x0F;
        LCD1602_WRITE_COMMAND(b);
        LCD1602_WRITE_COMMAND(c);
    }
    else if(line==2)
    {
        a=0xC0+place;
        b=a>>4;							//shift the data to D4-D7
        c=(0xC0+place)&0x0F;
        LCD1602_WRITE_COMMAND(b);
        LCD1602_WRITE_COMMAND(c);
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***SEND CHAR DATA TO LCD 1602***  ////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_WRITE_CHAR(unsigned char data)
{
    unsigned char up_bits,lo_bits;
	
    up_bits=data&0x0F;
    lo_bits=data&0xF0;

    LCD1602_RS=1;             //choose DR register (data)
    LCD1602_PORT(lo_bits>>4); //data transfer (shift the data to D4-D7)
    LCD1602_EN=1;             //E = '1' (E must change from '1' to '0' to enable the lcd 1602)
    PIC32MZ2048EFM100_delay_mSECONDS(5);
    LCD1602_EN=0;             //E = '0'
    LCD1602_PORT(up_bits);    //data transfer
    LCD1602_EN=1;             //E = '1' (E must change from '1' to '0' to enable the lcd 1602)
    PIC32MZ2048EFM100_delay_mSECONDS(5);
    LCD1602_EN=0;             //E = '0'
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***SEND STRING DATA TO LCD 1602***  //////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_WRITE_STRING(unsigned char *data)
{
    int i;
	
    for(i=0;data[i]!='\0';i++)
    {
        LCD1602_WRITE_CHAR(data[i]);
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***SHIFT RIGHT - LCD 1602***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_SHIFT_RIGHT(void)
{
    LCD1602_WRITE_COMMAND(0x01);
    LCD1602_WRITE_COMMAND(0x0C);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***SHIFT LEFT - LCD 1602***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_SHIFT_LEFT(void)
{
    LCD1602_WRITE_COMMAND(0x01);
    LCD1602_WRITE_COMMAND(0x08);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***WRITE CUSTOM CHARACTER***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_WRITE_CUSTOM_CHARACTER(unsigned char custom)
{
    switch(custom)
    {
        case 1: LCD1602_WRITE_CHAR(0);  break;  //Print on LCD 1602 character 1
        case 2: LCD1602_WRITE_CHAR(1);  break;  //Print on LCD 1602 character 2
        case 3: LCD1602_WRITE_CHAR(2);  break;  //Print on LCD 1602 character 3
        case 4: LCD1602_WRITE_CHAR(3);  break;  //Print on LCD 1602 character 4
        case 5: LCD1602_WRITE_CHAR(4);  break;  //Print on LCD 1602 character 5
        case 6: LCD1602_WRITE_CHAR(5);  break;  //Print on LCD 1602 character 6
        case 7: LCD1602_WRITE_CHAR(6);  break;  //Print on LCD 1602 character 7
        case 8: LCD1602_WRITE_CHAR(7);  break;  //Print on LCD 1602 character 8
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***WRITE CUSTOM CHARACTER***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_WRITE_16_BIT_NUMBER(unsigned int number)
{
    /*The number is 0 between 65,536*/
    LCD1602_WRITE_CHAR((number/10000)+0x30);    //Higher character
    number=number % 10000;
    LCD1602_WRITE_CHAR((number/1000)+0x30);
    number=number % 1000;
    LCD1602_WRITE_CHAR((number/100)+0x30);
    number=number % 100; 
    LCD1602_WRITE_CHAR((number/10)+0x30); 
    number=number % 10;
    LCD1602_WRITE_CHAR(number+0x30);            //Smallest character   
}