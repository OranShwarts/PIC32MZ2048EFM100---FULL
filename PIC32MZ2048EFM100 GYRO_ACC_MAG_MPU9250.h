//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                        PIC32MZ2048EFM100 - 9-AXIS SENSOR MPU9250 (I2C)                                   //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * Used SPEED: 400Khz
 * 
 * MPU9250 SENSOR USAGES:
 * GYROSCOPE - find if there is a MOVEMENT on axis x/y/z and to which side (right/left).
 * ACCELEROMETER - find the GRAVITY ('g'-newton) of the movement on axis x/y/z.
 * With gyroscope and accelerometer we can detect PITCH and ROLL (angel).
 * MPU9250 consist a MAGNETOMER  in it (AK8963):
 * Detect the NORTH (as compass) so used for YAW.
 * The MAGNETOMER has HARD-IRON and SOFT-IRON bias, to correct the magnetomer's data, to get the right angel.
 * 
 * Delay between reads for gyroscope and accelerometer: 1/200Hz= 5msec
 * Delay between reads for magnetomer: 1/100Hz= 10msec
 */

#include <stdlib.h>
#include <math.h> 
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*******************************************************************************************************/
#define MPU9250_SENSOR_use_I2C_module     I2C_ID_1          //Change the I2C used with this device
/*******************************************************************************************************/     
#define MPU9250_SENSOR_ADDRESS            0b11010000        //The 'slave' address for MPU9250 (PIN AD0='0')
/////////////////
/*MPU9250 USEFUL REGISTERS*/
//CONFIGURATION
#define MPU9250_SENSOR_register_SMPLRT_DIV          25
#define MPU9250_SENSOR_register_CONFIG              26
#define MPU9250_SENSOR_register_GYRO_CONFIG         27
#define MPU9250_SENSOR_register_ACCEL_CONFIG        28
#define MPU9250_SENSOR_register_ACCEL_CONFIG_2      29
#define MPU9250_SENSOR_register_INT_PIN_CFG         55
#define MPU9250_SENSOR_register_USER_CTRL           106
#define MPU9250_SENSOR_register_PWR_MGMT_1          107
#define MPU9250_SENSOR_register_WHO_AM_I            117
//GYROSCOPE AND ACCELEROMETER SENSOR DATA (X,Y,Z)
#define MPU9250_SENSOR_register_GYRO_XOUT_H         67
#define MPU9250_SENSOR_register_GYRO_XOUT_L         68
#define MPU9250_SENSOR_register_GYRO_YOUT_H         69
#define MPU9250_SENSOR_register_GYRO_YOUT_L         70
#define MPU9250_SENSOR_register_GYRO_ZOUT_H         71
#define MPU9250_SENSOR_register_GYRO_ZOUT_L         72
#define MPU9250_SENSOR_register_ACCEL_XOUT_H        59
#define MPU9250_SENSOR_register_ACCEL_XOUT_L        60
#define MPU9250_SENSOR_register_ACCEL_YOUT_H        61
#define MPU9250_SENSOR_register_ACCEL_YOUT_L        62
#define MPU9250_SENSOR_register_ACCEL_ZOUT_H        63
#define MPU9250_SENSOR_register_ACCEL_ZOUT_L        64
//TEMPRATURE SENSOR DATA
#define MPU9250_SENSOR_register_TEMP_OUT_H          65
#define MPU9250_SENSOR_register_TEMP_OUT_L          66
//////////////////////////////////////////////////////
#define MPU9250_SENSOR_gyro_set_250dps              0x00    //Used
#define MPU9250_SENSOR_gyro_set_500dps              0x08    //Unsed
#define MPU9250_SENSOR_gyro_set_1000dps             0x10    //Unsed
#define MPU9250_SENSOR_gyro_set_2000dps             0x18    //Unsed
//////////////////////////////////////////////////////
#define MPU9250_SENSOR_acc_set_2g                   0x00    //Used
#define MPU9250_SENSOR_acc_set_4g                   0x08    //Unsed
#define MPU9250_SENSOR_acc_set_8g                   0x10    //Unsed
#define MPU9250_SENSOR_acc_set_16g                  0x18    //Unsed
//////////////////////////////////////////////////////
#define AK8963_SENSOR_ADDRESS            0b00011000        //The 'slave' address for AK8963
/////////////////
/*AK8963 USEFUL REGISTERS*/
//CONFIGURATION
#define AK8963_SENSOR_register_WIA                  0
#define AK8963_SENSOR_register_ST2                  9
#define AK8963_SENSOR_register_CNTL                 10
//MAGNETOMETER SENSOR DATA (X,Y,Z)
#define AK8963_SENSOR_register_HXL                  3
#define AK8963_SENSOR_register_HXH                  4
#define AK8963_SENSOR_register_HYL                  5
#define AK8963_SENSOR_register_HYH                  6
#define AK8963_SENSOR_register_HZL                  7
#define AK8963_SENSOR_register_HZH                  8
//MAGNETOMETER CALIBRATION (X,Y,Z)
#define AK8963_SENSOR_register_ASAX                 16
#define AK8963_SENSOR_register_ASAY                 17
#define AK8963_SENSOR_register_ASAZ                 18
//////////////////////////////////////////////////////
#define MPU9250_mode_PITCH                          1
#define MPU9250_mode_ROLL                           2
//////////////////////////////////////////////////////
float mpu9250_temprature=0;
//////////////////////////////////////////////////////
signed int mpu9250_gyroscope_x=0;
signed int mpu9250_gyroscope_y=0;
signed int mpu9250_gyroscope_z=0;
//For gyroscope calibrating:
signed int mpu9250_gyroscope_x_min=0;
signed int mpu9250_gyroscope_x_max=0;
signed int mpu9250_gyroscope_y_min=0;
signed int mpu9250_gyroscope_y_max=0;
signed int mpu9250_gyroscope_z_min=0;
signed int mpu9250_gyroscope_z_max=0;
//For gyroscope modes of operating:
#define MPU9250_GYROSCOPE_MODE_normal                   0
#define MPU9250_GYROSCOPE_MODE_very_high_sensitivity    1
#define MPU9250_GYROSCOPE_MODE_high_sensitivity         2
#define MPU9250_GYROSCOPE_MODE_medium_sensitivity       3
#define MPU9250_GYROSCOPE_MODE_low_sensitivity          4
#define MPU9250_GYROSCOPE_MODE_very_low_sensitivity     5
//////////////////////////////////////////////////////
float mpu9250_accelerometer_bias_x=0;
float mpu9250_accelerometer_bias_y=0;
float mpu9250_accelerometer_bias_z=0;
float mpu9250_accelerometer_bias_pitch=0;
float mpu9250_accelerometer_bias_roll=0;
//////////////////////////////////////////////////////
//Internal EEPROM calibration in the AK8963:
float ak8963_ASAX;
float ak8963_ASAY;
float ak8963_ASAZ;
//HARD-IRON bias:
float ak8963_hard_iron_bias_x=0;
float ak8963_hard_iron_bias_y=0;
float ak8963_hard_iron_bias_z=0;
//SOFT-IRON bias:
float ak8963_soft_iron_bias_x=0;
float ak8963_soft_iron_bias_y=0;
float ak8963_soft_iron_bias_z=0;
//EAST direction bias:
float ak8963_east_direction_bias=0;
//Magnetomer variables:
float ak8963_resolution=(10.0 * 4219.0) / 32760.0;//milliGauss
float ak8963_radians=3.14159265 / 180.0;
//4 modes for 'float AK8963_SENSOR_READ_MAGNETOMETER_as_COMPASS' function:
#define AK8963_calibrating_EAST         1
#define AK8963_NORMAL                   2
//////////////
#define AK8963_read_PITCH_and_ROLL      1
#define AK8963_dont_read_PITCH_and_ROLL 2
//////////////////////////////////////////////////////
/*Pushbotton*/
#define AK8963_EAST_FOUND     RTCC_SW_WATCH_SET //For EAST direction bias (when found)
//////////////////////////////////////////////////////
float mpu9250_PITCH;
float mpu9250_ROLL;
float mpu9250_YAW;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MPU9250_SENSOR_WRITE_BYTE(unsigned char internal_address,unsigned char data);
unsigned char MPU9250_SENSOR_READ_BYTE(unsigned char internal_address);
///////////////////////////////////internal_address,unsigned char data)
void AK8963_SENSOR_WRITE_BYTE(unsigned char internal_address,unsigned char data);
unsigned char AK8963_SENSOR_READ_BYTE(unsigned char internal_address);
///////////////////////////////////Initial functions:
void MPU9250_SENSOR_INITIAL(void);
void MPU9250_CALIBRATION_ACCELEROMETER(void);
void AK8963_CALIBRATION_MAGNETOMETER(void);
void MPU9250_CALIBRATION_GYROSCOPE(void);
///////////////////////////////////Don't use (this functions use in other functions below)
signed int MPU9250_SENSOR_READ_GYROSCOPE(unsigned char register_H,unsigned char register_L);
signed int MPU9250_SENSOR_READ_ACCELEROMETER(unsigned char register_H,unsigned char register_L);
signed int AK8963_SENSOR_READ_MAGNETOMER(unsigned char register_H,unsigned char register_L);
///////////////////////////////////Use this functions:
void MPU9250_SENSOR_READ_TEMPRATURE(void);
void MPU9250_SENSOR_READ_GYROSCOPE_MOVEMENTS(unsigned char mode);                     //Detect movements to up/down, right/left or if not moving
float MPU9250_SENSOR_READ_DEGREE(unsigned char mode);                   //PITCH or ROLL
float AK8963_SENSOR_READ_MAGNETOMETER_as_COMPASS(unsigned char calibrating,unsigned char mode);   //YAW or COMPASS
void MPU9250_SENSOR_READ_9_AXIS(void);                                  //PITCH+ROLL+YAW
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 WRITE BYTE***  ///////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MPU9250_SENSOR_WRITE_BYTE(unsigned char internal_address,unsigned char data)
{    
    PIC32MZ2048EFM100_I2C_START(MPU9250_SENSOR_use_I2C_module);                        //send Start
    PIC32MZ2048EFM100_I2C_ADDRESS(MPU9250_SENSOR_use_I2C_module,MPU9250_SENSOR_ADDRESS,I2C_WRITE);    //Send slave address - write operation
    PIC32MZ2048EFM100_I2C_WRITE(MPU9250_SENSOR_use_I2C_module,internal_address);    //Send address (register)
    PIC32MZ2048EFM100_I2C_WRITE(MPU9250_SENSOR_use_I2C_module,data);
    PIC32MZ2048EFM100_I2C_STOP_with_10msec_DELAY(MPU9250_SENSOR_use_I2C_module);                         //Send Stop
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char MPU9250_SENSOR_READ_BYTE(unsigned char internal_address)
{
    unsigned char data;
        
    PIC32MZ2048EFM100_I2C_START(MPU9250_SENSOR_use_I2C_module);                        //send Start
    PIC32MZ2048EFM100_I2C_ADDRESS(MPU9250_SENSOR_use_I2C_module,MPU9250_SENSOR_ADDRESS,I2C_WRITE);    //Send slave address - write operation
    PIC32MZ2048EFM100_I2C_WRITE(MPU9250_SENSOR_use_I2C_module,internal_address);    //Send address (register)
    PIC32MZ2048EFM100_I2C_RESTART(MPU9250_SENSOR_use_I2C_module);                      //send Restart
    PIC32MZ2048EFM100_I2C_ADDRESS(MPU9250_SENSOR_use_I2C_module,MPU9250_SENSOR_ADDRESS,I2C_READ);     //Send slave address - read operation
    data=PIC32MZ2048EFM100_I2C_READ(MPU9250_SENSOR_use_I2C_module,I2C_NACK);           //NACK-stop
    PIC32MZ2048EFM100_I2C_STOP_with_10msec_DELAY(MPU9250_SENSOR_use_I2C_module);                         //Send Stop
    
    return data;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 WRITE BYTE***  ///////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void AK8963_SENSOR_WRITE_BYTE(unsigned char internal_address,unsigned char data)
{
    PIC32MZ2048EFM100_I2C_START(MPU9250_SENSOR_use_I2C_module);                        //send Start
    PIC32MZ2048EFM100_I2C_ADDRESS(MPU9250_SENSOR_use_I2C_module,AK8963_SENSOR_ADDRESS,I2C_WRITE);    //Send slave address - write operation
    PIC32MZ2048EFM100_I2C_WRITE(MPU9250_SENSOR_use_I2C_module,internal_address);    //Send address (register)
    PIC32MZ2048EFM100_I2C_WRITE(MPU9250_SENSOR_use_I2C_module,data);
    PIC32MZ2048EFM100_I2C_STOP_with_10msec_DELAY(MPU9250_SENSOR_use_I2C_module);                         //Send Stop    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char AK8963_SENSOR_READ_BYTE(unsigned char internal_address)
{
    unsigned char data;
        
    PIC32MZ2048EFM100_I2C_START(MPU9250_SENSOR_use_I2C_module);                        //send Start
    PIC32MZ2048EFM100_I2C_ADDRESS(MPU9250_SENSOR_use_I2C_module,AK8963_SENSOR_ADDRESS,I2C_WRITE);    //Send slave address - write operation
    PIC32MZ2048EFM100_I2C_WRITE(MPU9250_SENSOR_use_I2C_module,internal_address);    //Send address (register)
    PIC32MZ2048EFM100_I2C_RESTART(MPU9250_SENSOR_use_I2C_module);                      //send Restart
    PIC32MZ2048EFM100_I2C_ADDRESS(MPU9250_SENSOR_use_I2C_module,AK8963_SENSOR_ADDRESS,I2C_READ);     //Send slave address - read operation
    data=PIC32MZ2048EFM100_I2C_READ(MPU9250_SENSOR_use_I2C_module,I2C_NACK);           //NACK-stop
    PIC32MZ2048EFM100_I2C_STOP_with_10msec_DELAY(MPU9250_SENSOR_use_I2C_module);                         //Send Stop
    
    return data;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MPU9250_SENSOR_INITIAL(void)
{
    unsigned char data;
     
    /*Test communication - define the device version*/
    data=MPU9250_SENSOR_READ_BYTE(MPU9250_SENSOR_register_WHO_AM_I);
    //IMPORTANT: MPU9250 and MPU9255 are equals in the registers and bits!
    switch(data)
    {
        case 0x71:  printf("\rMPU9250 installed (WHO_AM_I=%x)",data);   break;
        case 0x73:  printf("\rMPU9255 installed (WHO_AM_I=%x)",data);   break; 
        default:    printf("\rUnknown device (WHO_AM_I=%x)",data);
    }
    
    if(data==0x71 || data==0x73)
    {
        printf("\rInitial the sensor...");
        MPU9250_SENSOR_WRITE_BYTE(MPU9250_SENSOR_register_PWR_MGMT_1,0x00); //Reset the register and wake-up if was a sleep
        PIC32MZ2048EFM100_delay_mSECONDS(100);        
        MPU9250_SENSOR_WRITE_BYTE(MPU9250_SENSOR_register_PWR_MGMT_1,0x80); //Reset the internal registers and restores the default settings 
        PIC32MZ2048EFM100_delay_mSECONDS(100);            
        MPU9250_SENSOR_WRITE_BYTE(MPU9250_SENSOR_register_PWR_MGMT_1,0x01); //Set clock source to be PLL with x-axis gyroscope reference

        MPU9250_SENSOR_WRITE_BYTE(MPU9250_SENSOR_register_USER_CTRL,0x00);  //Disable I2C master (pins ES_DA and ES_SCL are logically driven by pins SDA and SCL)
        MPU9250_SENSOR_WRITE_BYTE(MPU9250_SENSOR_register_INT_PIN_CFG,0x02);    //Enable 'bypass mode'
        
        /*Set the 'motion processing algorithm' to 200Hz - to provide accurate results with low latency*/
        MPU9250_SENSOR_WRITE_BYTE(MPU9250_SENSOR_register_CONFIG,0x03); //DLPF_CFG='011' - set the sample rate for gyro (Fs) to 1Khz  
        MPU9250_SENSOR_WRITE_BYTE(MPU9250_SENSOR_register_SMPLRT_DIV,0x04); //Sample rate= gyro sample rate (Fs)/(1+SMPLRT_DIV) = 1KHz/(1+4)=200Hz 
        MPU9250_SENSOR_WRITE_BYTE(MPU9250_SENSOR_register_GYRO_CONFIG,MPU9250_SENSOR_gyro_set_250dps);    //Set the scale 
                                                                                    //Fchoice_b='00' so on table on page 13 (table after the CONFIG register),
                                                                                    //FCHOICE='11' -> Fs=1KHz
        MPU9250_SENSOR_WRITE_BYTE(MPU9250_SENSOR_register_ACCEL_CONFIG,MPU9250_SENSOR_acc_set_2g);    //Set the scale 
        MPU9250_SENSOR_WRITE_BYTE(MPU9250_SENSOR_register_ACCEL_CONFIG_2,0x03); //accel_fchoice_b='0' so on table on page 15 (table after the ACC CONFIG 2 register),
                                                                                //ACCEL_FCHOICE='1' -> output rate=1KHz
        /*
         * The accelerometer, gyro, and thermometer are set to 1 kHz sample rates, 
         * but all these rates are further reduced by a factor of 5 to 200 Hz because of the SMPLRT_DIV setting
         */
        
        /*Config AK8963 in MPU9250*/
        /*Test communication - define the device version*/        
        data=AK8963_SENSOR_READ_BYTE(AK8963_SENSOR_register_WIA);
        if(data==0x48)
        {
            printf("\rAK8963 installed (WHO_AM_I=%x)",data);            
            
            /*Read the magnetomer calibration*/
            AK8963_SENSOR_WRITE_BYTE(AK8963_SENSOR_register_CNTL,0x1f); //Set BIT='1' - 16-bit output, MODE[3:0]='1111' - FUSE ROM
            data=AK8963_SENSOR_READ_BYTE(AK8963_SENSOR_register_ASAX);
            ak8963_ASAX=((float) data - 128.0)/256.0 + 1.0;
            data=AK8963_SENSOR_READ_BYTE(AK8963_SENSOR_register_ASAY);
            ak8963_ASAY=((float) data - 128.0)/256.0 + 1.0;           
            data=AK8963_SENSOR_READ_BYTE(AK8963_SENSOR_register_ASAZ);
            ak8963_ASAZ=((float) data - 128.0)/256.0 + 1.0;  
            printf("\rmag fuse rom: x=%d   y=%d   z=%d",ak8963_ASAX,ak8963_ASAY,ak8963_ASAZ);             
            
            AK8963_SENSOR_WRITE_BYTE(AK8963_SENSOR_register_CNTL,0x16); //Set BIT='1' - 16-bit output, MODE[3:0]='0110' - Continuous measurement mode 2 (100Hz)
            
            printf("\rComplete");

            ////////////////////////////////////////////////////////////////////////            
            /*Read the ACCELEROMETER 3 calibrations from the EEPROM 24FC1026*/   
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_acc_cal_x_start_address,5);  
            mpu9250_accelerometer_bias_x=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float   
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_acc_cal_y_start_address,5);
            mpu9250_accelerometer_bias_y=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float    
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_acc_cal_z_start_address,5);
            mpu9250_accelerometer_bias_z=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float
            
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_acc_cal_pitch_start_address,5);  
            mpu9250_accelerometer_bias_pitch=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float   
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_acc_cal_roll_start_address,5);
            mpu9250_accelerometer_bias_roll=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float              
            
            printf("\rACCELEROMETER (MPU9250):");             
            printf("\rBias for axis: x=%4.2f,y=%4.2f,z=%4.2f",mpu9250_accelerometer_bias_x,mpu9250_accelerometer_bias_y,mpu9250_accelerometer_bias_z);
            printf("\rBias for degree=0: pitch=%4.2f,roll=%4.2f",mpu9250_accelerometer_bias_pitch,mpu9250_accelerometer_bias_roll);

            /*Read 3 MAGNETOMER HARD IRON bias from the EEPROM 24FC1026*/   
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_hard_iron_x_start_address,7);  
            ak8963_hard_iron_bias_x=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float   
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_hard_iron_y_start_address,7);
            ak8963_hard_iron_bias_y=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float    
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_hard_iron_z_start_address,7);
            ak8963_hard_iron_bias_z=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float
            
            /*Read 3 MAGNETOMER SOFT IRON bias from the EEPROM 24FC1026*/   
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_soft_iron_x_start_address,7);  
            ak8963_soft_iron_bias_x=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float   
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_soft_iron_y_start_address,7);
            ak8963_soft_iron_bias_y=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float    
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_soft_iron_z_start_address,7);
            ak8963_soft_iron_bias_z=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float
 
            /*Read EAST direction bias from the EEPROM 24FC1026*/   
            EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_east_bias_start_address,6);  
            ak8963_east_direction_bias=strtof(eeprom_24fc1026_data,NULL);    //Convert string to float 
            
            printf("\rMAGNETOMER (AK8963):"); 
            printf("\rHARD IRON: x=%4.2f,y=%4.2f,z=%4.2f",ak8963_hard_iron_bias_x,ak8963_hard_iron_bias_y,ak8963_hard_iron_bias_z);
            printf("\rSOFT IRON: x=%4.2f,y=%4.2f,z=%4.2f",ak8963_soft_iron_bias_x,ak8963_soft_iron_bias_y,ak8963_soft_iron_bias_z);
            printf("\rEAST direction=%4.2f",ak8963_east_direction_bias); 
            
            /*Read the 6 values (min and max) for GYROSCOPE*/
            //X:
            mpu9250_gyroscope_x_min=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_x_min_start_address+1);                             //High byte            
            mpu9250_gyroscope_x_min=mpu9250_gyroscope_x_min << 8;
            mpu9250_gyroscope_x_min=mpu9250_gyroscope_x_min + (EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_x_min_start_address));   //Low byte   
            mpu9250_gyroscope_x_min=READ_NUMBER_AS_POSIVE_OR_NEGETIVE(mpu9250_gyroscope_x_min);
            mpu9250_gyroscope_x_max=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_x_max_start_address+1);                             //High byte            
            mpu9250_gyroscope_x_max=mpu9250_gyroscope_x_max << 8;
            mpu9250_gyroscope_x_max=mpu9250_gyroscope_x_max + (EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_x_max_start_address));   //Low byte 
            mpu9250_gyroscope_x_max=READ_NUMBER_AS_POSIVE_OR_NEGETIVE(mpu9250_gyroscope_x_max);           
            //Y:
            mpu9250_gyroscope_y_min=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_y_min_start_address+1);                             //High byte            
            mpu9250_gyroscope_y_min=mpu9250_gyroscope_y_min << 8;
            mpu9250_gyroscope_y_min=mpu9250_gyroscope_y_min + (EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_y_min_start_address));   //Low byte   
            mpu9250_gyroscope_y_min=READ_NUMBER_AS_POSIVE_OR_NEGETIVE(mpu9250_gyroscope_y_min);           
            mpu9250_gyroscope_y_max=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_y_max_start_address+1);                             //High byte            
            mpu9250_gyroscope_y_max=mpu9250_gyroscope_y_max << 8;
            mpu9250_gyroscope_y_max=mpu9250_gyroscope_y_max + (EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_y_max_start_address));   //Low byte 
            mpu9250_gyroscope_y_max=READ_NUMBER_AS_POSIVE_OR_NEGETIVE(mpu9250_gyroscope_y_max);             
            //Z:
            mpu9250_gyroscope_z_min=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_z_min_start_address+1);                             //High byte            
            mpu9250_gyroscope_z_min=mpu9250_gyroscope_z_min << 8;
            mpu9250_gyroscope_z_min=mpu9250_gyroscope_z_min + (EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_z_min_start_address));   //Low byte   
            mpu9250_gyroscope_z_min=READ_NUMBER_AS_POSIVE_OR_NEGETIVE(mpu9250_gyroscope_z_min);            
            mpu9250_gyroscope_z_max=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_z_max_start_address+1);                             //High byte            
            mpu9250_gyroscope_z_max=mpu9250_gyroscope_z_max << 8;
            mpu9250_gyroscope_z_max=mpu9250_gyroscope_z_max + (EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_z_max_start_address));   //Low byte            
            mpu9250_gyroscope_z_max=READ_NUMBER_AS_POSIVE_OR_NEGETIVE(mpu9250_gyroscope_z_max);
            
            printf("\rGYROSCOPE (MPU9250):");                
            printf("\rx_min=%d   x_max=%d",mpu9250_gyroscope_x_min,mpu9250_gyroscope_x_max);
            printf("\ry_min=%d   y_max=%d",mpu9250_gyroscope_y_min,mpu9250_gyroscope_y_max);
            printf("\rz_min=%d   z_max=%d",mpu9250_gyroscope_z_min,mpu9250_gyroscope_z_max); 
            
            printf("\rMPU9250 and AK8963 Complete");
        }     
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MPU9250_CALIBRATION_ACCELEROMETER(void)
{
    unsigned char key;
    signed int x,y,z;
    signed long avg_x=0,avg_y=0,avg_z=0;
    float sum_x=0,sum_y=0,keep;

    printf("\rCalibrating the MPU9250 ACCELEROMETER, put the PC on a flat surface (degree=0), press 'S to start");
    do
    { 
        key=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);   
    }   
    while(key!='S');
   
    /*100 measures to get the average on 0 degree for X, Y and Z*/
    printf("\rBias for axis X, Y and Z: processing...");    
    for(key=0;key<100;key++) 
    {
        x=MPU9250_SENSOR_READ_ACCELEROMETER(MPU9250_SENSOR_register_ACCEL_XOUT_H,MPU9250_SENSOR_register_ACCEL_XOUT_L);
        y=MPU9250_SENSOR_READ_ACCELEROMETER(MPU9250_SENSOR_register_ACCEL_YOUT_H,MPU9250_SENSOR_register_ACCEL_YOUT_L);        
        z=MPU9250_SENSOR_READ_ACCELEROMETER(MPU9250_SENSOR_register_ACCEL_ZOUT_H,MPU9250_SENSOR_register_ACCEL_ZOUT_L);
        avg_x=avg_x + x;
        avg_y=avg_y + y; 
        avg_z=avg_z + z;        
        PIC32MZ2048EFM100_delay_mSECONDS(10); 
        
        switch(key)
        {
            case 24:    printf(" 25%...");      break;
            case 49:    printf(" 50%...");      break;
            case 74:    printf(" 75%...");      break;
            case 99:    printf(" 100%...done"); break;            
        }
    }
    
    /*Do the average*/
    avg_x=avg_x / 100;   
    avg_y=avg_y / 100;   
    avg_z=avg_z / 100;
    
    /*Divide by LSB from the datasheet of MPU9250*/
    mpu9250_accelerometer_bias_x=(float) avg_x / 16384.0;    //Devide the data by LSB (16384.0 for 2g)       
    mpu9250_accelerometer_bias_y=(float) avg_y / 16384.0;    //Devide the data by LSB (16384.0 for 2g)     
    mpu9250_accelerometer_bias_z=(float) avg_z / 16384.0;    //Devide the data by LSB (16384.0 for 2g) 
    
    /*
     * The default values when flut (0 degree) are: X=0, Y=0 Z=1, the distance from this values is the bias.
     * Example: if we read X=-0.02 it's mean that we need to add 0.02 to make it '0', so 0.02 is the bias.
     */
    mpu9250_accelerometer_bias_x=0.0 - mpu9250_accelerometer_bias_x; 
    mpu9250_accelerometer_bias_y=0.0 - mpu9250_accelerometer_bias_y;
    mpu9250_accelerometer_bias_z=1.0 - mpu9250_accelerometer_bias_z;    

    printf("\rAccelerometer bias for axis x = %4.2f",mpu9250_accelerometer_bias_x);
    printf("\rAccelerometer bias for axis y = %4.2f",mpu9250_accelerometer_bias_y); 
    printf("\rAccelerometer bias for axis z = %4.2f",mpu9250_accelerometer_bias_z);    
    
    ////////////////////////////////////////////////////////
    
    /*Calculate the bias for degree 0 for X (pitch) and Y (roll)*/
    printf("\rBias for pitch and roll: processing...");     
    for(key=0;key<100;key++) 
    {
        /*For PITCH*/
        x=MPU9250_SENSOR_READ_ACCELEROMETER(MPU9250_SENSOR_register_ACCEL_XOUT_H,MPU9250_SENSOR_register_ACCEL_XOUT_L);       
        keep=(float) x / 16384.0;    //Devide the data by LSB (16384.0 for 2g)
        keep=(keep + mpu9250_accelerometer_bias_x) * 90.0;
        sum_x=sum_x + keep;
        
        /*For ROLL*/
        y=MPU9250_SENSOR_READ_ACCELEROMETER(MPU9250_SENSOR_register_ACCEL_YOUT_H,MPU9250_SENSOR_register_ACCEL_YOUT_L);       
        keep=(float) y / 16384.0;    //Devide the data by LSB (16384.0 for 2g)
        keep=(keep + mpu9250_accelerometer_bias_y) * 90.0;
        sum_y=sum_y + keep;
        
        PIC32MZ2048EFM100_delay_mSECONDS(10);
        
        switch(key)
        {
            case 24:    printf(" 25%...");      break;
            case 49:    printf(" 50%...");      break;
            case 74:    printf(" 75%...");      break;
            case 99:    printf(" 100%...done"); break;            
        }        
    } 
    
    mpu9250_accelerometer_bias_pitch=sum_x/100.0;
    mpu9250_accelerometer_bias_roll=sum_y/100.0;    
    printf("\rAccelerometer bias for degree=0 for pitch= %4.2f",mpu9250_accelerometer_bias_pitch);
    printf("\rAccelerometer bias for degree=0 for roll = %4.2f",mpu9250_accelerometer_bias_roll); 
    
    ////////////////////////////////////////////////////////   
    /*Save the 3 calibrations for axis X, Y and Z in the EEPROM 24FC1026*/
    CONVERT_FLOAT_TO_STRING(mpu9250_accelerometer_bias_x,1,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_acc_cal_x_start_address,convert_float_to_string_buffer);
    CONVERT_FLOAT_TO_STRING(mpu9250_accelerometer_bias_y,1,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_acc_cal_y_start_address,convert_float_to_string_buffer);
    CONVERT_FLOAT_TO_STRING(mpu9250_accelerometer_bias_z,1,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_acc_cal_z_start_address,convert_float_to_string_buffer);
    
    /*Save the calibrations for PITCH and ROLL in the EEPROM 24FC1026*/
    CONVERT_FLOAT_TO_STRING(mpu9250_accelerometer_bias_pitch,1,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_acc_cal_pitch_start_address,convert_float_to_string_buffer);
    CONVERT_FLOAT_TO_STRING(mpu9250_accelerometer_bias_roll,1,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_acc_cal_roll_start_address,convert_float_to_string_buffer);
    
    printf("\rSAVE DONE-complete");     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void AK8963_CALIBRATION_MAGNETOMETER(void)
{
    unsigned char round,key;
    signed int x,y;
    signed int xmin,xmax; 
    signed int ymin,ymax;    
    signed long avg_x,avg_y;
    float soft_iron_average,east_sum=0;

    for(round=0;round<2;round++)
    {
        switch(round)
        {
            case 0: printf("\rPoint the sensor to random point (defined as degree=0), press 'S to start");  break;
            case 1: printf("\rPoint the sensor to 180 degree from the start point, press 'S to start");      break;         
        }

        do
        { 
            key=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);   
        }   
        while(key!='S'); 
    
        /*100 measures to get the average on 0 degree for X and Y*/
        avg_x=0;
        avg_y=0;
        printf("\rProcessing...");    
        for(key=0;key<100;key++) 
        {
            x=AK8963_SENSOR_READ_MAGNETOMER(AK8963_SENSOR_register_HXH,AK8963_SENSOR_register_HXL);
            y=AK8963_SENSOR_READ_MAGNETOMER(AK8963_SENSOR_register_HYH,AK8963_SENSOR_register_HYL);        
            avg_x=avg_x + x;
            avg_y=avg_y + y;      
            PIC32MZ2048EFM100_delay_mSECONDS(30); 
        
            switch(key)
            {
                case 24:    printf(" 25%...");      break;
                case 49:    printf(" 50%...");      break;
                case 74:    printf(" 75%...");      break;
                case 99:    printf(" 100%...done"); break;            
            }
        } 
    
        switch(round)   /*Do the average*/
        {
            case 0: xmin=avg_x / 100;   ymin=avg_y / 100;    break;
            case 1: xmax=avg_x / 100;   ymax=avg_y / 100;   break;         
        }
    }

    printf("\rxmin=%d   xmax=%d",xmin,xmax);
    printf("\rymin=%d   ymax=%d",ymin,ymax);
        
    //Calculate HARD-IRON bias for X and Y:       
    ak8963_hard_iron_bias_x=(xmin+xmax)/2;
    ak8963_hard_iron_bias_y=(ymin+ymax)/2;  
    //Calculate SOFT-IRON bias for X and Y:       
    ak8963_soft_iron_bias_x=(xmax-xmin)/2;
    ak8963_soft_iron_bias_y=(ymax-ymin)/2; 

    /////////////////////////////////////////////////////
    /*We use the variables of 'X' for 'Z' to save ram space!*/

    for(round=0;round<2;round++)
    {
        switch(round)
        {
            case 0: printf("\rPut the sensor on flut surface (defined as degree=0), press 'S to start");            break;
            case 1: printf("\rRotate the sensor to left to 180 degree from the start point, press 'S to start");     break;          
        }

        do
        { 
            key=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);   
        }   
        while(key!='S'); 
    
        /*100 measures to get the average on 0 degree for Z*/
        avg_x=0;
        printf("\rProcessing...");    
        for(key=0;key<100;key++) 
        {
            x=AK8963_SENSOR_READ_MAGNETOMER(AK8963_SENSOR_register_HZH,AK8963_SENSOR_register_HZL);       
            avg_x=avg_x + x;    
            PIC32MZ2048EFM100_delay_mSECONDS(30); 
        
            switch(key)
            {
                case 24:    printf(" 25%...");      break;
                case 49:    printf(" 50%...");      break;
                case 74:    printf(" 75%...");      break;
                case 99:    printf(" 100%...done"); break;            
            }
        } 
    
        switch(round)   /*Do the average*/
        {
            case 0: xmin=avg_x / 100;   break;
            case 1: xmax=avg_x / 100;   break;          
        }
    } 
    
    printf("\rzmin=%d   zmax=%d",xmin,xmax);
        
    //Calculate HARD-IRON bias for Z:             
    ak8963_hard_iron_bias_z=(xmin+xmax)/2;
    //Calculate SOFT-IRON bias for Z:       
    ak8963_soft_iron_bias_z=(xmax-xmin)/2;

    /*Calculate SOFT-IRON*/
    printf("\rSOFT IRON: x=%4.2f,y=%4.2f,z=%4.2f",ak8963_soft_iron_bias_x,ak8963_soft_iron_bias_y,ak8963_soft_iron_bias_z);         
    avg_x=ak8963_soft_iron_bias_x + ak8963_soft_iron_bias_y + ak8963_soft_iron_bias_z;
    soft_iron_average=(float)avg_x;
    soft_iron_average=soft_iron_average / 3.0;printf("\r%4.2f",soft_iron_average);        
    ak8963_soft_iron_bias_x=soft_iron_average / ak8963_soft_iron_bias_x;
    ak8963_soft_iron_bias_y=soft_iron_average / ak8963_soft_iron_bias_y;
    ak8963_soft_iron_bias_z=soft_iron_average / ak8963_soft_iron_bias_z;

    /////////////////////////////////////////////////////
    /*We use the variables of 'X' for 'Z' to save ram space!*/    
    printf("\rRotate the sensor to WEST direction (degree=270), than rotate to the right 180 degree (EAST), press PB to start"); 
    do
    { 
        mpu9250_YAW=AK8963_SENSOR_READ_MAGNETOMETER_as_COMPASS(AK8963_calibrating_EAST,AK8963_read_PITCH_and_ROLL);
        printf("\rYAW=%4.2f",mpu9250_YAW); 
        PIC32MZ2048EFM100_delay_mSECONDS(500);         
    }   
    while(AK8963_EAST_FOUND==0);
    
    /*100 measures to get the average on 0 degree for Z*/
    avg_x=0;
    printf("\rProcessing...");    
    for(key=0;key<100;key++) 
    {
        mpu9250_YAW=AK8963_SENSOR_READ_MAGNETOMETER_as_COMPASS(AK8963_calibrating_EAST,AK8963_read_PITCH_and_ROLL);       
        east_sum=east_sum + mpu9250_YAW;    
        PIC32MZ2048EFM100_delay_mSECONDS(30); 
        
        switch(key)
        {
            case 24:    printf(" 25%...");      break;
            case 49:    printf(" 50%...");      break;
            case 74:    printf(" 75%...");      break;
            case 99:    printf(" 100%...done"); break;            
        }
    }    
    ak8963_east_direction_bias=east_sum / 100.0;    //Average of EAST 
    
    /*Print all bias*/
    printf("\rHARD IRON: x=%4.2f,y=%4.2f,z=%4.2f",ak8963_hard_iron_bias_x,ak8963_hard_iron_bias_y,ak8963_hard_iron_bias_z);
    printf("\rSOFT IRON: x=%4.2f,y=%4.2f,z=%4.2f",ak8963_soft_iron_bias_x,ak8963_soft_iron_bias_y,ak8963_soft_iron_bias_z);
    printf("\rEAST direction=%4.2f",ak8963_east_direction_bias);
    
    //////////////////////////////////////////////////////// 
    /*Save the 3 HARD IRON bias in the EEPROM 24FC1026*/
    CONVERT_FLOAT_TO_STRING(ak8963_hard_iron_bias_x,3,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_hard_iron_x_start_address,convert_float_to_string_buffer);
    CONVERT_FLOAT_TO_STRING(ak8963_hard_iron_bias_y,3,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_hard_iron_y_start_address,convert_float_to_string_buffer);
    CONVERT_FLOAT_TO_STRING(ak8963_hard_iron_bias_z,3,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_hard_iron_z_start_address,convert_float_to_string_buffer);
    
    /*Save the 3 SOFT IRON bias in the EEPROM 24FC1026*/
    CONVERT_FLOAT_TO_STRING(ak8963_soft_iron_bias_x,3,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_soft_iron_x_start_address,convert_float_to_string_buffer);
    CONVERT_FLOAT_TO_STRING(ak8963_soft_iron_bias_y,3,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_soft_iron_y_start_address,convert_float_to_string_buffer);
    CONVERT_FLOAT_TO_STRING(ak8963_soft_iron_bias_z,3,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_soft_iron_z_start_address,convert_float_to_string_buffer);
    
    /*Save the EAST direction bias in the EEPROM 24FC1026*/
    CONVERT_FLOAT_TO_STRING(ak8963_east_direction_bias,2,2);
    EEPROM_24FC1026_WRITE_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_mag_east_bias_start_address,convert_float_to_string_buffer); 
    
    printf("\rSAVE DONE-complete");     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MPU9250_CALIBRATION_GYROSCOPE(void)
{
    unsigned char key;
    signed int x,y,z;

    printf("\rCalibrating the MPU9250 GYROSCOPE, put the PC on a flat surface (degree=0), press 'S to start"); 
    do
    { 
        key=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);   
    }   
    while(key!='S'); 
    
    /*Read GYRO data for the first round to compare*/
    mpu9250_gyroscope_x_min=MPU9250_SENSOR_READ_GYROSCOPE(MPU9250_SENSOR_register_GYRO_XOUT_H,MPU9250_SENSOR_register_GYRO_XOUT_L);
    mpu9250_gyroscope_x_max=mpu9250_gyroscope_x_min;
    mpu9250_gyroscope_y_min=MPU9250_SENSOR_READ_GYROSCOPE(MPU9250_SENSOR_register_GYRO_YOUT_H,MPU9250_SENSOR_register_GYRO_YOUT_L);
    mpu9250_gyroscope_y_max=mpu9250_gyroscope_y_min;    
    mpu9250_gyroscope_z_min=MPU9250_SENSOR_READ_GYROSCOPE(MPU9250_SENSOR_register_GYRO_ZOUT_H,MPU9250_SENSOR_register_GYRO_ZOUT_L);
    mpu9250_gyroscope_z_max=mpu9250_gyroscope_z_min;    
    
    /*100 measures to get min and max for X,Y and Z*/
    printf("\rProcessing...");    
    for(key=0;key<100;key++) 
    {
        x=MPU9250_SENSOR_READ_GYROSCOPE(MPU9250_SENSOR_register_GYRO_XOUT_H,MPU9250_SENSOR_register_GYRO_XOUT_L);
        if(x<mpu9250_gyroscope_x_min)
        {
            mpu9250_gyroscope_x_min=x;
        }
        else 
        {
            if(x>mpu9250_gyroscope_x_max)
            {
                mpu9250_gyroscope_x_max=x;
            }
        }
        
        y=MPU9250_SENSOR_READ_GYROSCOPE(MPU9250_SENSOR_register_GYRO_YOUT_H,MPU9250_SENSOR_register_GYRO_YOUT_L);
        if(y<mpu9250_gyroscope_y_min)
        {
            mpu9250_gyroscope_y_min=y;
        }
        else 
        {        
            if(y>mpu9250_gyroscope_y_max)
            {
                mpu9250_gyroscope_y_max=y;
            }
        }
        
        z=MPU9250_SENSOR_READ_GYROSCOPE(MPU9250_SENSOR_register_GYRO_ZOUT_H,MPU9250_SENSOR_register_GYRO_ZOUT_L);
        if(z<mpu9250_gyroscope_z_min)
        {
            mpu9250_gyroscope_z_min=z;
        }
        else 
        {        
            if(z>mpu9250_gyroscope_z_max)
            {
                mpu9250_gyroscope_z_max=z;
            }
        }
        
        PIC32MZ2048EFM100_delay_mSECONDS(30); 
        
        switch(key)
        {
            case 24:    printf(" 25%...");      break;
            case 49:    printf(" 50%...");      break;
            case 74:    printf(" 75%...");      break;
            case 99:    printf(" 100%...done"); break;            
        }
    } 
    
    mpu9250_gyroscope_x_min=mpu9250_gyroscope_x_min - 100;
    mpu9250_gyroscope_x_max=mpu9250_gyroscope_x_max + 100;
    mpu9250_gyroscope_y_min=mpu9250_gyroscope_y_min - 100;
    mpu9250_gyroscope_y_max=mpu9250_gyroscope_y_max + 100;
    mpu9250_gyroscope_z_min=mpu9250_gyroscope_z_min - 100;
    mpu9250_gyroscope_z_max=mpu9250_gyroscope_z_max + 100;
    
    printf("\rx_min=%d   x_max=%d",mpu9250_gyroscope_x_min,mpu9250_gyroscope_x_max);
    printf("\ry_min=%d   y_max=%d",mpu9250_gyroscope_y_min,mpu9250_gyroscope_y_max);
    printf("\rz_min=%d   z_max=%d",mpu9250_gyroscope_z_min,mpu9250_gyroscope_z_max); 
    
    //////////////////////////////////////////////////////// 
    /*Save the 6 values in the EEPROM 24FC1026*/
    //X:
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_x_min_start_address,mpu9250_gyroscope_x_min);          //Low byte 
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_x_min_start_address+1,(mpu9250_gyroscope_x_min>>8));   //High byte     
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_x_max_start_address,mpu9250_gyroscope_x_max);          //Low byte 
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_x_max_start_address+1,(mpu9250_gyroscope_x_max>>8));   //High byte 
    //Y:
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_y_min_start_address,mpu9250_gyroscope_y_min);          //Low byte 
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_y_min_start_address+1,(mpu9250_gyroscope_y_min>>8));   //High byte     
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_y_max_start_address,mpu9250_gyroscope_y_max);          //Low byte 
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_y_max_start_address+1,(mpu9250_gyroscope_y_max>>8));   //High byte 
    //Z:
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_z_min_start_address,mpu9250_gyroscope_z_min);          //Low byte 
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_z_min_start_address+1,(mpu9250_gyroscope_z_min>>8));   //High byte     
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_z_max_start_address,mpu9250_gyroscope_z_max);          //Low byte 
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_MPU9250_gyro_z_max_start_address+1,(mpu9250_gyroscope_z_max>>8));   //High byte 

    printf("\rSAVE DONE-complete");     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
signed int MPU9250_SENSOR_READ_GYROSCOPE(unsigned char register_H,unsigned char register_L)
{
    signed int data;
    
    /*Take the data from the sensor (2 bytes)*/
    data=MPU9250_SENSOR_READ_BYTE(register_H);
    data=(data<<8) + MPU9250_SENSOR_READ_BYTE(register_L);
    
    data=READ_NUMBER_AS_POSIVE_OR_NEGETIVE(data);

    return data;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
signed int MPU9250_SENSOR_READ_ACCELEROMETER(unsigned char register_H,unsigned char register_L)
{
    signed int data;
    
    /*Take the data from the sensor (2 bytes)*/    
    data=MPU9250_SENSOR_READ_BYTE(register_H);
    data=(data<<8) + MPU9250_SENSOR_READ_BYTE(register_L);          
    
    data=READ_NUMBER_AS_POSIVE_OR_NEGETIVE(data);
    
    return data;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
signed int AK8963_SENSOR_READ_MAGNETOMER(unsigned char register_H,unsigned char register_L)
{
    unsigned char check;
    signed int data;
    
    /*Take the data from the sensor (2 bytes)*/ 
    data=AK8963_SENSOR_READ_BYTE(register_H);
    data=(data<<8) + AK8963_SENSOR_READ_BYTE(register_L);          
    
    data=READ_NUMBER_AS_POSIVE_OR_NEGETIVE(data);
    
    check=AK8963_SENSOR_READ_BYTE(AK8963_SENSOR_register_ST2);
    if(check!=0x10)  //Overflow
    {
        printf("\rOVERFLOW OCCURE");
    }

    return data;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MPU9250_SENSOR_READ_TEMPRATURE(void)
{
    signed int data;
    
    /*Take the data from the sensoe (2 bytes)*/
    data=MPU9250_SENSOR_READ_BYTE(MPU9250_SENSOR_register_TEMP_OUT_H);
    data=(data<<8) + MPU9250_SENSOR_READ_BYTE(MPU9250_SENSOR_register_TEMP_OUT_L);
    
    /*
     * Convert the data to degree in Celsius:
     * degree in c = ((sensor data - Room Temp Offset) / Sensitivity) + 21  
     *  
     * [From the table: 'A.C. Electrical Characteristics' on page 12 on the datasheet]           
     */
    mpu9250_temprature = ((float)data / 333.87) + 21;    //Room Temp Offset=0, Sensitivity=333.87
    //printf("\rmpu9250_temprature= %4.2f",mpu9250_temprature);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MPU9250_SENSOR_READ_GYROSCOPE_MOVEMENTS(unsigned char mode)
{
    /*
     * Definition:
     * '0'        = MPU9250 doesn't move on current axis (x/y/z).
     * '1' / '-1' = MPU9250 moves on current axis (x/y/z) to one of the 2 sides (left/right).
     */
    
    signed int min,max;
    
    if(mode!=MPU9250_GYROSCOPE_MODE_normal)
    {
        switch(mode)
        {
            case MPU9250_GYROSCOPE_MODE_very_high_sensitivity:
                min=-1000;      max=1000;
                break;
            case MPU9250_GYROSCOPE_MODE_high_sensitivity:
                min=-7000;      max=7000;
                break;
            case MPU9250_GYROSCOPE_MODE_medium_sensitivity:
                min=-15000;      max=15000;
                break;
            case MPU9250_GYROSCOPE_MODE_low_sensitivity:
                min=-23000;      max=23000;
                break;
             case MPU9250_GYROSCOPE_MODE_very_low_sensitivity:
                min=-30000;      max=30000;
                break;               
        }
    }
   
    mpu9250_gyroscope_x=MPU9250_SENSOR_READ_GYROSCOPE(MPU9250_SENSOR_register_GYRO_XOUT_H,MPU9250_SENSOR_register_GYRO_XOUT_L);
    mpu9250_gyroscope_y=MPU9250_SENSOR_READ_GYROSCOPE(MPU9250_SENSOR_register_GYRO_YOUT_H,MPU9250_SENSOR_register_GYRO_YOUT_L);
    mpu9250_gyroscope_z=MPU9250_SENSOR_READ_GYROSCOPE(MPU9250_SENSOR_register_GYRO_ZOUT_H,MPU9250_SENSOR_register_GYRO_ZOUT_L);

    //If there isn't any movement:
    if(mpu9250_gyroscope_x>mpu9250_gyroscope_x_min && mpu9250_gyroscope_x<mpu9250_gyroscope_x_max)  
    {   
        mpu9250_gyroscope_x=0;  
    }
    if(mpu9250_gyroscope_y>mpu9250_gyroscope_y_min && mpu9250_gyroscope_y<mpu9250_gyroscope_y_max)  
    {   
        mpu9250_gyroscope_y=0;  
    }
    if(mpu9250_gyroscope_z>mpu9250_gyroscope_z_min && mpu9250_gyroscope_z<mpu9250_gyroscope_z_max)  
    {   
        mpu9250_gyroscope_z=0;  
    }
    
    //On movements:
    if(mode!=MPU9250_GYROSCOPE_MODE_normal)
    {
        if(mpu9250_gyroscope_x>max)  
        {   
            mpu9250_gyroscope_x=1;          /*ROLL TO THE RIGHT*/
        }   
        else    
        {   
            if(mpu9250_gyroscope_x<min)  
            {   
                mpu9250_gyroscope_x=-1;     /*ROLL TO THE LEFT*/
            }
            else
            {
                mpu9250_gyroscope_x=0;      /*DON'T CARE*/
            }
        }
        
        if(mpu9250_gyroscope_y>max)  
        {   
            mpu9250_gyroscope_y=1;          /*PITCH TO THE DOWN*/
        }   
        else    
        {   
            if(mpu9250_gyroscope_y<min)  
            {   
                mpu9250_gyroscope_y=-1;     /*PITCH TO THE UP*/
            }
            else
            {
                mpu9250_gyroscope_y=0;      /*DON'T CARE*/
            }
        }        

        if(mpu9250_gyroscope_z>max)  
        {   
            mpu9250_gyroscope_z=1;          /*YAW TO THE LEFT*/
        }   
        else    
        {   
            if(mpu9250_gyroscope_z<min)  
            {   
                mpu9250_gyroscope_z=-1;     /*YAW TO THE RIGHT*/
            }
            else
            {
                mpu9250_gyroscope_z=0;      /*DON'T CARE*/
            }
        }     
    }
 
    printf("\rgyro_x= %d   gyro_y= %d   gyro_z= %d",mpu9250_gyroscope_x,mpu9250_gyroscope_y,mpu9250_gyroscope_z);  
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
float MPU9250_SENSOR_READ_DEGREE(unsigned char mode)
{
    /*
     * Scheme for PITCH:
     *                          (90)
     *                          *|*                             
     *                      *(X=1,Z=0)*                                                
     *                  *        |        *                                  
     *              *     part1  |   part2    *                            
     *          *                |                *                           
     *      *                    |                     *               DIRECTION pitch UP      
     *  (0) --(X=0,Z=1)---------------------(X=0,Z=-1)-- (180)                                                                                              
     *      *                    |                     *               DIRECTION pitch DOWN                                                          
     *          *                |                 *
     *              *     part4  |   part3    *                                                          
     *                  *        |         *                                                                     
     *                      *(X=-1,Z=0)*
     *                          *|*
     *                         (270)
     * 
     * Scheme for ROLL:
     *                          (90)
     *                          *|*                             
     *                      *(Y=1,Z=0)*                                                
     *                  *        |        *                                  
     *              *     part1  |   part2    *                            
     *          *                |                *                           
     *      *                    |                     *               DIRECTION roll RIGHT      
     *  (0) --(Y=0,Z=1)---------------------(Y=0,Z=-1)-- (180)                                                                                              
     *      *                    |                     *               DIRECTION roll LEFT                                                          
     *          *                |                 *
     *              *     part4  |   part3    *                                                          
     *                  *        |         *                                                                     
     *                      *(Y=-1,Z=0)*
     *                          *|*
     *                         (270)
     */

    signed int x,y,z;
    float data_in_degree,data_1,data_2,bias_mode;
    
    switch(mode)
    {
        case MPU9250_mode_PITCH:    /*Axis X and axis Z*/
            /*Read data from MPU9250*/
            x=MPU9250_SENSOR_READ_ACCELEROMETER(MPU9250_SENSOR_register_ACCEL_XOUT_H,MPU9250_SENSOR_register_ACCEL_XOUT_L);
            z=MPU9250_SENSOR_READ_ACCELEROMETER(MPU9250_SENSOR_register_ACCEL_ZOUT_H,MPU9250_SENSOR_register_ACCEL_ZOUT_L);
            data_1=(float) x / 16384.0;    //Devide the data by LSB (16384.0 for 2g) 
            data_2=(float) z / 16384.0;    //Devide the data by LSB (16384.0 for 2g)

            /*Add the bias we calculated on the calibration, saved from 24FC1026*/
            data_1=data_1 + mpu9250_accelerometer_bias_x;
            data_2=data_2 + mpu9250_accelerometer_bias_z;

            bias_mode=mpu9250_accelerometer_bias_pitch;
            break;
        case MPU9250_mode_ROLL:     /*Axis Y and axis Z*/
            /*Read data from MPU9250*/           
            y=MPU9250_SENSOR_READ_ACCELEROMETER(MPU9250_SENSOR_register_ACCEL_YOUT_H,MPU9250_SENSOR_register_ACCEL_YOUT_L);        
            z=MPU9250_SENSOR_READ_ACCELEROMETER(MPU9250_SENSOR_register_ACCEL_ZOUT_H,MPU9250_SENSOR_register_ACCEL_ZOUT_L);          
            data_1=(float) y / 16384.0;    //Devide the data by LSB (16384.0 for 2g) 
            data_2=(float) z / 16384.0;    //Devide the data by LSB (16384.0 for 2g)             
            
            /*Add the bias we calculated on the calibration, saved from 24FC1026*/            
            data_1=data_1 + mpu9250_accelerometer_bias_y;
            data_2=data_2 + mpu9250_accelerometer_bias_z; 
            
            bias_mode=mpu9250_accelerometer_bias_roll;            
            break;            
    }
   
    //printf("\rdata_1= %4.2f   data_2= %4.2f",data_1,data_2);  
    
    if((data_1>=0.0 && data_1<1.5) && (data_2<=1.5 && data_2>0.0))
    {
        //printf("\rPART 1:"); 
        data_in_degree=(data_1 * 90.0) - bias_mode;
        if(data_in_degree>90.0)
        {
            data_in_degree=90.0;    
        }
    }
    
    if((data_1<=1.5 && data_1>0.0) && (data_2<=0.0 && data_2>-1.5))
    {
        //printf("\rPART 2:");
        if(data_1>1.0)
        {
            data_1=1.0;    
        }
        data_in_degree=((90.0 - (data_1 * 90.0)) + 90.0) - bias_mode;
        if(data_in_degree>180.0)
        {
            data_in_degree=180.0;    
        }
    }
    
    if((data_1<=0.0 && data_1>-1.5) && (data_2>=-1.5 && data_2<0.0))
    {
        //printf("\rPART 3:");         
        data_in_degree=(((data_1 *(-1.0)) * 90.0) + 180.0) - bias_mode;
        if(data_in_degree>270.0)
        {
            data_in_degree=270.0;    
        }        
    }
    
    if((data_1>=-1.5 && data_1<0.0) && (data_2>=0.0 && data_2<1.5))
    {
        //printf("\rPART 4:");         
        data_in_degree=((90.0 - (data_1 * (-1.0) * 90.0)) + 270.0) - bias_mode;
        if(data_in_degree>360.0)
        {
            data_in_degree=360.0;    
        }        
    }
    
    if(data_in_degree<0.00 || data_in_degree>360.00) 
    {
        data_in_degree=12345.0;    //Sign as error!   
    }
    
    return data_in_degree;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
float AK8963_SENSOR_READ_MAGNETOMETER_as_COMPASS(unsigned char calibrating,unsigned char mode)
{
    /*
     * Scheme for COMPASS (YAW):
     * 
     *                         N(north=0 degree)
     *        W(west=90 degree)                 E(east=270 degree)
     *                         S(south=180 degree)
     */ 
    signed int data;
    float x,y,z,x_force,y_force,heading;
    
    if(mode==AK8963_read_PITCH_and_ROLL)
    {
        mpu9250_PITCH=MPU9250_SENSOR_READ_DEGREE(MPU9250_mode_PITCH);
        mpu9250_ROLL=MPU9250_SENSOR_READ_DEGREE(MPU9250_mode_ROLL);
    }
 
    data=AK8963_SENSOR_READ_MAGNETOMER(AK8963_SENSOR_register_HXH,AK8963_SENSOR_register_HXL);
    x = (float)data*ak8963_resolution*ak8963_ASAX - ak8963_hard_iron_bias_x; //Calculate the true data, than decrease the HARD IRON bias
    x=x * ak8963_soft_iron_bias_x;  //Multiply with SOFT IRON bias
    
    data=AK8963_SENSOR_READ_MAGNETOMER(AK8963_SENSOR_register_HYH,AK8963_SENSOR_register_HYL);
    y = (float)data*ak8963_resolution*ak8963_ASAY - ak8963_hard_iron_bias_y;//Calculate the true data, than decrease the HARD IRON bias
    y=y * ak8963_soft_iron_bias_y;//Multiply with SOFT IRON bias
    
    data=AK8963_SENSOR_READ_MAGNETOMER(AK8963_SENSOR_register_HZH,AK8963_SENSOR_register_HZL); 
    z = (float)data*ak8963_resolution*ak8963_ASAZ - ak8963_hard_iron_bias_z;//Calculate the true data, than decrease the HARD IRON bias
    z=z * ak8963_soft_iron_bias_z;//Multiply with SOFT IRON bias 

    /////////////////////////////////////////////////
    x_force=(y*cos(mpu9250_PITCH*ak8963_radians)) + (x*sin(mpu9250_ROLL*ak8963_radians)*sin(mpu9250_PITCH*ak8963_radians)) + (z*cos(mpu9250_ROLL*ak8963_radians)*sin(mpu9250_PITCH*ak8963_radians));       
    y_force=(x*cos(mpu9250_ROLL*ak8963_radians)) - (z*sin(mpu9250_ROLL*ak8963_radians));
    heading =(atan2(-x_force,y_force) * 180.0/3.14159265) + 90.0;
    if(heading<0)
    {
        heading=heading+360.0;
    }

    if(calibrating==AK8963_NORMAL)  //This calculation correct the degree between NORTH TO SOUTH (including EAST) 
    {
        if(heading>0 && heading<=ak8963_east_direction_bias)    //Between NORTH to EAST
        {
            //Example: EAST=30 -> 90/30=3
            heading=(90.0 / ak8963_east_direction_bias) * heading;  
        }
        else
        {
            if(heading>ak8963_east_direction_bias && heading<180.0)    //Between EAST to SOUTH
            {
                //Example: EAST=30 -> 90/(180-30)=90/150=0.6
                heading=heading - ak8963_east_direction_bias;        
                heading=((90.0 / (180.0 - ak8963_east_direction_bias)) * heading) + 90.0;  
            }
        }
    }
    
    //printf("\rheading= %4.2f",heading);
    
    return heading;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***24FC1026 READ BYTE***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MPU9250_SENSOR_READ_9_AXIS(void)
{
    mpu9250_PITCH=MPU9250_SENSOR_READ_DEGREE(MPU9250_mode_PITCH);
    mpu9250_ROLL=MPU9250_SENSOR_READ_DEGREE(MPU9250_mode_ROLL);
    mpu9250_YAW=AK8963_SENSOR_READ_MAGNETOMETER_as_COMPASS(AK8963_NORMAL,AK8963_dont_read_PITCH_and_ROLL);
    
    /*Read the 3 global variables for the data*/
    printf("\rPITCH:%4.2f   ROLL:%4.2f   YAW:%4.2f",mpu9250_PITCH,mpu9250_ROLL,mpu9250_YAW); 
}
