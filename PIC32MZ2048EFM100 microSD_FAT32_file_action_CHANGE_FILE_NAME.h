//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                        PIC32MZ2048EFM100 - microSD DRIVER - FAT32 - FILE ACTION - CHANGE FILE NAME                       //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_CHANGE_FILE_NAME(unsigned char mode,unsigned long index,unsigned char *name);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action CREATE NEW FILE***  ///////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_CHANGE_FILE_NAME(unsigned char mode,unsigned long index,unsigned char *name)
{
    unsigned char file_flag=0,keep_name[257]="\0",data_byte_number;
    
    if(microSD_CD==0 && microSD_flag==microSD_CARD_READY)
    {
        //CPU_STATUS_LEDS(SYSTEM_OPERATING);
        
        if(mode==microSD_MODE_index)
        {    
            /*Read the file's name to delete it, after succeded to create the new name*/
            file_flag=microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_index,index,0,microSD_dont_show_DETAILS);
            /*We have the file's name*/
            if(file_flag==1)    //8.3 name
            {
                for(data_byte_number=0;data_byte_number<11;data_byte_number++)
                {
                    keep_name[data_byte_number]=microSD_ROOT_data[data_byte_number];
                }
            }
            if(file_flag==2)    //LFN name
            {
                for(data_byte_number=0;new_file_name[data_byte_number]!='\0';data_byte_number++)
                {
                    keep_name[data_byte_number]=new_file_name[data_byte_number];
                }    
            } 
            printf("\rkeep_name: %s",keep_name);
        }
        
        file_flag=microSD_FAT32_CREATE_A_FILE(microSD_action_CHANGE_THE_NAME,mode,index,name);
        
        /*After succeeded to make the file with the NEW NAME, delete 'forever' the file we changed*/
        if(file_flag==1)
        {
            if(mode==microSD_MODE_name)
            {
                file_flag=microSD_FAT32_file_action_DELETE_FILE_FOREVER_for_CHANGE_FILE_NAME(name);
            }
            else
            {
                file_flag=microSD_FAT32_file_action_DELETE_FILE_FOREVER_for_CHANGE_FILE_NAME(keep_name);                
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

    return file_flag;   //'1'(8.3 name) or '2'(LFN name) mean the action is done, '0' mean NOT done    
}   
