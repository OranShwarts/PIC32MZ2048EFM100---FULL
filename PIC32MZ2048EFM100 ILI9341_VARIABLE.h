//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                       PIC32MZ2048EFM100 - ILI9341 DRIVER - VARIABLES                                     //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*MODES with function "ILI9341_SET_OPERATION_MODE():*/
#define ILI9341_operation_mode_ENTER_SLEEP_MODE         0x10
#define ILI9341_operation_mode_SLEEP_OUT                0x11
#define ILI9341_operation_mode_NORMAL_DISPLAY_MODE_ON   0x13
#define ILI9341_operation_mode_DISPLAY_INVERSION_OFF    0x20
#define ILI9341_operation_mode_DISPLAY_INVERSION_ON     0x21
#define ILI9341_operation_mode_DISPLAY_OFF              0x28
#define ILI9341_operation_mode_DISPLAY_ON               0x29
#define ILI9341_operation_mode_IDLE_MODE_OFF            0x38
#define ILI9341_operation_mode_IDLE_MODE_ON             0x39

/*Options with function "ILI9341_SET_FORM_VIEW(): - command 'MEMORY ACCESS CONTROL-MADCTRL'*/
//Options for bits MV MX MY:
#define ILI9341_form_view_NORMAL                    0x00
/*                                                  For 'NORMAL':       column
 *                                                                       -----
 *  |--             |--                                           page->|     |
 *  |-      =>      |-                                                  |     |
 *  |               |                                                   |     |
 *                                                                       -----
 */                                                                     
#define ILI9341_form_view_Y_MIRROR                  0x20
/*
 *  |--             |
 *  |-      =>      |-
 *  |               |--
 */
#define ILI9341_form_view_X_MIRROR                  0x40
/*
 *  |--             --|
 *  |-      =>       -|
 *  |                 |
 */
#define ILI9341_form_view_X_Y_MIRROR                0x60
/*
 *  |--               |
 *  |-      =>       -|
 *  |               --|
 */
#define ILI9341_form_view_X_Y_EXCHANGE              0x80
/*
 *  |--              _  _  _
 *  |-      =>      |  |
 *  |               |
 */
#define ILI9341_form_view_X_Y_EXCHANGE_Y_MIRROR     0xa0
/*
 *  |--             |
 *  |-      =>      |_ |_ _
 *  |               
 */
#define ILI9341_form_view_X_Y_EXCHANGE_X_MIRROR     0xc0
/*
 *  |--              _  _  _
 *  |-      =>           |  |
 *  |                       |
 */
#define ILI9341_form_view_X_Y_EXCHANGE_X_Y_MIRROR   0xe0
/*
 *  |--            
 *  |-      =>              |
 *  |                _  _| _|
 */

/*Options with function "ILI9341_SET_BACKLIGHT():*/
//The calculation is done with PWM 1
#define ILI9341_backlight_0    100    //Backlight off
#define ILI9341_backlight_10   90
#define ILI9341_backlight_20   80
#define ILI9341_backlight_30   70
#define ILI9341_backlight_40   60
#define ILI9341_backlight_50   50
#define ILI9341_backlight_60   40
#define ILI9341_backlight_70   30
#define ILI9341_backlight_80   20
#define ILI9341_backlight_90   10
#define ILI9341_backlight_100  0    //Backlight in maximum
unsigned char ili9341_backlight=ILI9341_backlight_0;

/*ILI9341 commands for initial*/
#define ILI9341_initial_command_POWER_CONTROL_A                     0xcb
#define ILI9341_initial_command_POWER_CONTROL_B                     0xcf
#define ILI9341_initial_command_DRIVER_TIMING_CONTROL_A             0xe8
#define ILI9341_initial_command_DRIVER_TIMING_CONTROL_B             0xea             
#define ILI9341_initial_command_POWER_ON_SWQUENCE_CONTROL           0xed
#define ILI9341_initial_command_PUMP_RATIO_CONTROL                  0xf7
#define ILI9341_initial_command_POWER_CONTROL_1                     0xc0
#define ILI9341_initial_command_POWER_CONTROL_2                     0xc1
#define ILI9341_initial_command_VCOM_CONTROL_1                      0xc5
#define ILI9341_initial_command_VCOM_CONTROL_2                      0xc7
#define ILI9341_initial_command_FRAME_RATE_CONTROL_NORMAL_MODE      0xb1
#define ILI9341_initial_command_FRAME_RATE_CONTROL_IDLE_MODE        0xb2
#define ILI9341_initial_command_FRAME_RATE_CONTROL_PARTIAL_MODE     0xb3
#define ILI9341_initial_command_DISPLAY_FUNCTION_CONTROL            0xb6
#define ILI9341_initial_command_COLMOD_PIXEL_FORMAT_SET             0x3a
#define ILI9341_initial_command_ENABLE_3G                           0xf2
#define ILI9341_initial_command_GAMMA_SET                           0x26
#define ILI9341_initial_command_POSITIVE_GAMMA_CORRECTION           0xe0
#define ILI9341_initial_command_NEGATIVE_GAMMA_CORRECTION           0xe1
#define ILI9341_initial_command_DISPLAY_INVERSION_CONTROL           0xb4

/*Color LUT definitions*/
#define ILI9341_BLACK       0x0000     
#define ILI9341_NAVY        0x000F      
#define ILI9341_DARKGREEN   0x03E0     
#define ILI9341_DARKCYAN    0x03EF     
#define ILI9341_MAROON      0x7800     
#define ILI9341_PURPLE      0x780F     
#define ILI9341_OLIVE       0x7BE0     
#define ILI9341_LIGHTGREY   0xC618     
#define ILI9341_DARKGREY    0x7BEF     
#define ILI9341_BLUE        0x001F    
#define ILI9341_GREEN       0x07E0     
#define ILI9341_CYAN        0x07FF      
#define ILI9341_RED         0xF800     
#define ILI9341_MAGENTA     0xF81F      
#define ILI9341_YELLOW      0xFFE0     
#define ILI9341_WHITE       0xFFFF     
#define ILI9341_ORANGE      0xFD20     
#define ILI9341_GREENYELLOW 0xAFE5     
#define ILI9341_PINK        0xF81F

#define ILI9341_NUMBER_OF_PIXELS    153600      //320*240= 76,800 *2(16 bits per one pixel)  =153,600 , without BMP header

/*IN USE WITH PICTURES FROM microSD*/
unsigned long ili9341_pixel_counter=0;  //Used to count the pixels we write to the TFT, becuase the data doesn't fill full sector on the microSD
unsigned long ili9341_pixel_limit;

#define ILI9341_PICTURE_FULL_SCREEN     1
#define ILI9341_PICTURE_NOT_FULL_SCREEN 2
unsigned char ili9341_picture_from_microsd_kind;    //Used to define if 'full screen' picture, or picture 'somewhere' on th TFT

/*Options with function "ILI9341_PICTURES_SLIDESHOW():*/
#define ILI9341_picture_from_internal_flash 1
#define ILI9341_picture_from_microSD        2
////////////
#define ILI9341_slideshow_direction_up      1
#define ILI9341_slideshow_direction_down    2
////////////
unsigned long ILI9341_picture_INDEX_on_SLIDSHOW; 
unsigned char ili9341_file_flag=0;  //Sign if the file is BMP/bmp and 153,670 bytes size: '0'-error, '1/2'-good'
unsigned char ili9341_slidshow_exit_flag=0; //'0'-'stop' botton wasn't preessed, '1' 'stop' botton did pressed

#define ILI9341_SPI_LOW_SPEED    PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_4,SPI_mode_0,SPI_baud_rate_10Mhz);
#define ILI9341_SPI_HIGH_SPEED   PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_4,SPI_mode_0,SPI_baud_rate_25Mhz);

#define ILI9341_special_color_effect_CONVERT_BITS               1
#define ILI9341_special_color_effect_8_COLORS                   2
#define ILI9341_special_color_effect_CONVERT_BITS_and_8_COLORS  3
#define ILI9341_special_color_effect_NORMAL                     4

//With EEPROM 24FC1026:
#define ILI9341_with_EEPROM_24FC1026_save       1
#define ILI9341_with_EEPROM_24FC1026_dont_save  2

