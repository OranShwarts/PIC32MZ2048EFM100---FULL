//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         PIC32MZ2048EFM100 - microSD DRIVER - FUNCTIONS                                   //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CHECK_IF_INSERTED(void);
void microSD_INITIAL(void);
unsigned char microSD_CHECK_FIRST_CHARACTER_NAME(unsigned char first_char,unsigned char attributes);
/////////////////////////////////////////
void microSD_FOR_TEST_ONLY_PRINT_SECTOR(unsigned long sector);
void microSD_FOR_TEST_ONLY_PRINT_ROOT_SECTOR(unsigned long sector);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CHECK_IF_INSERTED(void)
{
    if(microSD_CD==0)
    {
        if(microSD_flag==microSD_CARD_NO_SD)
        {   
            //The microSD inserted now 
            //CPU_STATUS_LEDS(SYSTEM_ON_LOW_POWER);   PIC32MZ2048EFM100_delay_SECONDS(1);
            //CPU_STATUS_LEDS(SYSTEM_INITIALIZE);     PIC32MZ2048EFM100_delay_SECONDS(1);
            //CPU_STATUS_LEDS(SYSTEM_ON_LOW_POWER);   PIC32MZ2048EFM100_delay_SECONDS(1);
    
            //CPU_STATUS_LEDS(SYSTEM_OPERATING);
            
            microSD_INITIAL();              printf("\rmicroSD_INITIAL complete!");
            microSD_INITIAL_AS_FAT32();     printf("\rmicroSD_INITIAL as FAT32 complete!");
            microSD_FAT32_file_action_TOTAL_FILES_AND_TOTAL_SIZE();
            
            //CPU_STATUS_LEDS(SYSTEM_READY);
        }
        if(microSD_flag!=microSD_CARD_ERROR)    //If there is an error - keep the 'SD_flag' on 'error' state
        {
            microSD_flag=microSD_CARD_READY;    //The initial complete, and no errors - so we can make operation with the microSD
        }
    }
    else
    {
        microSD_flag=microSD_CARD_NO_SD;
    }   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_INITIAL(void)
{    
    unsigned char initial_clock;
                                       
    PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_2,SPI_mode_0,SPI_baud_rate_400Khz);    //For microSD initialization we need speed up to 400Khz

    PIC32MZ2048EFM100_delay_SECONDS(1);                        //Delay for SD to power up

    microSD_chip_deSELECT;                                                   //Disable CS
    for(initial_clock=0;initial_clock<10;initial_clock++)           //80 clocks for initial
    {
        PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);
    }

    microSD_flag=microSD_CARD_NOT_ERROR;                            //Reset the flag

                                                microSD_CMD_0_GO_IDLE_STATE();
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_8_SEND_IF_COND();           }
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_55_ACMD_41_INITIALIZATION();}
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_58_READ_OCR();              }
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_13_SEND_STATUS();           }
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_59_CRC_ON_OFF();            }
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_9_SEND_CSD();               }
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CALCULATE_CAPACITY_AND_SPEED(); }

    if(microSD_flag==microSD_CARD_NOT_ERROR)
    {
        microSD_flag=microSD_CARD_INITIALIZE;
    }                                          
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD_CHECK_FIRST_CHARACTER_NAME***  ////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_CHECK_FIRST_CHARACTER_NAME(unsigned char first_char,unsigned char attributes)
{
    /*
     * Check the first character in the ROOT. 
     */
    if(first_char!=0xe5 && first_char!=0x5c && first_char!=0x2f && first_char!=0x3a && first_char!=0x2a && first_char!=0x3f && first_char!=0x22 &&
       first_char!=0x3c && first_char!=0x3e && first_char!=0x7c)  //Ascii that can't be on the file name are \ / : * ? " < > | (as in WINDOWS) and 'delete_file'                
    {
        if(attributes==0x0f)
        {
            /*We check if bit no.6 is '1'*/
            first_char=first_char & 0x40;   //Delete all except bit 6
            
            if(first_char==0x40)
            {
                return 3;   //Good - LFN last ROOT (the end of the name)
            }
            else
            {
                return 2;   //Good - LFN                
            }
        }
        else
        {
            if(attributes==0x10 || attributes==0x20)
            {
                return 1;   //Good - name 8.3 
            }
            else
            {
                return 0;   //Wrong name or delete file
            }            
        }
    }
    else
    {
        return 0;           //Wrong name or delete file
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD_CHECK_FIRST_CHARACTER_NAME***  ////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FOR_TEST_ONLY_PRINT_SECTOR(unsigned long sector)
{
    unsigned char a;
    int i,j;
    
    microSD_temp_address_in_SECTORS=microSD_FAT32_ROOT_and_DATA_Region_start + sector;
    
    microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);
    for(i=16;i<528;i++)
    {
        printf("%c |",microSD_data[i]);
    }    
}
void microSD_FOR_TEST_ONLY_PRINT_ROOT_SECTOR(unsigned long sector)
{
    unsigned char a;
    int i,j;
    
    microSD_temp_address_in_SECTORS=microSD_FAT32_ROOT_and_DATA_Region_start + sector;
    
    microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);
    a=0;
    for(i=16;i<528;i++)
    {
        j=(i-16)%32;
        if(j==0)
        {
            printf("\r (%d) ",a);
            a++;
            PIC32MZ2048EFM100_delay_SECONDS(3);
        }
        printf("%x |",microSD_data[i]);
    }    
}


 