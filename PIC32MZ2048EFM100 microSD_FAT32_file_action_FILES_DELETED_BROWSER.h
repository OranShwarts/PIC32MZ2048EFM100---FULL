//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                     PIC32MZ2048EFM100 - microSD DRIVER - FAT32 - FILE ACTION - FILES DELETED BROWSER                     //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_FILES_DELETED_BROWSER(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action FILE PROPERTIES***  ///////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_FILES_DELETED_BROWSER(void)
{   
    unsigned char key,file_name[15]="0",data_byte_number,file_attributes,file_found_flag;
    unsigned long file_index=1,file_size;
    unsigned long long file_size_in_disk=0;
    
    if(microSD_CD==0 && microSD_flag==microSD_CARD_READY)
    {
        if(microSD_FAT32_number_of_DELETED_FILES>0)
        {
            printf("\rDELETE FILE BROWSER\rPRESS 'a' for DELETE FOREVER\rPRESS 'b' for RECOVER FILE");
            
            do
            {
                if(microSD_FAT32_number_of_DELETED_FILES>0)
                {
                    /*Read the ROOT*/
                    file_found_flag=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_find_delete_file,microSD_READ_ROOT,file_index,0,0);
            
                    /////////////////////////////////////////////////
                    /*Show the ROOT*/
                    printf("\rFILE INDEX %lu:",file_index);
                    /*THE NAME OF THE FILE*/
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
                
                    printf("\rDELETED_FILES: %lu",microSD_FAT32_number_of_DELETED_FILES);
                    /////////////////////////////////////////////////

                    do
                    {
                        key=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
                    }
                    while(key=='\0');
            
                    switch(key)
                    {
                        case 'u':                                       /*INDEX UP*/
                            if(file_index<microSD_FAT32_number_of_DELETED_FILES)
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
                                file_index=microSD_FAT32_number_of_DELETED_FILES;   //Reset the index
                            }
                            break;
                        case 'a':
                            if(file_attributes==0x10 || file_attributes==0x20)  //If the file is ARCHIVE (20h) or DIRECTORY (10h)
                            {
                                microSD_FAT32_file_action_DELETE_FILE_FOREVER(microSD_DELETE_in_FAT_TABLE,file_index);
                            }
                            else
                            {
                                printf("\rThe file is SYSTEM type!");   
                            }
                            break;
                        case 'b':
                            if(file_attributes==0x10 || file_attributes==0x20)  //If the file is ARCHIVE (20h) or DIRECTORY (10h)
                            {
                                microSD_FAT32_file_action_RECOVER_FILE(file_index);
                            }
                            else
                            {
                                printf("\rThe file is SYSTEM type!");   
                            }
                            break;                        
                    }
                }
                else
                {
                    key='e';    //Sign to exit    
                }
            }
            while(key!='e');
        }
        else
        {
            printf("\rTHERE ISN'T ANY DELETED FILES!");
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