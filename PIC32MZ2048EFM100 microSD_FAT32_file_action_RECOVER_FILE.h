//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                            PIC32MZ2048EFM100 - microSD DRIVER - FAT32 - FILE ACTION - RECOVER FILE                       //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_RECOVER_FILE(unsigned long index);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action DELETE FILE***  ///////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_RECOVER_FILE(unsigned long index)
{
    /*IMPORTANT:the RECOVER can made on files deleted here, NOT BY THE PC!!! (the pc deletes the FAT TABLE to '0000'),
      recover can made on 'deleted' files, not 'deleted forever' files*/
    unsigned char file_flag=0;
    
    if(microSD_CD==0 && microSD_flag==microSD_CARD_NOT_ERROR)
    {
        //CPU_STATUS_LEDS(SYSTEM_OPERATING);
        
        file_flag=microSD_FAT32_CREATE_A_FILE(microSD_action_RECOVER_A_FILE,microSD_MODE_index,index,0);
        
        /*After succeeded to make the RECOVER file, delete 'forever' the file we changed*/
        if(file_flag==1)
        {
            file_flag=microSD_FAT32_file_action_DELETE_FILE_FOREVER(microSD_dont_DELETE_in_FAT_TABLE,index);
            
            if(file_flag==1 || file_flag==2)    //If succeded
            {
                microSD_FAT32_number_of_FILES++;
            }
        }
        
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
