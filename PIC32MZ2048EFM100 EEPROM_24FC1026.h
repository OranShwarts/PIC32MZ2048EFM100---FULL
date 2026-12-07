//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                          PIC32MZ2048EFM100 - EEPROM 24FC1026 (I2C)                                       //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * IMPORTANT:
 * Used SPEED: 100Khz, 400Khz, 1Mhz
 *
 * 1Mbit EEPROM I2C = 131,072 bytes
 *
 * NOT USING 'WRITE PROTECTION' FUNCTION!
 *
 * ADDRESS RANGE: 
 * FROM 0h TO FFFFh         =>  0 to 65,535 addresses! - BLOCK 1
 * FROM 10000h TO 1FFFFh    =>  0 to 65,535 addresses! - BLOCK 2
 *
 * PULLUP RESISTORS (recommended, but workes with 10Khom for all speeds!):
 * 10 khom for 100 kHz
 * 2  khom for 400 kHz and 1 MHz
 * 
 * Can't send more than 128 bytes in one communication (start => stop)
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------***MEMORY CAPACITY IN USE***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * To prevent problems when writing to 24FC1026, the data should arange in PAGES, 128 bytes!
 * 
 * MEMORY MAP OF THE DEVICE:
 * Block 1:
 * Bytes 0 to 27 - INFRARED COMMUNICATION (saved keys)
 * Byte 28 - INFRARED COMMUNICATION (kind of protocol)
 * Bytes 29 to 33 - MPU9250 - save accelerometer calibration for axis x
 * Bytes 34 to 38 - MPU9250 - save accelerometer calibration for axis Y
 * Bytes 39 to 43 - MPU9250 - save accelerometer calibration for axis Z
 * Bytes 44 to 48 - MPU9250 - save accelerometer calibration for pitch
 * Bytes 49 to 53 - MPU9250 - save accelerometer calibration for roll
 * Bytes 54 to 60 - MPU9250 - save magnetomer hard iron bias for axis x 
 * Bytes 61 to 67 - MPU9250 - save magnetomer hard iron bias for axis y 
 * Bytes 68 to 74 - MPU9250 - save magnetomer hard iron bias for axis z 
 * Bytes 75 to 81 - MPU9250 - save magnetomer soft iron bias for axis x
 * Bytes 82 to 88 - MPU9250 - save magnetomer soft iron bias for axis y
 * Bytes 89 to 95 - MPU9250 - save magnetomer soft iron bias for axis z
 * Bytes 96 to 101 - MPU9250 - save magnetomer east direction bias
 * Bytes 102 to 103 - MPU9250 - save gyroscope x min
 * Bytes 104 to 105 - MPU9250 - save gyroscope x max
 * Bytes 106 to 107 - MPU9250 - save gyroscope y min
 * Bytes 108 to 109 - MPU9250 - save gyroscope y max
 * Bytes 110 to 111 - MPU9250 - save gyroscope z min
 * Bytes 112 to 113 - MPU9250 - save gyroscope z max
 * Byte 114 - VS1003B - save volume setting
 * Byte 115 - VS1003B - save bass setting
 * Bytes 116 to 119 - VS1003B - save last song played
 * Byte 120 - ILI9341 - backlight (PWM 1) 
 * Byte 121 - ILI9341 - form view
 * Byte 122 - ILI9341 - special color efect
 * Bytes 123 to 126 - ILI9341 - save last picture on 'slidshow'
 * 
 * Bytes 128 to 137 - XPT2046 - save x bias
 * Bytes 138 to 147 - XPT2046 - save y bias
 * Bytes 148 to 149 - XPT2046 - save x decrease bias
 * Bytes 150 to 151 - XPT2046 - save y decrease bias
 * Byte 152 - SSD1963 - contrast
 * Byte 153 - SSD1963 - brightness
 * Byte 154 - SSD1963 - saturation
 * Byte 155 - SSD1963 - form view
 * Byte 156 - SSD1963 - special color efect
 * Bytes 157 to 160 - SSD1963 - save last picture on 'slidshow'
 */

//PAGE 1:
#define EEPROM_24FC1026_with_IR_RECEIVER_start_address                      0
#define EEPROM_24FC1026_with_IR_RECEIVER_last_address                       27
#define EEPROM_24FC1026_with_IR_RECEIVER_protocol_kind                      28
#define EEPROM_24FC1026_with_MPU9250_acc_cal_x_start_address                29
#define EEPROM_24FC1026_with_MPU9250_acc_cal_y_start_address                34
#define EEPROM_24FC1026_with_MPU9250_acc_cal_z_start_address                39
#define EEPROM_24FC1026_with_MPU9250_acc_cal_pitch_start_address            44
#define EEPROM_24FC1026_with_MPU9250_acc_cal_roll_start_address             49
#define EEPROM_24FC1026_with_MPU9250_mag_hard_iron_x_start_address          54
#define EEPROM_24FC1026_with_MPU9250_mag_hard_iron_y_start_address          61
#define EEPROM_24FC1026_with_MPU9250_mag_hard_iron_z_start_address          68
#define EEPROM_24FC1026_with_MPU9250_mag_soft_iron_x_start_address          75
#define EEPROM_24FC1026_with_MPU9250_mag_soft_iron_y_start_address          82
#define EEPROM_24FC1026_with_MPU9250_mag_soft_iron_z_start_address          89
#define EEPROM_24FC1026_with_MPU9250_mag_east_bias_start_address            96
#define EEPROM_24FC1026_with_MPU9250_gyro_x_min_start_address               102
#define EEPROM_24FC1026_with_MPU9250_gyro_x_max_start_address               104
#define EEPROM_24FC1026_with_MPU9250_gyro_y_min_start_address               106
#define EEPROM_24FC1026_with_MPU9250_gyro_y_max_start_address               108
#define EEPROM_24FC1026_with_MPU9250_gyro_z_min_start_address               110
#define EEPROM_24FC1026_with_MPU9250_gyro_z_max_start_address               112
#define EEPROM_24FC1026_with_VS1003B_volume_address                         114
#define EEPROM_24FC1026_with_VS1003B_bass_address                           115
#define EEPROM_24FC1026_with_VS1003B_last_song_played_start_address         116
#define EEPROM_24FC1026_with_ILI9341_backlight_address                      120
#define EEPROM_24FC1026_with_ILI9341_form_view_address                      121
#define EEPROM_24FC1026_with_ILI9341_special_color_efect_address            122
#define EEPROM_24FC1026_with_ILI9341_last_picture_slidshow_start_address    123
//PAGE 2:
#define EEPROM_24FC1026_with_XPT2046_x_bias_start_address                   128
#define EEPROM_24FC1026_with_XPT2046_y_bias_start_address                   138
#define EEPROM_24FC1026_with_XPT2046_x_decrease_bias_start_address          148
#define EEPROM_24FC1026_with_XPT2046_y_decrease_bias_start_address          150
#define EEPROM_24FC1026_with_SSD1963_contrast_address                       152
#define EEPROM_24FC1026_with_SSD1963_brightness_address                     153
#define EEPROM_24FC1026_with_SSD1963_saturation_address                     154
#define EEPROM_24FC1026_with_SSD1963_form_view_address                      155
#define EEPROM_24FC1026_with_SSD1963_special_color_efect_address            156
#define EEPROM_24FC1026_with_SSD1963_last_picture_slidshow_start_address    157

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*******************************************************************************************************/
#define EEPROM_24FC1026_use_I2C_module    I2C_ID_1          //Change the I2C used with this device
/*******************************************************************************************************/     
#define EEPROM_24FC1026_ADDRESS           0b10100000        //The 'slave' address for 24FC1026 (PINS A1='0', A2='0')
/////////////////
#define EEPROM_24FC1026_BLOCK_1           0b00000000        //First blobk- 512kbits ADDRESSES from 0 to 65,535
#define EEPROM_24FC1026_BLOCK_2           0b00000010        //Second blobk- 512kbits ADDRESSES from 0 to 65,535
/////////////////
#define EEPROM_24FC1026_PAGE_LIMIT        128               //Can't send more than 128 bytes in one communication ( start => stop)
/////////////////
unsigned char eeprom_24fc1026_data[];                        //For write + read
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void EEPROM_24FC1026_WRITE_BYTE(unsigned char block,unsigned char internal_address,unsigned char data);
unsigned char EEPROM_24FC1026_READ_BYTE(unsigned char block,unsigned char internal_address);
void EEPROM_24FC1026_WRITE_TEXT(unsigned char block,unsigned char internal_address,unsigned char *data);
void EEPROM_24FC1026_READ_TEXT(unsigned char block,unsigned char internal_address,unsigned char size);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 WRITE BYTE***  ///////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void EEPROM_24FC1026_WRITE_BYTE(unsigned char block,unsigned char internal_address,unsigned char data)
{
    unsigned char address;
    
    address=EEPROM_24FC1026_ADDRESS | block;                                            //Add the eeprom address with selected block
    
    PIC32MZ2048EFM100_I2C_START(EEPROM_24FC1026_use_I2C_module);                        //send Start
    PIC32MZ2048EFM100_I2C_ADDRESS(EEPROM_24FC1026_use_I2C_module,address,I2C_WRITE);    //Send slave address - write operation
    PIC32MZ2048EFM100_I2C_WRITE(EEPROM_24FC1026_use_I2C_module,internal_address>>8);    //Send address high
    PIC32MZ2048EFM100_I2C_WRITE(EEPROM_24FC1026_use_I2C_module,internal_address);       //Send address low
    PIC32MZ2048EFM100_I2C_WRITE(EEPROM_24FC1026_use_I2C_module,data);
    PIC32MZ2048EFM100_I2C_STOP_with_10msec_DELAY(EEPROM_24FC1026_use_I2C_module);                         //Send Stop
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char EEPROM_24FC1026_READ_BYTE(unsigned char block,unsigned char internal_address)
{
    unsigned char address,data;
    
    address=EEPROM_24FC1026_ADDRESS | block;                                            //Add the eeprom address with selected block
        
    PIC32MZ2048EFM100_I2C_START(EEPROM_24FC1026_use_I2C_module);                        //send Start
    PIC32MZ2048EFM100_I2C_ADDRESS(EEPROM_24FC1026_use_I2C_module,address,I2C_WRITE);    //Send slave address - write operation
    PIC32MZ2048EFM100_I2C_WRITE(EEPROM_24FC1026_use_I2C_module,internal_address>>8);    //Send address high
    PIC32MZ2048EFM100_I2C_WRITE(EEPROM_24FC1026_use_I2C_module,internal_address);       //Send address low
    PIC32MZ2048EFM100_I2C_RESTART(EEPROM_24FC1026_use_I2C_module);                      //send Restart
    PIC32MZ2048EFM100_I2C_ADDRESS(EEPROM_24FC1026_use_I2C_module,address,I2C_READ);     //Send slave address - read operation
    data=PIC32MZ2048EFM100_I2C_READ(EEPROM_24FC1026_use_I2C_module,I2C_NACK);           //NACK-stop
    PIC32MZ2048EFM100_I2C_STOP_with_10msec_DELAY(EEPROM_24FC1026_use_I2C_module);                         //Send Stop
    
    return data;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 WRITE TEXT***  ///////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void EEPROM_24FC1026_WRITE_TEXT(unsigned char block,unsigned char internal_address,unsigned char *data)
{
    unsigned char address;
    unsigned long place;
    
    address=EEPROM_24FC1026_ADDRESS | block;                                            //Add the eeprom address with selected block
    
    PIC32MZ2048EFM100_I2C_START(EEPROM_24FC1026_use_I2C_module);                        //send Start
    PIC32MZ2048EFM100_I2C_ADDRESS(EEPROM_24FC1026_use_I2C_module,address,I2C_WRITE);    //Send slave address - write operation
    PIC32MZ2048EFM100_I2C_WRITE(EEPROM_24FC1026_use_I2C_module,internal_address>>8);    //Send address high
    PIC32MZ2048EFM100_I2C_WRITE(EEPROM_24FC1026_use_I2C_module,internal_address);       //Send address low

	for(place=0;data[place]!='\0';place++)
	{
		PIC32MZ2048EFM100_I2C_WRITE(EEPROM_24FC1026_use_I2C_module,data[place]);
	}

    PIC32MZ2048EFM100_I2C_STOP_with_10msec_DELAY(EEPROM_24FC1026_use_I2C_module);                         //Send Stop
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ TEXT***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void EEPROM_24FC1026_READ_TEXT(unsigned char block,unsigned char internal_address,unsigned char size)
{
    unsigned char address;
    unsigned long place;
    
    address=EEPROM_24FC1026_ADDRESS | block;                                            //Add the eeprom address with selected block
        
    PIC32MZ2048EFM100_I2C_START(EEPROM_24FC1026_use_I2C_module);                                                      //send Start
    PIC32MZ2048EFM100_I2C_ADDRESS(EEPROM_24FC1026_use_I2C_module,address,I2C_WRITE);                            //Send slave address - write operation
    PIC32MZ2048EFM100_I2C_WRITE(EEPROM_24FC1026_use_I2C_module,internal_address>>8);                                   //Send address high
    PIC32MZ2048EFM100_I2C_WRITE(EEPROM_24FC1026_use_I2C_module,internal_address);                                      //Send address low
    PIC32MZ2048EFM100_I2C_RESTART(EEPROM_24FC1026_use_I2C_module);                                                    //send Restart
    PIC32MZ2048EFM100_I2C_ADDRESS(EEPROM_24FC1026_use_I2C_module,address,I2C_READ);                             //Send slave address - read operation

    address=size-1;
    for(place=0;place<size && place<EEPROM_24FC1026_PAGE_LIMIT;place++)
    {
        if(place==address)  //The last byte
        {
            eeprom_24fc1026_data[place]=PIC32MZ2048EFM100_I2C_READ(EEPROM_24FC1026_use_I2C_module,I2C_NACK);           //Stop          
        }
        else
        {
            eeprom_24fc1026_data[place]=PIC32MZ2048EFM100_I2C_READ(EEPROM_24FC1026_use_I2C_module,I2C_ACK);            //Continue
        }
    }

    eeprom_24fc1026_data[place]='\0';

    PIC32MZ2048EFM100_I2C_STOP_with_10msec_DELAY(EEPROM_24FC1026_use_I2C_module);                                                       //Send Stop
}