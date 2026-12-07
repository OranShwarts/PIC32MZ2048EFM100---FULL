//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         PIC32MZ2048EFM100 - VS1003B DRIVER - MAIN                                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * VS1003B:
 * Can decode MP3 and WAV files with all bit rates:
 * MPEG-1: 32Kbps-320Kbps
 * MPEG-2: 8Kbps-320Kbps
 * WAV: till 1411kbps (tested), may be even faster, we just didn't test it.
 *
 * WMA and MIDI aren't supported in this driver!
 *
 * Encode can be from 2 sources:
 * Microphone - mic soldered to the PCB
 * Line in    - external player (like PC or MP3 player)
 * 
 * Has 2 SPI buses:
 * SCI - COMMANDS - uses PIC32's internal SPI module, speed=5Mhz max
 * SDI - AUDIO DATA - uses PIC32's internal SPI module, speed=5Mhz max
 *
 * Earphone = 30hom (max)
 * Microphone=100Khom (max)
 * 
 * VS1003B has MP3 license, WAV is free, so no payment has to be done.
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*******************************************************************************************************/
#define VS1003B_use_SPI_module          SPI_ID_1            //Change the SPI used with this device
#define SCI_chip_SELECT                 P_RF2               //Change the CS of SPI used with this device
#define SDI_chip_SELECT                 P_RF8               //Change the CS of SPI used with this device
/*Very important: don't use the cs decoder (CD74HC154EN) for SCI/SDI, use PIC's pins only*/
/*******************************************************************************************************/
#define VS1003B_XRESRT                  P_RB3
#define VS1003B_DREQ                    P_RB4
/*******************************************************************************************************/
//KEYS:
#define VS1003B_PAUSE_PLAY_MUSIC        RTCC_SW_WATCH_SET
#define VS1003B_STOP_MUSIC              RTCC_SW_ALARM_SET
#define VS1003B_VOLUME_UP               RTCC_SW_UP
#define VS1003B_VOLUME_DOWN             RTCC_SW_DOWN
#define VS1003B_BASS_UP                 P_RG1
#define VS1003B_BASS_DOWN               P_RF0
#define VS1003B_STOP_RECORDING          VS1003B_STOP_MUSIC
#define VS1003B_STOP_PA_SYSTEM          VS1003B_STOP_MUSIC  //Public address system
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "PIC32MZ2048EFM100 VS1003B_VARIABLE.h"
#include "PIC32MZ2048EFM100 VS1003B_FUNCTIONS.h"
#include "PIC32MZ2048EFM100 VS1003B_PLAY_MUSIC.h"
#include "PIC32MZ2048EFM100 VS1003B_RECORDING.h"
#include "PIC32MZ2048EFM100 VS1003B_PUBLIC_ADDRESS_SYSTEM.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_INITIAL(void); //Initial as 'PLAY MUSIC' mode
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_INITIAL(void)
{
    unsigned int data;
    
    //CPU_STATUS_LEDS(SYSTEM_ON_LOW_POWER);   PIC32MZ2048EFM100_delay_SECONDS(1);
    //CPU_STATUS_LEDS(SYSTEM_INITIALIZE);     PIC32MZ2048EFM100_delay_SECONDS(1);
    //CPU_STATUS_LEDS(SYSTEM_ON_LOW_POWER);   PIC32MZ2048EFM100_delay_SECONDS(1);
    
    //CPU_STATUS_LEDS(SYSTEM_OPERATING);

    /*Slow SPI speed*/
    PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_1,SPI_mode_0,SPI_baud_rate_1Mhz);
    
    VS1003B_HARDWARE_RESET();
    VS1003B_SOFTEARE_RESET();
        
    /*CHECK CHIP VERSION*/
    data=VS1003B_READ_COMMAND(VS1003B_reg_STATUS_address);
    data=data & 0b0000000000110000; //Delete all bits except 'SS_VER'
    if(data==0b0000000000110000)    //Check if the chip is 'VS1003'
    {    
        printf("\rAUDIO CHIP=VS1003B");
        VS1003B_WRITE_COMMAND(VS1003B_reg_CLOCKF_address,0xc000);//SC_MULT=6 (XTALI*4.0) = 12,288,000*4.0=49.152MHz, SC_ADD=0-unused(MAX SPEED)
        PIC32MZ2048EFM100_delay_mSECONDS(100);
        data=VS1003B_READ_COMMAND(VS1003B_reg_CLOCKF_address);//Should be=c000h
        printf("\rCLOCKF=%x",data); 
        data=VS1003B_READ_COMMAND(VS1003B_reg_MODE_address);//Should be=0800h
        printf("\rMODE=%x",data); 
        data=VS1003B_READ_COMMAND(VS1003B_reg_VOL_address);//Should be=2020h
        printf("\rVOL=%x",data);
        
        data=VS1003B_SDI_TEST_memory_test();
        if(data==1)
        {
            vs1003b_volume=2;   //Set the volume (from 0 to 10, when 0 is mute)
            VS1003B_VOLUME_SCALE();
            
            //VS1003B_SDI_TEST_sine_test();
        
            VS1003B_HARDWARE_RESET();
            VS1003B_SOFTEARE_RESET();
        
            PIC32MZ2048EFM100_delay_mSECONDS(1);

            VS1003B_WRITE_COMMAND(VS1003B_reg_CLOCKF_address,0xc000);//SC_MULT=6 (XTALI*4.0) = 12,288,000*4.0=49.152MHz, SC_ADD=0-unused(MAX SPEED)
            PIC32MZ2048EFM100_delay_mSECONDS(100);

            while(VS1003B_DREQ==0);                                     //Wait until DREQ is high

            /*Speed up SPI_1 speed*/
            PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_1,SPI_mode_0,SPI_baud_rate_5Mhz);

            VS1003B_READ_SETTING_FROM_EEPROM_24FC1026();  
            VS1003B_VOLUME_SCALE(); //Set the volume (from 0 to 10, when 0 is mute) 
            VS1003B_BASS_SCALE();   //Set the bass (from 0 to 10, when 0 is mute)
            
            printf("\rINITIAL VS1003B: MUSIC MODE");           
            printf("\rVOLUME=%d",vs1003b_volume*10);
            printf("\rBASS=%d",vs1003b_bass*10);
            printf("\rLAST SONG PLAYED=%lu",VS1003B_song_INDEX);            
            
            VS1003B_flag=VS1003B_READY;      
            //CPU_STATUS_LEDS(SYSTEM_READY); 
        }
        else
        {
            printf("\rERROR CONNECTING TO VS1003B");
            //CPU_STATUS_LEDS(SYSTEM_ERROR);
            VS1003B_flag=VS1003B_ERROR;
        }
    }
    else
    {
        printf("\rUNKNOWN AUDIO CHIP: ERROR");
        //CPU_STATUS_LEDS(SYSTEM_ERROR);
        VS1003B_flag=VS1003B_ERROR;
    }
}
