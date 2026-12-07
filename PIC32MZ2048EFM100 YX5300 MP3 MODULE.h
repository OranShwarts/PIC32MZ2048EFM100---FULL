//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                           PIC32MZ2048EFM100   -   YX5300 MP3 MODULE                                      //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * Play mp3/WAV file.
 * Suport FAT16/FAT32.
 * UART baud rate = 9600    
*/

#include "C:/microchip/harmony/v1_07_01/framework/peripheral/usart/plib_usart.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*******************************************************************************************************/
#define YX5300_MP3_MODULE_use_UART_module    USART_ID_4            //Change the UART used with this device
/*******************************************************************************************************/
/*List of commands*/
#define YX5300_NEXT_SONG                        0x01
#define YX5300_PREVIOUS_SONG                    0x02
#define YX5300_PLAY_WITH_INDEX                  0x03
#define YX5300_VOLUME_UP                        0x04
#define YX5300_VOLUME_DOWN                      0x05
#define YX5300_SET_VOLUME                       0x06
#define YX5300_SLEEP_MODE                       0x0a
#define YX5300_WAKE_UP                          0x0b
#define YX5300_RESET                            0x0c
#define YX5300_PLAY                             0x0d
#define YX5300_PAUSE                            0x0e
#define YX5300_PLAY_WITH_FOLDER_AND_FILE_NAME   0x0f
#define YX5300_STOP                             0x16
/////////////////////////////////
#define YX5300_NO_FEEDBACK                      0x00                           
#define YX5300_FEEDBACK                         0x01
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void YX5300_MP3_MODULE_write_command(unsigned char command,unsigned char feedback,unsigned char data1,unsigned char data2);
/////////////////////////////////
void YX5300_MP3_MODULE_ACTIONS(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void YX5300_MP3_MODULE_write_command(unsigned char command,unsigned char feedback,unsigned char data1,unsigned char data2)
{
    PIC32MZ2048EFM100_UART_WRITE_BYTE(YX5300_MP3_MODULE_use_UART_module,0x7e);      //Start byte
    PIC32MZ2048EFM100_UART_WRITE_BYTE(YX5300_MP3_MODULE_use_UART_module,0xff);      //Version
    PIC32MZ2048EFM100_UART_WRITE_BYTE(YX5300_MP3_MODULE_use_UART_module,0x06);      //Number of bytes without start+stop
    PIC32MZ2048EFM100_UART_WRITE_BYTE(YX5300_MP3_MODULE_use_UART_module,command);
    PIC32MZ2048EFM100_UART_WRITE_BYTE(YX5300_MP3_MODULE_use_UART_module,feedback);      
    PIC32MZ2048EFM100_UART_WRITE_BYTE(YX5300_MP3_MODULE_use_UART_module,data1);
    PIC32MZ2048EFM100_UART_WRITE_BYTE(YX5300_MP3_MODULE_use_UART_module,data2);
    PIC32MZ2048EFM100_UART_WRITE_BYTE(YX5300_MP3_MODULE_use_UART_module,0xef);      //Stop byte  
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void YX5300_MP3_MODULE_ACTIONS(void)
{
    unsigned char key;
    
    key=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);     
    if(key!='\0')
    {
        switch(key)
        {
            case '1':
                PIC_UART_MAX399_choose_PORT_1;
                printf("\rPORT 1");
                break;
            case '2':
                PIC_UART_MAX399_choose_PORT_2;
                printf("\rPORT 2");
                break;
            case '3':
                PIC_UART_MAX399_choose_PORT_3;
                printf("\rPORT 3");
                break;
            case '4':
                PIC_UART_MAX399_choose_PORT_4;
                printf("\rPORT 4");
                break;                
                
            case 'a':
                YX5300_MP3_MODULE_write_command(YX5300_PLAY,YX5300_NO_FEEDBACK,0,0);
                printf("\rPLAY");
                break;
            case 'b':
                YX5300_MP3_MODULE_write_command(YX5300_PAUSE,YX5300_NO_FEEDBACK,0,0);
                printf("\rPAUSE");
                break;
            case 'c':
                YX5300_MP3_MODULE_write_command(YX5300_STOP,YX5300_NO_FEEDBACK,0,0);
                printf("\rSTOP");
                break;                
        }
    }
}