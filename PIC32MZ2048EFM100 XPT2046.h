//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         PIC32MZ2048EFM100 - XPT2046 DRIVER                                               //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/spi/plib_spi.h"

#include <math.h> 
#include <stdlib.h>
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * XPT2046 is a TFT touch controller.
 * 
 * SPI speed: 2MHz max (DCLK HIGH=200nsec, DCLK LOW=200nsec) period=400nsec.
 * 
 * XPT2046 has 2 modes of resolution: 8 and 12 bits.
 * Befor changing to another mode, the user MUST calibrate the XPT2046 with the function 'XPT2046_DISPLAY_TOUCH_CALIBRATION()'!
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*******************************************************************************************************/
#define XPT2046_use_SPI_module        SPI_ID_5            //Change the SPI used with this device
#define XPT2046_chip_SELECT           P_RA0=0;            //Change the CS of SPI used with this device
#define XPT2046_chip_deSELECT         P_RA0=1;            //Change the CS of SPI used with this device
/*******************************************************************************************************/
//Modes of XPT2046:
#define XPT2046_mode_8BITS           1
#define XPT2046_mode_12BITS          2

//Calibration:
float xpt2046_x_bias=0.0;               //Use to convert XPT2046 data to pixels
float xpt2046_y_bias=0.0;               //Use to convert XPT2046 data to pixels
unsigned int xpt2046_x_decrease_bias=0; //Use to calculate the real value for each pixel (decrease)
unsigned int xpt2046_y_decrease_bias=0; //Use to calculate the real value for each pixel (decrease)

//Keep the current XPT2046 data:
unsigned int xpt2046_x_data;            //The data read from XPT2046
unsigned int xpt2046_y_data;            //The data read from XPT2046

//Touch flag:
unsigned char xpt2046_touch_flag=0;     //Sign if a touch define area, '0'-untouch, '1'-touch
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-------------------------------------------------------------------------------------------------***LIST OF DEFINE AREA***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//(like pushbottons):
#define XPT2046_AREA_whole_tft              XPT2046_DEFINE_TOUCH_AREA_8bits(0,0,240,320);
#define XPT2046_AREA_sw_1                   XPT2046_DEFINE_TOUCH_AREA_8bits(10,10,30,60);
#define XPT2046_AREA_sw_2                   XPT2046_DEFINE_TOUCH_AREA_8bits(100,10,30,60);
#define XPT2046_AREA_sw_3                   XPT2046_DEFINE_TOUCH_AREA_8bits(200,10,30,60);
/////////////
#define XPT2046_sw_big_1                    XPT2046_DEFINE_TOUCH_AREA_8bits(83,48,144,23);
#define XPT2046_sw_big_2                    XPT2046_DEFINE_TOUCH_AREA_8bits(114,48,144,23);
#define XPT2046_sw_big_3                    XPT2046_DEFINE_TOUCH_AREA_8bits(146,48,144,23);
#define XPT2046_sw_big_4                    XPT2046_DEFINE_TOUCH_AREA_8bits(178,48,144,23);
#define XPT2046_sw_big_5                    XPT2046_DEFINE_TOUCH_AREA_8bits(210,48,144,23);
#define XPT2046_sw_lit_1                    XPT2046_DEFINE_TOUCH_AREA_8bits(257,170,34,25);
#define XPT2046_sw_lit_2                    XPT2046_DEFINE_TOUCH_AREA_8bits(257,124,34,25);
#define XPT2046_sw_lit_3                    XPT2046_DEFINE_TOUCH_AREA_8bits(257,80,34,25);
#define XPT2046_sw_lit_4                    XPT2046_DEFINE_TOUCH_AREA_8bits(257,35,34,25);
/////////////For ILI9341, SSD1963:
#define XPT2046_sw_backlight_up
#define XPT2046_sw_backlight_down
#define XPT2046_sw_contrast_up
#define XPT2046_sw_contrast_down
#define XPT2046_sw_brightness_up
#define XPT2046_sw_brightness_down
#define XPT2046_sw_saturation_up
#define XPT2046_sw_saturation_down
#define XPT2046_sw_tft_reset
/////////////
#define XPT2046_sw_exit

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Don't use this function:
void XPT2046_READ_POSITION_8bits(void);
void XPT2046_READ_POSITION_12bits(void); 
void XPT2046_CONVERT_POSITION_TO_PIXEL(void);
////////////////////////////////Use this functions:
void XPT2046_TEST_TOUCH_BEFORE_CALIBRATION(unsigned char mode); //Use this function to find x min, x max, y min and y max
void XPT2046_DISPLAY_TOUCH_CALIBRATION(unsigned char mode);
void XPT2046_READ_BIASS_FROM_EEPROM_24FC1026(void);
void XPT2046_DEFINE_TOUCH_AREA_8bits(unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height);
void XPT2046_DEFINE_TOUCH_AREA_12bits(unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void XPT2046_READ_POSITION_8bits(void)
{ 
    /*
     * In 8 bits mode the max value is '127' - actualy it's 7 bits.
     * 
     * X (from right to left):
     * Untoched value=0.
     * Y (from down to up):
     * Untoched value=127.
     * 
     * Perfomace is faster than 12 bits mode.
     * 
     * Use for small displays.
     */
    
    XPT2046_chip_SELECT;
    DELAY_1usec;
    /*X position*/
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(XPT2046_use_SPI_module,0xd8);    //Control bits
    DELAY_1usec;
    xpt2046_x_data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(XPT2046_use_SPI_module,0x00);//Read bits 7-0
    DELAY_1usec;    
    XPT2046_chip_deSELECT;  

    DELAY_1msec;    

    XPT2046_chip_SELECT;
    DELAY_1usec;    
    /*Y position*/    
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(XPT2046_use_SPI_module,0x98);    //Control bits 
    DELAY_1usec;    
    xpt2046_y_data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(XPT2046_use_SPI_module,0x00);//Read bits 7-0
    DELAY_1usec;    
    XPT2046_chip_deSELECT;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void XPT2046_READ_POSITION_12bits(void)
{
    /*
     * In 12 bits mode the max value is '4095' - 2^12=4096.
     * 
     * X (from right to left):
     * Untoched value=0.
     * Y (from down to up):
     * Untoched value=4095.
     * 
     * Perfomace is slower than 8 bits mode.
     * 
     * Use for large displays.
     */
    
    unsigned char byte;
    
    XPT2046_chip_SELECT;
    DELAY_1usec;
    /*X position*/
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(XPT2046_use_SPI_module,0xd0);    //Control bits
    DELAY_1usec;            
    xpt2046_x_data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(XPT2046_use_SPI_module,0x00);//Read bits 11-5
    xpt2046_x_data=xpt2046_x_data<<8;   //Move the high bits
    byte=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(XPT2046_use_SPI_module,0x00);//Read bits 4-0
    xpt2046_x_data=xpt2046_x_data + byte;   //Add the low bits
    xpt2046_x_data=(xpt2046_x_data>>3) & 0x7fff;    //Delete all unused bits
    DELAY_1usec;    
    XPT2046_chip_deSELECT; 
    
    DELAY_1msec;  
    
    XPT2046_chip_SELECT;
    DELAY_1usec;     
    /*Y position*/    
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(XPT2046_use_SPI_module,0x90);    //Control bits 
    DELAY_1usec;             
    xpt2046_y_data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(XPT2046_use_SPI_module,0x00);//Read bits 11-5
    xpt2046_y_data=xpt2046_y_data<<8;   //Move the high bits
    byte=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(XPT2046_use_SPI_module,0x00);//Read bits 4-0
    xpt2046_y_data=xpt2046_y_data + byte;   //Add the low bits
    xpt2046_y_data=(xpt2046_y_data>>3) & 0x7fff;    //Delete all unused bits
    DELAY_1usec;
    XPT2046_chip_deSELECT; 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void XPT2046_CONVERT_POSITION_TO_PIXEL(void)
{
    float calculate;
   
    calculate=(float)xpt2046_x_data / xpt2046_x_bias;
    xpt2046_x_data=(int)calculate;
    xpt2046_x_data=xpt2046_x_data - xpt2046_x_decrease_bias;

    calculate=(float)xpt2046_y_data / xpt2046_y_bias;
    xpt2046_y_data=(int)calculate;    
    xpt2046_y_data=xpt2046_y_data - xpt2046_y_decrease_bias; 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void XPT2046_TEST_TOUCH_BEFORE_CALIBRATION(unsigned char mode)
{    
    switch(mode)
    {
        case XPT2046_mode_8BITS:
            do
            {
                XPT2046_READ_POSITION_8bits();     
                printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data);
                PIC32MZ2048EFM100_delay_mSECONDS(50);
            }
            while(RTCC_SW_UP==0);
            break;  
        case XPT2046_mode_12BITS:
            do
            {
                XPT2046_READ_POSITION_12bits();     
                printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data);
                PIC32MZ2048EFM100_delay_mSECONDS(50);
            }
            while(RTCC_SW_UP==0);
            break;             
    }
    
    printf("\rTest exit");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void XPT2046_DISPLAY_TOUCH_CALIBRATION(unsigned char mode)
{
    /*
     * How to calibrate XPT2046 (touch) on TFT:
     * Befor doing the following actions, we must to test XPT2046, where is x min, x max, y min, y max (move the finger on the display and read values).
     * 1.   The data we recieved from XPT2046 is from 0 to 127 in 8 bit mode, or 0 to 4096 in 12 bit mode. To understand we use 8 bit mode.
     * 2.   The data we recieved doesn't fit to the TFT resolution (like in ILI9341 320*240), so we must to convert the data to pixels.
     * 3.   The min of x and y aren't '0', and max of x and y aren't '127', so we must to calculate the true values for x and y.
     * 4.   Sample for 50 times (as close to the true value) the 4 corners of the TFT to get x and y, and do average.
     * 5.   X scale is from right to left, y scale is from down to up.
     * 6.   For each x min, y min, x max, y max, we get 2 value, so do average.
     * 7.   Check which point is bigger and that decrase the bigger by smaller - we get the true scale.
     * 8.   To find the bias: true scale/number of pixels for x. For x: 240. 
     * 9.   To find the bias: true scale/number of pixels for y. For x: 320.
     * 10.  Now we have to find the bias to decrease from each data we read from XPT2046.
     * 11.  X min should be 0, but actualy it's something else, so we should decrease it. So for x max, y min and y max.
     * 12.  We calculate: x min value we reacieved on action 6/x bias we calculated=??? (something bigger than 0).
     * 13.  Do: 0-???= -xxx, '-xxx' is the decrease bias.
     * 14.  Do it for x max, y min and y max. 
     * 
     * NOTE: the size of the 4 calibration pictures is 40*40!
     */
    unsigned char calibration_number,counter;
    unsigned int d1,d2;
    float x_top_left=0,y_top_left=0,x_top_right=0,y_top_right=0,x_down_left=0,y_down_left=0,x_down_right=0,y_down_right=0,keep;
    
    //Print the main
    ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(9,0);                     
    PIC32MZ2048EFM100_delay_SECONDS(1);
    
    for(calibration_number=0;calibration_number<4;calibration_number++)
    {
        //Print the command
        ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(10,100,60,120,50);   
        PIC32MZ2048EFM100_delay_SECONDS(1);
        
        //Print the 'hand sign'
        switch(calibration_number)
        {
            case 0: //Top left   (0,0) 
                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(1,280,0,40,40);   //Print untouch hand 
                /*Read x & y for 50 times*/
                counter=0;  //Reset
                while(counter<50)
                {
                    switch(mode)
                    {
                        case XPT2046_mode_8BITS:
                            XPT2046_READ_POSITION_8bits();  //printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data);    
                            if(xpt2046_x_data!=0 && xpt2046_y_data!=127)    //Read the position x & y only if touch detected
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(5,280,0,40,40);   //Print touch hand 
                                x_top_left=x_top_left + (float)xpt2046_x_data;
                                y_top_left=y_top_left + (float)xpt2046_y_data;
                                counter++;
                            }
                            else
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(1,280,0,40,40);   //Print untouch hand    
                            }
                            break;
                        ////////////////////                       
                        case XPT2046_mode_12BITS:
                            XPT2046_READ_POSITION_12bits();  //printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data);    
                            if(xpt2046_x_data!=0 && xpt2046_y_data!=4095)    //Read the position x & y only if touch detected
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(5,280,0,40,40);   //Print touch hand 
                                x_top_left=x_top_left + (float)xpt2046_x_data;
                                y_top_left=y_top_left + (float)xpt2046_y_data;
                                counter++;
                            }
                            else
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(1,280,0,40,40);   //Print untouch hand    
                            }
                            break;                            
                    }
                            
                    PIC32MZ2048EFM100_delay_mSECONDS(50); 
                }
                ILI9341_SPI_DRAW_SQUARE_INTERNAL(ILI9341_BLACK,280,0,40,40);
                break;
                //////////////////////////////////////////////////////////////////////
            case 1: //Top right  (0,240)
                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(2,280,200,40,40);   //Print untouch hand 
                /*Read x & y for 50 times*/
                counter=0;  //Reset
                while(counter<50)
                {
                    switch(mode)
                    {
                        case XPT2046_mode_8BITS:                    
                            XPT2046_READ_POSITION_8bits();     //printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data); 
                            if(xpt2046_x_data!=0 && xpt2046_y_data!=127)    //Read the position x & y only if touch detected
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(6,280,200,40,40);   //Print touch hand 
                                x_top_right=x_top_right + (float)xpt2046_x_data;
                                y_top_right=y_top_right + (float)xpt2046_y_data;
                                counter++;
                            }
                            else
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(2,280,200,40,40);   //Print untouch hand    
                            }
                            break;
                        ////////////////////                       
                        case XPT2046_mode_12BITS:
                            XPT2046_READ_POSITION_12bits();  //printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data);    
                            if(xpt2046_x_data!=0 && xpt2046_y_data!=4095)    //Read the position x & y only if touch detected
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(6,280,200,40,40);   //Print touch hand 
                                x_top_right=x_top_right + (float)xpt2046_x_data;
                                y_top_right=y_top_right + (float)xpt2046_y_data;
                                counter++;
                            }
                            else
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(2,280,200,40,40);   //Print untouch hand    
                            }
                            break; 
                    }
                    
                    PIC32MZ2048EFM100_delay_mSECONDS(50);
                }
                ILI9341_SPI_DRAW_SQUARE_INTERNAL(ILI9341_BLACK,280,200,40,40);
                break;
                //////////////////////////////////////////////////////////////////////                
            case 2: //Down left  (320,0) 
                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(3,0,0,40,40);   //Print untouch hand 
                /*Read x & y for 50 times*/
                counter=0;  //Reset
                while(counter<50)
                {
                    switch(mode)
                    {
                        case XPT2046_mode_8BITS:                     
                            XPT2046_READ_POSITION_8bits();     //printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data); 
                            if(xpt2046_x_data!=0 && xpt2046_y_data!=127)    //Read the position x & y only if touch detected
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(7,0,0,40,40);   //Print touch hand 
                                x_down_left=x_down_left + (float)xpt2046_x_data;
                                y_down_left=y_down_left + (float)xpt2046_y_data;
                                counter++;
                            }
                            else
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(3,0,0,40,40);   //Print untouch hand    
                            }
                            break;
                        ////////////////////                       
                        case XPT2046_mode_12BITS:
                            XPT2046_READ_POSITION_12bits();  //printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data);    
                            if(xpt2046_x_data!=0 && xpt2046_y_data!=4095)    //Read the position x & y only if touch detected
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(7,0,0,40,40);   //Print touch hand 
                                x_down_left=x_down_left + (float)xpt2046_x_data;
                                y_down_left=y_down_left + (float)xpt2046_y_data;
                                counter++;
                            }
                            else
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(3,0,0,40,40);   //Print untouch hand    
                            }
                            break;
                    }
                    
                    PIC32MZ2048EFM100_delay_mSECONDS(50);
                }
                ILI9341_SPI_DRAW_SQUARE_INTERNAL(ILI9341_BLACK,0,0,40,40);
                break;
                //////////////////////////////////////////////////////////////////////                  
            case 3: //Down right (320,240)  
                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(4,0,200,40,40);   //Print untouch hand 
                /*Read x & y for 50 times*/
                counter=0;  //Reset
                while(counter<50)
                {
                    switch(mode)
                    {
                        case XPT2046_mode_8BITS:                     
                            XPT2046_READ_POSITION_8bits();     //printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data); 
                            if(xpt2046_x_data!=0 && xpt2046_y_data!=127)        //Read the position x & y only if touch detected
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(8,0,200,40,40);   //Print touch hand 
                                x_down_right=x_down_right + (float)xpt2046_x_data;
                                y_down_right=y_down_right + (float)xpt2046_y_data;
                                counter++;
                            }
                            else
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(4,0,200,40,40);   //Print untouch hand    
                            }
                            break;
                        ////////////////////                       
                        case XPT2046_mode_12BITS:
                            XPT2046_READ_POSITION_12bits();  //printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data);    
                            if(xpt2046_x_data!=0 && xpt2046_y_data!=4095)    //Read the position x & y only if touch detected
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(8,0,200,40,40);   //Print touch hand 
                                x_down_right=x_down_right + (float)xpt2046_x_data;
                                y_down_right=y_down_right + (float)xpt2046_y_data;
                                counter++;
                            }
                            else
                            {
                                ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(4,0,200,40,40);   //Print untouch hand    
                            }
                            break;
                    }
                    
                    PIC32MZ2048EFM100_delay_mSECONDS(50);
                }
                ILI9341_SPI_DRAW_SQUARE_INTERNAL(ILI9341_BLACK,0,200,40,40);
                break;                             
        }       

        //Print the ok
        ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(11,100,60,120,50);
        PIC32MZ2048EFM100_delay_SECONDS(3);
    }
            
    printf("\rtop left: X=%4.5f Y=%4.5f\rtop right: X=%4.5f Y=%4.5f\rdown left: X=%4.5f Y=%4.5f\rdown right: X=%4.5f Y=%4.5f",x_top_left,y_top_left,x_top_right,y_top_right,x_down_left,y_down_left,x_down_right,y_down_right);
    //Do the average: divide each value by 50:     
    x_top_left=     x_top_left      / 50.0;
    y_top_left=     y_top_left      / 50.0;
    x_top_right=    x_top_right     / 50.0;
    y_top_right=    y_top_right     / 50.0;
    x_down_left=    x_down_left     / 50.0;
    y_down_left=    y_down_left     / 50.0;
    x_down_right=   x_down_right    / 50.0;
    y_down_right=   y_down_right    / 50.0;
    printf("\rtop left: X=%4.5f Y=%4.5f\rtop right: X=%4.5f Y=%4.5f\rdown left: X=%4.5f Y=%4.5f\rdown right: X=%4.5f Y=%4.5f",x_top_left,y_top_left,x_top_right,y_top_right,x_down_left,y_down_left,x_down_right,y_down_right);
    
    /*Calculate x bias*/
    //Calculate x min average:
    x_top_right=(x_top_right + x_down_right) / 2.0; printf("\rx_top_right: %4.5f",x_top_right);
    //Calculate x max average:
    x_top_left=(x_top_left + x_down_left) / 2.0;    printf("\rx_top_left: %4.5f",x_top_left);
    //Calculate x difference from min to max (find which one is bigger, than decrease):
    if(x_top_left>=x_top_right)
    {
        keep=x_top_left - x_top_right;            
    }
    else
    {
        keep=x_top_right - x_top_left;        
    }
    printf("\rkeep: %4.5f",keep);
    //Calculate the bias for x:
    xpt2046_x_bias=keep / 240;                printf("\rxpt2046_x_bias: %4.5f",xpt2046_x_bias);
    
    /*Calculate y bias*/
    //Calculate y min average:
    y_down_left=(y_down_left + y_down_right) / 2.0; printf("\ry_down_left: %4.5f",y_down_left);
    //Calculate y max average:
    y_top_left=(y_top_left + y_top_right) / 2.0;    printf("\ry_top_left: %4.5f",y_top_left);
    //Calculate y difference from min to max (find which one is bigger, than decrease):
    if(y_top_left>=y_down_left)
    {
        keep=y_top_left - y_down_left;             
    }
    else
    {
        keep=y_down_left - y_top_left;        
    }
    printf("\rkeep: %4.5f",keep); 
    //Calculate the bias for y:
    xpt2046_y_bias=keep / 320;                printf("\rxpt2046_y_bias: %4.5f",xpt2046_y_bias); 

    /*
     * Calculate the differance - x decrease bias:
     * For x min the value should be 0, if it's another value we should decreas it! 
     * For x max the value should be 240, if it's another value we should decreas it! 
     */
    if(x_top_left>=x_top_right)
    { 
        //Min:
        x_top_right=x_top_right / xpt2046_x_bias;       printf("\rx_top_right: %4.5f",x_top_right);
        d1=0 - (int)x_top_right;   printf("\rd1: %d",d1);
        //Max:
        x_top_left=x_top_left / xpt2046_x_bias;       printf("\rx_top_left: %4.5f",x_top_left);
        d2=240 - (int)x_top_left;   printf("\rd2: %d",d2);
    }
    else
    {
        //Min:
        x_top_left=x_top_left / xpt2046_x_bias;       printf("\rx_top_left: %4.5f",x_top_left);
        d1=0 - (int)x_top_left;   printf("\rd1: %d",d1);         
        //Max:
        x_top_right=x_top_right / xpt2046_x_bias;       printf("\rx_top_right: %4.5f",x_top_right);
        d2=240 - (int)x_top_right;   printf("\rd2: %d",d2);       
    }
    d1=abs(d1);    
    d2=abs(d2);
    xpt2046_x_decrease_bias=(d1 + d2) /2;   printf("\rxpt2046_x_decrease_bias: %d",xpt2046_x_decrease_bias);

    /*
     * Calculate the differance - y decrease bias:
     * For y min the value should be 0, if it's another value we should decreas it! 
     * For y max the value should be 320, if it's another value we should decreas it! 
     */
    if(y_top_left>=y_down_left)
    { 
        //Min:
        y_down_left=y_down_left / xpt2046_y_bias;       printf("\ry_down_left: %4.5f",y_down_left);
        d1=0 - (int)y_down_left;   printf("\rd1: %d",d1);
        //Max:
        y_top_left=y_top_left / xpt2046_y_bias;       printf("\ry_top_left: %4.5f",y_top_left);
        d2=320 - (int)y_top_left;   printf("\rd2: %d",d2);
    }
    else
    {
        //Min:
        y_top_left=y_top_left / xpt2046_y_bias;       printf("\ry_top_left: %4.5f",y_top_left);
        d1=0 - (int)y_top_left;   printf("\rd1: %d",d1);         
        //Max:
        y_down_left=y_down_left / xpt2046_y_bias;       printf("\ry_down_left: %4.5f",y_down_left);
        d2=320 - (int)y_down_left;   printf("\rd2: %d",d2);       
    }
    d1=abs(d1);    
    d2=abs(d2);
    xpt2046_y_decrease_bias=(d1 + d2) /2;   printf("\rxpt2046_y_decrease_bias: %d",xpt2046_y_decrease_bias);    
    
    //////////////////////////////////////////////////////// 
    /*Save x and y bias in the EEPROM 24FC1026*/
    CONVERT_FLOAT_TO_STRING(xpt2046_x_bias,3,5);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_XPT2046_x_bias_start_address,convert_float_to_string_buffer);
    CONVERT_FLOAT_TO_STRING(xpt2046_y_bias,3,5);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_XPT2046_y_bias_start_address,convert_float_to_string_buffer);    
    
    /*Save x and y decrease bias in the EEPROM 24FC1026*/ 
    for(calibration_number=2;calibration_number>0;calibration_number--)
    {
        EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_XPT2046_x_decrease_bias_start_address+calibration_number-1,xpt2046_x_decrease_bias); //From low byte to high byte
        xpt2046_x_decrease_bias=xpt2046_x_decrease_bias>>8; 
    }    
    for(calibration_number=2;calibration_number>0;calibration_number--)
    {
        EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_XPT2046_y_decrease_bias_start_address+calibration_number-1,xpt2046_y_decrease_bias); //From low byte to high byte
        xpt2046_y_decrease_bias=xpt2046_y_decrease_bias>>8; 
    } 
    
    printf("\rSAVE DONE-complete");    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void XPT2046_READ_BIASS_FROM_EEPROM_24FC1026(void)
{
    unsigned char byte;
   
    printf("\rXPT2046 biass uploading from EEPROM 24FC1026:");
    
    EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_XPT2046_x_bias_start_address,10);  
    xpt2046_x_bias=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float
    EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_XPT2046_y_bias_start_address,10);  
    xpt2046_y_bias=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float
    
    printf("\rxpt2046_x_bias: %4.5f",xpt2046_x_bias);
    printf("\rxpt2046_y_bias: %4.5f",xpt2046_y_bias);

    EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_XPT2046_x_decrease_bias_start_address,2); 
    xpt2046_x_decrease_bias=0;   //Reset
    for(byte=0;byte<2;byte++)
    {
        xpt2046_x_decrease_bias=xpt2046_x_decrease_bias<<8;        
        xpt2046_x_decrease_bias=xpt2046_x_decrease_bias + eeprom_24fc1026_data[byte]; //From high byte to low byte
    }
    EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_XPT2046_y_decrease_bias_start_address,2); 
    xpt2046_y_decrease_bias=0;   //Reset
    for(byte=0;byte<2;byte++)
    {
        xpt2046_y_decrease_bias=xpt2046_y_decrease_bias<<8;        
        xpt2046_y_decrease_bias=xpt2046_y_decrease_bias + eeprom_24fc1026_data[byte]; //From high byte to low byte
    }
    
    printf("\rxpt2046_x_decrease_bias: %d",xpt2046_x_decrease_bias);
    printf("\rxpt2046_y_decrease_bias: %d",xpt2046_y_decrease_bias);
}       
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void XPT2046_DEFINE_TOUCH_AREA_8bits(unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height)
{
    xpt2046_touch_flag=0;   //Reset, '0'-untouch, '1'-touch
    
    //Draw the difine area with a square (for testing only):
    //ILI9341_DRAW_SQUARE_EXTERNAL(ILI9341_YELLOW,page_start,column_start,length,height,1);
    
    XPT2046_READ_POSITION_8bits();     
    //printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data); 
    if(xpt2046_x_data!=0 && xpt2046_y_data!=127)        //Read the position x & y only if touch detected
    {
        XPT2046_CONVERT_POSITION_TO_PIXEL();
        
        if((xpt2046_y_data >= page_start && xpt2046_y_data < (page_start + height)) && (xpt2046_x_data >= column_start && xpt2046_x_data < (column_start + length)))
        {
            xpt2046_touch_flag=1;  //Sign as touched!   
        }
    } 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void XPT2046_DEFINE_TOUCH_AREA_12bits(unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height)
{
    xpt2046_touch_flag=0;   //Reset, '0'-untouch, '1'-touch
    
    //Draw the difine area with a square (for testing only):
    //ILI9341_DRAW_SQUARE_EXTERNAL(ILI9341_YELLOW,page_start,column_start,length,height,1);
    
    XPT2046_READ_POSITION_12bits();     
    //printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data); 
    if(xpt2046_x_data!=0 && xpt2046_y_data!=4095)        //Read the position x & y only if touch detected
    {
        XPT2046_CONVERT_POSITION_TO_PIXEL();
        
        if((xpt2046_y_data >= page_start && xpt2046_y_data < (page_start + height)) && (xpt2046_x_data >= column_start && xpt2046_x_data < (column_start + length)))
        {
            xpt2046_touch_flag=1;  //Sign as touched!   
        }
    } 
}