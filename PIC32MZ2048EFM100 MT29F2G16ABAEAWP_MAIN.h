//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                    PIC32MZ2048EFM100 - MT29F2G16ABAEAWP DRIVER - MAIN                                    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * MT29F2G16ABAEAWP is a 2Gbit NAND flash device.
 * 2Gbit = 138,412,032 words, 276,824,064 bytes.
 * 
 * MT29F2G16ABAEAWP array organization:
 * PAGE = 1,024 words,                                          device has 131,072 PAGEs
 * BLOCK = 64 PAGEs * 1,024 words = 65,536 words,               device has 2,048 BLOCKs
 * PLANE = 1,024 BLOCKs * 65,536 words =  67,108,864 words,     device has 2 PLANEs
 * Device size = 2 PLANEs * 67,108,864 words = 134,217,728 words
 * 
 * MT29F2G16ABAEAWP has 16 I/O pins for read/write data.
 * I/O 0-7 use for command/address, I/O 8-15 are zero.
 * I/O 0-15 use for data (read/write). 
 * 
 * R_B pin require pullup resistor of 10Khom.
 * 
 * PMP SPEED SETTING:
 * PLIB_PMP_WaitStatesDataSetUpSelect(PMP_ID_0,PMP_DATA_WAIT_TWO); //Start (ONE,TWO,THREE,FOUR)
 * PLIB_PMP_WaitStatesStrobeSelect(PMP_ID_0,PMP_STROBE_WAIT_7);    //Middle (1-16)
 * PLIB_PMP_WaitStatesDataHoldSelect(PMP_ID_0,PMP_DATA_HOLD_2);    //End (1-4)
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Control pins:
#define MT29F2G16ABAEAWP_CE                     P_RG13  //'0'-select device         '1'-standby
#define MT29F2G16ABAEAWP_ALE                    P_RG15  //'0'-none                  '1'-address mode
#define MT29F2G16ABAEAWP_CLE                    P_RG8   //'0'-none                  '1'-command mode
#define MT29F2G16ABAEAWP_R_B                    P_RG12  //'0'-device busy           '1'-device ready
#define MT29F2G16ABAEAWP_WP                     P_RG14  //'0'-device protected      '1'-device unprotectec
#define MT29F2G16ABAEAWP_BOOT                   P_RA5   //'0'-normal                '1' make BOOT - set befor the system is on
//TFT resolution:
#define MT29F2G16ABAEAWP_TFT_320_240            2   //2 blocks for full screen (320*240=76800/1024=75 pages = 2 blocks)
#define MT29F2G16ABAEAWP_TFT_480_272            2   //2 blocks for full screen
#define MT29F2G16ABAEAWP_TFT_800_480            6   //6 blocks for full screen
#define MT29F2G16ABAEAWP_TFT_1024_600           10  //10 blocks for full screen
#define MT29F2G16ABAEAWP_TFT_set_RESOLUTION     MT29F2G16ABAEAWP_TFT_320_240
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "PIC32MZ2048EFM100 MT29F2G16ABAEAWP_VARIABLE.h"
#include "PIC32MZ2048EFM100 MT29F2G16ABAEAWP_COMMANDS.h"
#include "PIC32MZ2048EFM100 MT29F2G16ABAEAWP_PICTURE.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_INITIAL(void);
void MT29F2G16ABAEAWP_TEST_WRITE_and_READ(void);

void MT29F2G16ABAEAWP_WRITE_DATA(void);
void MT29F2G16ABAEAWP_SAVE_PICTURE(unsigned int picture_index,unsigned char *name);
void microSD_FAT32_action_with_data_SAVE_ON_MT29F2G16ABAEAWP(signed long long file_size,unsigned long cluster_to_read);
unsigned char microSD_READ_BLOCK_AND_SAVE_ON_MT29F2G16ABAEAWP(unsigned long address,unsigned long block_len);


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_INITIAL(void)
{
    unsigned char data;
   
    MT29F2G16ABAEAWP_WP=0;  //On power on the device must be Protected
    PIC32MZ2048EFM100_delay_mSECONDS(1);//Wait to vcc become stable

    while(MT29F2G16ABAEAWP_R_B==0);   

    MT29F2G16ABAEAWP_CE=0;
    
    MT29F2G16ABAEAWP_RESET(); 
    data=MT29F2G16ABAEAWP_READ_STATUS();
    switch(data)
    {
        case 0x60:  printf("\rNAND FLASH protected");               break;
        case 0xe0:  printf("\rNAND FLASH unprotected");             break;
        default:    printf("\rNAND FLASH error reading status");    break;
    }

    MT29F2G16ABAEAWP_READ_ID();
    MT29F2G16ABAEAWP_TEST_WRITE_and_READ();
    MT29F2G16ABAEAWP_GET_FEATURES();
    
    MT29F2G16ABAEAWP_CE=1;
        
    printf("\rNAND FLASH ready");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_TEST_WRITE_and_READ(void)
{
    unsigned char round;
    
    for(round=0;round<4;round++)    //Change the values for testing
    {
        switch(round)
        {
            case 0: MT29F2G16ABAEAWP_SET_FEATURES(0x0001,0x0003);    break;  //Timing mode                           
            case 1: MT29F2G16ABAEAWP_SET_FEATURES(0x0080,0x0000);    break;  //Programmable output drive strength    
            case 2: MT29F2G16ABAEAWP_SET_FEATURES(0x0081,0x0000);    break;  //Programmable RB# pull-down strength   
            case 3: MT29F2G16ABAEAWP_SET_FEATURES(0x0090,0x0000);    break;  //Array operation mode  
        }
    }
    /*
    MT29F2G16ABAEAWP_GET_FEATURES();
    
    for(round=0;round<4;round++)    //Set to the usefull values (max)
    {
        switch(round)
        {
            case 0: MT29F2G16ABAEAWP_SET_FEATURES(0x0001,0x0000);    break;  //Timing mode                           
            case 1: MT29F2G16ABAEAWP_SET_FEATURES(0x0080,0x0000);    break;  //Programmable output drive strength    
            case 2: MT29F2G16ABAEAWP_SET_FEATURES(0x0081,0x0000);    break;  //Programmable RB# pull-down strength   
            case 3: MT29F2G16ABAEAWP_SET_FEATURES(0x0090,0x0000);    break;  //Array operation mode  
        }
    }
    */    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_WRITE_DATA(void)
{
    /*
     * Write one page
     */
    unsigned char flag; 

    printf("\rmt29f2g16abaeawp_page_index=%d mt29f2g16abaeawp_block_index=%d",mt29f2g16abaeawp_page_index,mt29f2g16abaeawp_block_index);
    
    flag=MT29F2G16ABAEAWP_PROGRAM_PAGE(mt29f2g16abaeawp_page_index,mt29f2g16abaeawp_block_index); 
    mt29f2g16abaeawp_page_index++;
    if(mt29f2g16abaeawp_page_index==64)
    {
        mt29f2g16abaeawp_page_index=0;
        mt29f2g16abaeawp_block_index++;
    }

    printf("\rflag=%d",flag);     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_SAVE_PICTURE(unsigned int picture_index,unsigned char *name)
{
    MT29F2G16ABAEAWP_DELETE_PICTURE(picture_index);
    
    mt29f2g16abaeawp_page_index=0;
    mt29f2g16abaeawp_block_index=picture_index * MT29F2G16ABAEAWP_TFT_set_RESOLUTION;    //First block of the picture
            
    MT29F2G16ABAEAWP_WP=1;  
    PIC32MZ2048EFM100_delay_mSECONDS(1);
        
    MT29F2G16ABAEAWP_CE=0;
    
    microSD_FAT32_file_action_READ_FILE(microSD_MODE_name,0,name,microSD_with_MT29F2G16ABAEAWP,0,0);

    MT29F2G16ABAEAWP_CE=1;  
    
    PIC32MZ2048EFM100_delay_mSECONDS(1);    
    MT29F2G16ABAEAWP_WP=0;  
    PIC32MZ2048EFM100_delay_mSECONDS(1);     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_action_with_data_SAVE_ON_MT29F2G16ABAEAWP(signed long long file_size,unsigned long cluster_to_read)
{
    unsigned char stop_flag=0;
    unsigned long sector_number;

    mt29f2g16abaeawp_first_sector_flag=1;
    mt29f2g16abaeawp_size_of_the_picture=file_size;printf("\rmt29f2g16abaeawp_size_of_the_picture=%lu",mt29f2g16abaeawp_size_of_the_picture);
    mt29f2g16abaeawp_words_to_write=0;
    
    while(stop_flag==0)                                                                                         //Read the file
    {
        microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

        for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && stop_flag==0;sector_number++)   //Read the cluster
        {
            stop_flag=microSD_READ_BLOCK_AND_SAVE_ON_MT29F2G16ABAEAWP(microSD_temp_address_in_SECTORS,512);
            microSD_temp_address_in_SECTORS++;
        }

        cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
    } 
    
    if(mt29f2g16abaeawp_words_to_write>0)   //After reading the file, check if there are more words to save
    {
        printf("\rwrite words last=%d",mt29f2g16abaeawp_words_to_write);
        MT29F2G16ABAEAWP_WRITE_DATA();   
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD READ BLOCK AND SEND TO VS1003B***  ////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_READ_BLOCK_AND_SAVE_ON_MT29F2G16ABAEAWP(unsigned long address,unsigned long block_len)
{
    /*
     * Command 17 - Read a block
     */
    unsigned char high_byte,low_byte,respons_R1=0xff,stop_flag=0;
    unsigned int data_byte_number;

    microSD_chip_SELECT;                                                                       //Enable CS
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0x51);                                                 //Command
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>24);                                          //Argument byte 4 (MSB)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>16);                                          //Argument byte 3
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>8);                                           //Argument byte 2
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address);                                              //Argument byte 1 (LSB)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);  

    while(respons_R1==0xff)                                                             //Response R1 always starts with '0' (bit 7 - MSB) - so we wait to this bit!
    {
        respons_R1=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);                                  //Dummy data (0xff) to get the response R1
    }

    if(respons_R1==0x00)                                                                //No error
    {
        respons_R1=0xff;
        while(respons_R1==0xff)                                                         //'START_BLOCK' always ends with '0' (bit 0 - LSB) - so we wait to this bit - '11111110'
        {
            respons_R1=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);                              //Dummy data (0xff) to get the 'START_BLOCK'
        }

        if(respons_R1==0xfe)                                                            //If 'START_BLOCK'
        {
            if(mt29f2g16abaeawp_first_sector_flag==1)//For the first sector on the first cluster only (contain the BMP HEADER)
            {  
                mt29f2g16abaeawp_first_sector_flag=0;
                for(data_byte_number=16;data_byte_number<86;data_byte_number++)   //The data start from place 16! and read dummy all the BMP HEADER (70 bytes)
                {
                    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff); //Dummy
                }
                mt29f2g16abaeawp_size_of_the_picture=mt29f2g16abaeawp_size_of_the_picture - 70;printf("\rmt29f2g16abaeawp_size_of_the_picture=%lu",mt29f2g16abaeawp_size_of_the_picture);
            }
            else
            {
                /*
                 * If we are on the first sector on first cluster, 'data_byte_number'=86 - where the data starts
                 * If any other sector, start from the first byte:
                 */
                data_byte_number=16;
            }

            for(;data_byte_number<block_len+16;)   //The data start from place 16!
            {
                low_byte=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);
                data_byte_number++;
                high_byte=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);
                data_byte_number++;

                mt29f2g16abaeawp_words_to_write++;  //Count the words to write on the NAND flash
                
                
                mt29f2g16abaeawp_size_of_the_picture=mt29f2g16abaeawp_size_of_the_picture - 2;

                if(mt29f2g16abaeawp_size_of_the_picture>0)
                {
                    mt29f2g16abaeawp_data[mt29f2g16abaeawp_words_to_write]=((high_byte<<8) | low_byte);   
                }
                else
                {
                    stop_flag=1;    //To stop (file ended)
                    printf("\rREAD=%d",(data_byte_number-8));
                    data_byte_number=block_len+16;
                }
                
                if(mt29f2g16abaeawp_words_to_write==1025)   //Check if 1024 words (one page) is ready
                {
                    printf("\rwrite words=%d",mt29f2g16abaeawp_words_to_write);
                    MT29F2G16ABAEAWP_WRITE_DATA();   
                    mt29f2g16abaeawp_words_to_write=0;  //Reset
                }
            }

            PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);                                         //Dummy data (0xff) to get the CRC
            PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);                                         //Dummy data (0xff) to get the CRC

            microSD_flag=microSD_CARD_NOT_ERROR;
        }

        else                                                                            //There is an error
        {
            microSD_flag=microSD_CARD_ERROR;
        }
    }

    else                                                                                //There is an error
    {
        microSD_flag=microSD_CARD_ERROR;
    }

    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);                                                 //Dummy data (0xff) to finish the command+response
    microSD_chip_deSELECT;

    return stop_flag;
}
