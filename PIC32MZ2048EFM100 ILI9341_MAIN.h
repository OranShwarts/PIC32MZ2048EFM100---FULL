//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         PIC32MZ2048EFM100 - ILI9341 DRIVER - MAIN                                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * ILI9341 is TFT controller for and 2.2'/2.4'/2.6'/2.8'/3.2' with PARALLEL or SPI interface.
 * Resolusion: 320 x 240.
 * Pixels: 16 bit (5-6-5 RGB).
 * Bytes per full screen: 320 x 240 x 2 = 153,600 bytes.
 * 
 * SPI speed:
 * For initial with all displays - 10MHz
 * After the initial: some of the displays can work with 25MHz, and some with 10MHz (test 25MHz, if doesn't work - set to 10MHz). 
 * SPI speed of 50MHz doesn't work at all!
 * 
 * COLUMN and PAGE:
 *                  ---------------------------------------------
 *                  |                <--PAGE-->                 |
 *                  |                   320                     |
 *                  |                                           |
 *                  |                                           |
 *                  |                                           |COLUMN
 *                  |                                           | 240
 *                  |                                           |
 *                  |                                           | 
 *                  ---------------------------------------------
 * 
 * Backlight:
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
#define ILI9341_use_SPI_module        SPI_ID_4            //Change the SPI used with this device
#define ILI9341_chip_SELECT           P_RD9=0;            //Change the CS of SPI/PMP used with this device
#define ILI9341_chip_deSELECT         P_RD9=1;            //Change the CS of SPI/PMP used with this device
/*******************************************************************************************************/
#define ILI9341_RESX                  P_RA1
#define ILI9341_DCX                   P_RB12              //'0' - command, '1' - data
/*LED pin (backlight) is driven by OC1 (PWM), pin RB14*/
//KEYS:
#define ILI9341_backlight_SET         RTCC_SW_WATCH_SET
#define ILI9341_backlight_UP          RTCC_SW_UP
#define ILI9341_backlight_DOWN        RTCC_SW_DOWN
#define ILI9341_slidshow_exit         RTCC_SW_UP
/////////////////
#define ILI9341_interface_SPI         1
#define ILI9341_interface_PMP         2
#define ILI9341_SET_interface         ILI9341_interface_SPI
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "PIC32MZ2048EFM100 ILI9341_VARIABLE.h"
#include "PIC32MZ2048EFM100 ILI9341_SPI_INITIAL.h"
#include "PIC32MZ2048EFM100 ILI9341_SPI_FUNCTIONS.h"
#include "PIC32MZ2048EFM100 ILI9341_PMP_INITIAL.h"
#include "PIC32MZ2048EFM100 ILI9341_PMP_FUNCTIONS.h"
/////////////////////////
#include "PIC32MZ2048EFM100 TFT BMP 1.h"
#include "PIC32MZ2048EFM100 TFT BMP 2.h"
#include "PIC32MZ2048EFM100 TFT BMP 3.h"
#include "PIC32MZ2048EFM100 TFT BMP 4.h"
#include "PIC32MZ2048EFM100 TFT BMP 5.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//This functions are for SPI and PMP:
void ILI9341_SET_BACKLIGHT(void);
void ILI9341_BACKLIGHT_SETTING(void);
unsigned int ILI9341_CONVERT_RGB_888_TO_565(unsigned long color);
void microSD_FAT32_action_with_data_SHOW_ON_TFT_ILI9341(signed long long file_size,unsigned long cluster_to_read);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_SET_BACKLIGHT(void)
{
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(ili9341_backlight);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_BACKLIGHT_SETTING(void)
{
    unsigned char temp,exit_flag=0;
    
    printf("\rILI9341 backlight setting: (0-high 100-low)");
    
    ili9341_backlight=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_ILI9341_backlight_address);
    
    do
    {
        do
        {
            temp=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
        }
        while(temp=='\0');
        
        if(temp=='a')   //Up
        {            
            if(ili9341_backlight>=1)
            {
                ili9341_backlight--;
            }
            else
            {
                ili9341_backlight=10;
            }

            temp=ili9341_backlight;
            ili9341_backlight=ili9341_backlight * 10;
            printf("\r %d",ili9341_backlight);
            ILI9341_SET_BACKLIGHT();
            PIC32MZ2048EFM100_delay_mSECONDS(200); 
            ili9341_backlight=temp;
        }
        ///////////////////////////
        if(temp=='b')   //Down
        {
            ili9341_backlight++;
            if(ili9341_backlight>10)
            {
                ili9341_backlight=0;
            }
            
            temp=ili9341_backlight;
            ili9341_backlight=ili9341_backlight * 10;
            printf("\r %d",ili9341_backlight);
            ILI9341_SET_BACKLIGHT();
            PIC32MZ2048EFM100_delay_mSECONDS(200); 
            ili9341_backlight=temp;
        }
        ///////////////////////////
        if(temp=='r')   //Reset to default
        {
            ili9341_backlight=30;
            printf("\r %d",ili9341_backlight);
            ILI9341_SET_BACKLIGHT();
            PIC32MZ2048EFM100_delay_mSECONDS(200); 
            ili9341_backlight=3;   
        }
        /////////////////////////// 
        if(temp=='s')   //Set the ILI9341
        {
            exit_flag=1;    //Stop   
        }        
    }
    while(exit_flag==0);
    
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_ILI9341_backlight_address,ili9341_backlight);
    
    ili9341_backlight=ili9341_backlight * 10;

    ILI9341_SET_BACKLIGHT();
    
    printf("\rDone");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int ILI9341_CONVERT_RGB_888_TO_565(unsigned long color)
{
    unsigned char red,green,blue;
    unsigned int color565;
    
    blue=color;
    color=color>>8;
    green=color;
    color=color>>8;
    red=color;
    
    color565=(((red>>3)<<11) | ((green>>2)<<5) | (blue>>3));
    
    return color565;        
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_action_with_data_SHOW_ON_TFT_ILI9341(signed long long file_size,unsigned long cluster_to_read)
{
    unsigned char stop_flag=0;
    unsigned long sector_number;

    ili9341_pixel_counter=0;//Count bytes (reset)

    switch(ILI9341_SET_interface)
    {
        case ILI9341_interface_SPI:
            switch(ili9341_picture_from_microsd_kind)
            {
                case ILI9341_PICTURE_FULL_SCREEN:
                    while(stop_flag==0) //Write to TFT untill 153600 bytes                                                                                              //Read the file
                    {
                        microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

                        for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
                        {
                            stop_flag=microSD_READ_BLOCK_AND_SEND_TO_ILI9341_SPI_FULL_SCREEN(microSD_temp_address_in_SECTORS,512);
                            microSD_temp_address_in_SECTORS++;
                            file_size=file_size-512;
                        }

                        cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
                    }
                    break;

                case ILI9341_PICTURE_NOT_FULL_SCREEN:
                    while(stop_flag==0) //Write to TFT untill the limit number                                                                                            //Read the file
                    {
                        microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

                        for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
                        {
                            stop_flag=microSD_READ_BLOCK_AND_SEND_TO_ILI9341_SPI_NOT_FULL_SCREEN(microSD_temp_address_in_SECTORS,512);
                            microSD_temp_address_in_SECTORS++;
                            file_size=file_size-512;
                        }

                        cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
                    }
                    break;
            }
            break;
            //////////////////////////////////////////////////////
        case ILI9341_interface_PMP:
            switch(ili9341_picture_from_microsd_kind)
            {
                case ILI9341_PICTURE_FULL_SCREEN:
                    while(stop_flag==0) //Write to TFT untill 153600 bytes                                                                                              //Read the file
                    {
                        microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

                        for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
                        {
                            stop_flag=microSD_READ_BLOCK_AND_SEND_TO_ILI9341_PMP_FULL_SCREEN(microSD_temp_address_in_SECTORS,512);
                            microSD_temp_address_in_SECTORS++;
                            file_size=file_size-512;
                        }

                        cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
                    }
                    break;

                case ILI9341_PICTURE_NOT_FULL_SCREEN:
                    while(stop_flag==0) //Write to TFT untill the limit number                                                                                            //Read the file
                    {
                        microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

                        for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
                        {
                            stop_flag=microSD_READ_BLOCK_AND_SEND_TO_ILI9341_PMP_NOT_FULL_SCREEN(microSD_temp_address_in_SECTORS,512);
                            microSD_temp_address_in_SECTORS++;
                            file_size=file_size-512;
                        }

                        cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
                    }
                    break;
            }            
            break;
    }    
}