//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         PIC32MZ2048EFM100 - SSD1963 DRIVER - MAIN                                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * Pixels: 16 bit (5-6-5 RGB).
 * 
 * Resolusion: 480 x 272:
 * Bytes per full screen: 480 x 272 x 2 = 261,120 bytes.
 * Resolusion: 800 x 480:
 * Bytes per full screen: 800 x 480 x 2 = 768,000 bytes.
 * 
 * COLUMN and PAGE:
 *                  ---------------------------------------------
 *                  |                <--COLUMN-->               |
 *                  |                    480                    |
 *                  |                                           |
 *                  |                                           |
 *                  |                                           |PAGE
 *                  |                                           |272
 *                  |                                           |
 *                  |                                           | 
 *                  ---------------------------------------------
 * 
 * If a picture shown on the display is corrupted, change the 'RGB_ORDER' downstairs ('RGB_ORDER'/'BRG_ORDER').
 * If it's still corrupted, change the colors of the display ('16M_COLORS'/'262K_COLORS').
 * If it's still corrupted, change the LCD frequency 'SSD1963_initial_command_SET_LSHIFT_FREQ'. 
 * 
 * Don't forget to set the picture in the right direction (0, 90, 180, 270) in the PC, else the picture will shown corrupted.
 * 
 * PIXEL CLOCK is the refresh rate.
 * Slower clock will seen as wave on the display.
 * 
 * Backlight:
 * VERY IMPORTANT: always use one voltage regulator for the TFT controller (SSD1963), and another one for the backlight.
 * Use the 2 voltage regulators for the TFT only! not with another devices!
 * Some of the displays are work on 5v and some on 3.3v.
 * Power the display with 3.3v at first, if the backlight is flickering (flashes), changes to 5v.
 * 
 * Two ways to transfer data to the SSD1963:
 * 1) PIC32MZ2048EFM100_PMP_WRITE(data_16bit);   //Data-slow
 * 2) PLIB_PMP_MasterSend(PMP_ID_0,data_16bit);   //Data-fast
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*******************************************************************************************************/
#define SSD1963_chip_SELECT           P_RD9=0;            //Change the CS of PMP used with this device
#define SSD1963_chip_deSELECT         P_RD9=1;            //Change the CS of PMP used with this device
/*******************************************************************************************************/
#define SSD1963_RESX                  P_RA1
#define SSD1963_DCX                   P_RB12              //'0' - command, '1' - data
/*LED pin (backlight) is driven by OC1 (PWM), pin RB14*/
//KEYS:
#define SSD1963_backlight_SET         RTCC_SW_WATCH_SET
#define SSD1963_backlight_UP          RTCC_SW_UP
#define SSD1963_backlight_DOWN        RTCC_SW_DOWN
#define SSD1963_slidshow_exit         RTCC_SW_UP

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
#define SSD1963_480_272_RES         1
#define SSD1963_800_480_RES         2
#define SSD1963_SET_RES             SSD1963_480_272_RES

#define SSD1963_RGB_ORDER           0x00    //4.3" from EBAY, 7" from EBAY
#define SSD1963_BRG_ORDER           0x08    //4.3" from BUY DISPLAY (480*272, 800*480)
#define SSD1963_SET_color_ORDER     SSD1963_BRG_ORDER

#define SSD1963_16M_COLORS          0x20    //4.3" from EBAY, 4.3" from BUY DISPLAY (480*272, 800*480)
#define SSD1963_262K_COLORS         0x19    //7" from EBAY
#define SSD1963_SET_COLORS          SSD1963_16M_COLORS

#define SSD1963_7_5MHz_PIXEL_CLOCK  1       //4.3" from EBAY, 4.3" from BUY DISPLAY (480*272)  
#define SSD1963_27_7MHz_PIXEL_CLOCK 2
#define SSD1963_50MHz_PIXEL_CLOCK   3       //7" from EBAY, 4.3" from BUY DISPLAY (800*480)      
#define SSD1963_SET_PIXEL_CLOCK     SSD1963_7_5MHz_PIXEL_CLOCK
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "PIC32MZ2048EFM100 SSD1963_VARIABLE.h"
#include "PIC32MZ2048EFM100 SSD1963_FUNCTIONS.h"
/////////////////////////
//#include "PIC32MZ2048EFM100 TFT BMP 1.h"
//#include "PIC32MZ2048EFM100 TFT BMP 2.h"
//#include "PIC32MZ2048EFM100 TFT BMP 3.h"
//#include "PIC32MZ2048EFM100 TFT BMP 4.h"
//#include "PIC32MZ2048EFM100 TFT BMP 5.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_PARAMETERS(void);
void SSD1963_PIXEL_CLOCK(void);
void SSD1963_INITIAL(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_PARAMETERS(void)
{
    switch(SSD1963_SET_RES)
    {
        case SSD1963_480_272_RES:
            SSD1963_horizontal_size=480; //Number of columns
            SSD1963_vertical_size=272; //Number of pages
            //Horizontal:        
            HDP=479;
            HT=525;
            HPS=43;
            LPS=1;
            HPW=42;
            //Vertical:
            VDP=271;
            VT=288;
            VPS=12;
            FPS=1;
            VPW=11;             
            break;
        case SSD1963_800_480_RES:
            SSD1963_horizontal_size=800; //Number of columns
            SSD1963_vertical_size=480; //Number of pages
            //Horizontal:                    
            HDP=799;
            HT=1055;
            HPS=210;
            LPS=0;
            HPW=0;
            //Vertical:
            VDP=479;
            VT=524;
            VPS=34;
            FPS=0;
            VPW=0;            
            break;            
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_PIXEL_CLOCK(void)
{
    /*
     * Use 'SSD1963 PIXEL CLOCK.xlsx', or page 76 on the SSD1963 datasheet
     */
    unsigned char data[4]="0";
    
    switch(SSD1963_SET_PIXEL_CLOCK)
    {
        case SSD1963_7_5MHz_PIXEL_CLOCK:    data[0]=0x01;data[1]=0x33;data[2]=0x33; break;
        case SSD1963_27_7MHz_PIXEL_CLOCK:   data[0]=0x04;data[1]=0x70;data[2]=0xa9; break;          
        case SSD1963_50MHz_PIXEL_CLOCK:     data[0]=0x07;data[1]=0xff;data[2]=0xff; break;      
    }
    
    SSD1963_WRITE_COMMAND_WITHOUT_RETURN(SSD1963_initial_command_SET_LSHIFT_FREQ,data,3);        
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_INITIAL(void)
{
    unsigned char data[10]="0";
    
    /*Reset SSD1963*/
    SSD1963_chip_SELECT;
    SSD1963_RESX=1;
    PIC32MZ2048EFM100_delay_mSECONDS(5);
    ILI9341_RESX=0;
    PIC32MZ2048EFM100_delay_mSECONDS(15);    
    ILI9341_RESX=1;
    PIC32MZ2048EFM100_delay_mSECONDS(15);
    
    /*Set PLL*/
    data[0]=0x1d;data[1]=0x02;data[2]=0x04; //VCO=10MHz * (29+1)=300MHz, PLL frequency=300MHz / (2+1)=100Mhz    
    SSD1963_WRITE_COMMAND_WITHOUT_RETURN(SSD1963_initial_command_SET_PLL_MN,data,3);    
    data[0]=0x01;
    SSD1963_WRITE_COMMAND_WITHOUT_RETURN(SSD1963_initial_command_SET_PLL,data,1);  
	PIC32MZ2048EFM100_delay_mSECONDS(1);
    data[0]=0x03;
    SSD1963_WRITE_COMMAND_WITHOUT_RETURN(SSD1963_initial_command_SET_PLL,data,1);  
	PIC32MZ2048EFM100_delay_mSECONDS(5);
	
    SSD1963_SOFTWARE_RESET();
    
    SSD1963_PARAMETERS();
    
    /*Configure SSD1963 for TFT colors and clocks*/
    data[0]=SSD1963_SET_COLORS;
    data[1]=0x00;    
    data[2]=(HDP>>8) & 0x00ff;
    data[3]=HDP & 0x00ff;
    data[4]=(VDP>>8) & 0x00ff;
    data[5]=VDP & 0x00ff;
    data[6]=0x00;
    SSD1963_WRITE_COMMAND_WITHOUT_RETURN(SSD1963_initial_command_SET_LCD_MODE,data,7);  
	PIC32MZ2048EFM100_delay_mSECONDS(5);
    
    SSD1963_PIXEL_CLOCK();
            
    data[0]=(HT>>8) & 0x00ff;
    data[1]=HT & 0x00ff;
    data[2]=(HPS>>8) & 0x00ff;
    data[3]=HPS & 0x00ff;
    data[4]=HPW;
    data[5]=(LPS>>8) & 0x00ff;
    data[6]=LPS & 0x00ff;
    data[7]=0x00;    
    SSD1963_WRITE_COMMAND_WITHOUT_RETURN(SSD1963_initial_command_SET_HORI_PERIOD,data,8);  
    data[0]=(VT>>8) & 0x00ff;
    data[1]=VT & 0x00ff;
    data[2]=(VPS>>8) & 0x00ff;
    data[3]=VPS & 0x00ff;
    data[4]=VPW;
    data[5]=(FPS>>8) & 0x00ff;
    data[6]=FPS & 0x00ff;   
    SSD1963_WRITE_COMMAND_WITHOUT_RETURN(SSD1963_initial_command_SET_VERT_PERIOD,data,7); 
    
    /*Configure GPIO*/
    data[0]=0x00;data[1]=0x01;
    SSD1963_WRITE_COMMAND_WITHOUT_RETURN(SSD1963_initial_command_SET_GPIO_CONF,data,2);
    data[0]=0x00;
    SSD1963_WRITE_COMMAND_WITHOUT_RETURN(SSD1963_initial_command_SET_GPIO_VALUE,data,1);
    
    /*Configure data interface*/
    data[0]=0x03;
    SSD1963_WRITE_COMMAND_WITHOUT_RETURN(SSD1963_initial_command_SET_PIXEL_DATA_INTERFACE,data,1);    
    PIC32MZ2048EFM100_delay_mSECONDS(5);
    
    /*Set GAMMA*/
    data[0]=0x00;   
    SSD1963_WRITE_COMMAND_WITHOUT_RETURN(SSD1963_initial_command_SET_GAMMA_CURVE,data,1); 
    
    SSD1963_SET_FORM_VIEW(SSD1963_form_view_NORMAL,SSD1963_with_EEPROM_24FC1026_dont_save);
  
    SSD1963_READ_SETTING_FROM_EEPROM_24FC1026();  
    SSD1963_SET_IMAGE_POST_PROCESSOR();
    
    ssd1963_full_resolution_bytes=SSD1963_horizontal_size * SSD1963_vertical_size * 2;
    
    SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_ON);
   
    printf("\rSSD1963 TFT INITIAL COMPLETE");     
}
