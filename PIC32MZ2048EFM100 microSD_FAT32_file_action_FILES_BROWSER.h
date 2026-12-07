//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                          PIC32MZ2048EFM100 - microSD DRIVER - FAT32 - FILE ACTION - FILES BROWSER                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_FILES_BROWSER(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action FILE PROPERTIES***  ///////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_FILES_BROWSER(void)
{   
    unsigned char key;
    unsigned long file_index=1;
    
    if(microSD_CD==0 && microSD_flag==microSD_CARD_READY)
    {
        do
        {
            printf("\rFILE INDEX %lu:",file_index);
            microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_index,file_index,0,microSD_show_DETAILS);
                                    
            do
            {
                key=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
            }
            while(key=='\0');
            
            switch(key)
            {
                case 'u':                                       /*INDEX UP*/
                    if(file_index<microSD_FAT32_number_of_FILES)
                    {
                        file_index++;   
                    }
                    else
                    {
                        file_index=1;   //Reset the index
                    }
                    break;
                case 'd':                                       /*INDEX DOWN*/
                    if(file_index>1)
                    {
                        file_index--;   
                    }
                    else
                    {
                        file_index=microSD_FAT32_number_of_FILES;   //Reset the index
                    }
                    break;                    
            }
        }
        while(key!='e');

        //////////////////////////////////////////////
        if(microSD_flag==microSD_CARD_NOT_ERROR)    //
        {                                           //
            microSD_flag=microSD_CARD_READY;        //
        }                                           //
                                                    //
        //CPU_STATUS_LEDS(SYSTEM_READY);              //
        //////////////////////////////////////////////
    }
    else
    {
        microSD_flag=microSD_CARD_ERROR;
        
        //CPU_STATUS_LEDS(SYSTEM_READY_WITH_ERROR);                    
        PIC32MZ2048EFM100_delay_SECONDS(1);
        //CPU_STATUS_LEDS(SYSTEM_READY);                          
    }
}