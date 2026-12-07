//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         PIC32MZ2048EFM100 - microSD DRIVER - MAIN                                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * microSD:
 * 1) We use SPI mode
 * 2) Max speed of SPI=25Mhz
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*******************************************************************************************************/
#define microSD_use_SPI_module        SPI_ID_2            //Change the SPI used with this device
#define microSD_chip_SELECT           P_RF2=0;            //Change the CS of SPI used with this device
#define microSD_chip_deSELECT         P_RF2=1;            //Dont change!
/*******************************************************************************************************/
#define microSD_CD                    P_RA9

    unsigned char microSD_test[]="abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
    
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz" 
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz" 
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
    
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz" 
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
    
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz" 
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz";
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "PIC32MZ2048EFM100 microSD_VARIABLE.h"
#include "PIC32MZ2048EFM100 microSD_FUNCTIONS.h"
#include "PIC32MZ2048EFM100 microSD_COMMANDS.h"
#include "PIC32MZ2048EFM100 microSD_CALCULATE_CAPACITY_AND_SPEED.h"
/////////FAT32 LIBRARIES
#include "PIC32MZ2048EFM100 microSD_FAT32_INITIAL.h"
#include "PIC32MZ2048EFM100 microSD_FAT32_FUNCTIONS.h"
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_TOTAL_FILES_AND_TOTAL_SIZE.h"
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_FILE_PROPERTIES.h"
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_FILES_BROWSER.h"
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_DELETE_FILE.h"
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_DELETE_FILE_FOREVER.h"
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_RECOVER_FILE.h"
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_FILES_DELETED_BROWSER.h"    
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_CREATE_NEW_FILE.h"
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_DELETE_FILE_FOREVER_for_CHANGE_FILE_NAME.h"    
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_CHANGE_FILE_NAME.h"
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_READ_FILE.h"
#include "PIC32MZ2048EFM100 microSD_FAT32_file_action_WRITE_TO_FILE.h"

    /*
     * IMPORTANT:
     * The copy of the FAT TABLE contains all the ROOTs! not copy of the FAT table itself.
     */

