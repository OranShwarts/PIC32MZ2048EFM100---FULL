//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                         PIC32MZ2048EFM100 - microSD DRIVER - FAT32 - FILE ACTION - DELETE FILE                           //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_DELETE_FILE(unsigned char mode,unsigned long index,unsigned char *name);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action DELETE FILE***  ///////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_DELETE_FILE(unsigned char mode,unsigned long index,unsigned char *name)
{
    /*IMPORTANT: this action delete the file, but it can be recoverd.
     (change the first and second characters of the name to '0xe5' and doesn't change: ROOT + FAT table + DATA).
     Like file that deleted and WINDOWS sent it to the 'Recycling bin', 
     that's why the 'microSD_capacity_used' and 'microSD_capacity_free' doesn't change.
     On write action: can't be rewrite untill 'DELETE_FILE_FOREVER' happen*/
    
    unsigned char file_found_flag;
    
    if(microSD_CD==0 && microSD_flag==microSD_CARD_READY)
    {
        //CPU_STATUS_LEDS(SYSTEM_OPERATING);

        switch(mode)
        {
            case microSD_MODE_index:    file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,index,0,0); break;  //Read the ROOT of the file we want
            case microSD_MODE_name:     file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,0,name,0);  break;  //Read the ROOT of the file we want
        }

        //////////////////////////////////////////////////////////////
        if(file_found_flag==0)                                                                  //File didn't found
        {
            switch(mode)
            {
                case microSD_MODE_index:    printf("\r\rERROR! THE FILE FOR INDEX %lu ISN'T FOUND!",index); break;
                case microSD_MODE_name:     printf("\r\rERROR! THE FILE FOR NAME '%s' ISN'T FOUND!",name);  break;
            }
        }

        //////////////////////////////////////////////////////////////
        if(microSD_flag==microSD_CARD_NOT_ERROR && (file_found_flag==1 || file_found_flag==2))                          //If file found
        {     
            microSD_FAT32_number_of_FILES--;
            microSD_FAT32_number_of_DELETED_FILES++;
            
            microSD_ROOT_data[0]=0xe5;  //Delete
            microSD_ROOT_data[1]=0xe5;  //Delete
            
            switch(mode)
            {
                case microSD_MODE_index:    file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_WRITE_ROOT,index,0,0); break;  //Write the 'SD_ROOT_data[]' to the microSD
                case microSD_MODE_name:     file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_WRITE_ROOT,0,name,0);  break;  //Write the 'SD_ROOT_data[]' to the microSD
            }
        }

        //////////////////////////////////////////////////////////////
        if(file_found_flag==0)                                                                  //File didn't found
        {
            printf("\r\rCOULDN'T WRITE TO FILE!");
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
