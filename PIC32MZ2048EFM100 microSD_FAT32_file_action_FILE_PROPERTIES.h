//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                          PIC32MZ2048EFM100 - microSD DRIVER - FAT32 - FILE ACTION - FILE PROPERTIES                      //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_FILE_PROPERTIES(unsigned char mode,unsigned long index,unsigned char *name,unsigned char show_details);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action FILE PROPERTIES***  ///////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_FILE_PROPERTIES(unsigned char mode,unsigned long index,unsigned char *name,unsigned char show_details)
{    
    unsigned char file_name[15]="0",data_byte_number,file_found_flag=0,file_attributes;
    unsigned long file_size;
    unsigned long long file_size_in_disk=0;

    if(microSD_CD==0 && microSD_flag==microSD_CARD_READY)
    {
        //CPU_STATUS_LEDS(SYSTEM_OPERATING);

        switch(mode)
        {
            case microSD_MODE_index:    file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,index,0,0); break;  //Read the ROOT of the file we want
            case microSD_MODE_name:     file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,0,name,0);  break;  //Read the ROOT of the file we want
        }
//printf("\rfile_found_flag = %d",file_found_flag);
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
                //printf("\r");
                //for(data_byte_number=0;data_byte_number<32;data_byte_number++)
                //{
                //    microSD_ROOT_data[data_byte_number];
                //    printf("%c |",microSD_ROOT_data[data_byte_number]);
                //}
            //************************************************
            /*THE NAME OF THE FILE*/
            if(show_details==microSD_show_DETAILS)
            {
                if(file_found_flag==1)  //8.3 name
                {
                    for(data_byte_number=0;data_byte_number<8;data_byte_number++)
                    {
                        file_name[data_byte_number]=microSD_ROOT_data[data_byte_number];
                    }
                    file_name[8]='.';
                    for(data_byte_number=9;data_byte_number<12;data_byte_number++)
                    {
                        file_name[data_byte_number]=microSD_ROOT_data[data_byte_number-1];
                    }
                    printf("\rfile_name = %s",file_name);
                
                }
                if(file_found_flag==2)  //LFN name
                {
                    printf("\rfile_name = %s",new_file_name);
                    printf("\rmain ROOT name = ");
                    for(data_byte_number=0;data_byte_number<11;data_byte_number++)
                    {
                        if(data_byte_number==8)
                        {
                            printf(".%c",microSD_ROOT_data[data_byte_number]);    
                        }
                        else
                        {
                            printf("%c",microSD_ROOT_data[data_byte_number]);
                        }
                    } 
                }
            
                /*THE SIZE OF THE FILE*/
                file_size=microSD_ROOT_data[28];                                                    //LSB
                file_size=(file_size + (microSD_ROOT_data[29]<<8));
                file_size=(file_size + (microSD_ROOT_data[30]<<16));
                file_size=(file_size + (microSD_ROOT_data[31]<<24));                                //MSB
                printf("\rfile_size = %lu bytes",file_size);

                /*THE SIZE OF THE FILE ON DISK*/
                if(file_size!=0)
                {
                    file_size_in_disk=microSD_FAT32_CALCULATE_FILE_SIZE(file_size);             //Calculate file size as FAT (in cluster)
                }

                if(microSD_flag==microSD_CARD_NOT_ERROR)
                {
                    printf("\rfile_size_in_disk = %llu bytes",file_size_in_disk);
                }
            
                /*THE ATTRIBUTES - KIND OF THE FILE*/
                file_attributes=microSD_ROOT_data[11];
                printf("\rATTRIBUTES = %x",file_attributes);
                if(file_attributes>0x00 && file_attributes<0x10)
                {
                    printf(" - System file (can't delete or recovered)");                    
                }
                if(file_attributes==0x10)
                {
                    printf(" - directory");                    
                }
                if(file_attributes==0x20)
                {
                    printf(" - archive");                    
                }           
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
    
    return file_found_flag; //'1'(8.3 name) or '2'(LFN name) mean the action is done, '0' mean NOT done    
}