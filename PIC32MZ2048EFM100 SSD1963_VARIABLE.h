//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                       PIC32MZ2048EFM100 - SSD1963 DRIVER - VARIABLES                                     //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Parameters os the TFT:
unsigned int SSD1963_horizontal_size; //Number of columns
unsigned int SSD1963_vertical_size;//Number of pages

unsigned int  HDP;
unsigned int  HT;
unsigned int  HPS;
unsigned int  LPS;
unsigned char HPW;

unsigned int  VDP;
unsigned int  VT;
unsigned int  VPS;
unsigned int  FPS;
unsigned char VPW;

/*MODES with function "SSD1963_SET_OPERATION_MODE():*/
#define SSD1963_operation_mode_ENTER_SLEEP_MODE         0x10
#define SSD1963_operation_mode_SLEEP_OUT                0x11
#define SSD1963_operation_mode_NORMAL_DISPLAY_MODE_ON   0x13
#define SSD1963_operation_mode_DISPLAY_INVERSION_OFF    0x20
#define SSD1963_operation_mode_DISPLAY_INVERSION_ON     0x21
#define SSD1963_operation_mode_DISPLAY_OFF              0x28
#define SSD1963_operation_mode_DISPLAY_ON               0x29
#define SSD1963_operation_mode_IDLE_MODE_OFF            0x38
#define SSD1963_operation_mode_IDLE_MODE_ON             0x39
#define SSD1963_operation_mode_ENTER_DEEP_SLEEP         0xe5

/*Options with function "SSD1963_SET_FORM_VIEW(): - command 'SET_ADDRESS_MODE'*/
//Options for bits MV MX MY:
#define SSD1963_form_view_NORMAL                    0x00
/*                                                  For 'NORMAL':          column
 *                                                                       -----------
 *  |--             |--                                            page->|         |
 *  |-      =>      |-                                                   |         |
 *  |               |                                                    -----------
 *                                                                        
 */                                                                     
#define SSD1963_form_view_Y_MIRROR                  0x20
/*
 *  |--             |
 *  |-      =>      |-
 *  |               |--
 */
#define SSD1963_form_view_X_MIRROR                  0x40
/*
 *  |--             --|
 *  |-      =>       -|
 *  |                 |
 */
#define SSD1963_form_view_X_Y_MIRROR                0x60
/*
 *  |--               |
 *  |-      =>       -|
 *  |               --|
 */
#define SSD1963_form_view_X_Y_EXCHANGE              0x80
/*
 *  |--              _  _  _
 *  |-      =>      |  |
 *  |               |
 */
#define SSD1963_form_view_X_Y_EXCHANGE_Y_MIRROR     0xa0
/*
 *  |--             |
 *  |-      =>      |_ |_ _
 *  |               
 */
#define SSD1963_form_view_X_Y_EXCHANGE_X_MIRROR     0xc0
/*
 *  |--              _  _  _
 *  |-      =>           |  |
 *  |                       |
 */
#define SSD1963_form_view_X_Y_EXCHANGE_X_Y_MIRROR   0xe0
/*
 *  |--            
 *  |-      =>              |
 *  |                _  _| _|
 */

unsigned char ssd1963_contrast=0;
unsigned char ssd1963_brightness=0;
unsigned char ssd1963_saturation=0;

/*SSD1963 commands for initial*/
#define SSD1963_initial_command_SET_PLL_MN                  0xe2 
#define SSD1963_initial_command_SET_PLL                     0xe0
#define SSD1963_initial_command_SET_LCD_MODE                0xb0
#define SSD1963_initial_command_SET_LSHIFT_FREQ             0xe6 
#define SSD1963_initial_command_SET_HORI_PERIOD             0xb4 
#define SSD1963_initial_command_SET_VERT_PERIOD             0xb6
#define SSD1963_initial_command_SET_GPIO_CONF               0xb8
#define SSD1963_initial_command_SET_GPIO_VALUE              0xba
#define SSD1963_initial_command_SET_PIXEL_DATA_INTERFACE    0xf0
#define SSD1963_initial_command_SET_GAMMA_CURVE             0x26

/*MODES with function "SSD1963_POWER_SAVING_MODE():*/
#define SSD1963_power_saving_DISPLAY_enter              1
#define SSD1963_power_saving_DISPLAY_exit               2
#define SSD1963_power_saving_DISPLAY_and_SSD1963_enter  3
#define SSD1963_power_saving_DISPLAY_and_SSD1963_exit   4

/*Color LUT definitions*/
#define SSD1963_BLACK       0x0000     
#define SSD1963_NAVY        0x000F      
#define SSD1963_DARKGREEN   0x03E0     
#define SSD1963_DARKCYAN    0x03EF     
#define SSD1963_MAROON      0x7800     
#define SSD1963_PURPLE      0x780F     
#define SSD1963_OLIVE       0x7BE0     
#define SSD1963_LIGHTGREY   0xC618     
#define SSD1963_DARKGREY    0x7BEF     
#define SSD1963_BLUE        0x001F    
#define SSD1963_GREEN       0x07E0     
#define SSD1963_CYAN        0x07FF      
#define SSD1963_RED         0xF800     
#define SSD1963_MAGENTA     0xF81F      
#define SSD1963_YELLOW      0xFFE0     
#define SSD1963_WHITE       0xFFFF     
#define SSD1963_ORANGE      0xFB00     
#define SSD1963_GREENYELLOW 0xAFE5     
#define SSD1963_PINK        0xF81F

/*IN USE WITH PICTURES FROM microSD*/
unsigned long ssd1963_pixel_counter=0;  //Used to count the pixels we write to the TFT, becuase the data doesn't fill full sector on the microSD
unsigned long ssd1963_pixel_limit;

#define SSD1963_PICTURE_FULL_SCREEN     1
#define SSD1963_PICTURE_NOT_FULL_SCREEN 2
unsigned char ssd1963_picture_from_microsd_kind;    //Used to define if 'full screen' picture, or picture 'somewhere' on th TFT

/*Options with function "SSD1963_PICTURES_SLIDESHOW():*/
#define SSD1963_picture_from_internal_flash 1
#define SSD1963_picture_from_microSD        2
////////////
#define SSD1963_slideshow_direction_up      1
#define SSD1963_slideshow_direction_down    2
////////////
unsigned long SSD1963_picture_INDEX_on_SLIDSHOW; 
unsigned char ssd1963_file_flag=0;  //Sign if the file is BMP/bmp and full size picture: '0'-error, '1/2'-good'
unsigned char ssd1963_slidshow_exit_flag=0; //'0'-'stop' botton wasn't preessed, '1' 'stop' botton did pressed

#define SSD1963_special_color_effect_CONVERT_BITS               1
#define SSD1963_special_color_effect_8_COLORS                   2
#define SSD1963_special_color_effect_CONVERT_BITS_and_8_COLORS  3
#define SSD1963_special_color_effect_NORMAL                     4

//With EEPROM 24FC1026:
#define SSD1963_with_EEPROM_24FC1026_save       1
#define SSD1963_with_EEPROM_24FC1026_dont_save  2

unsigned long ssd1963_full_resolution_bytes=0;
