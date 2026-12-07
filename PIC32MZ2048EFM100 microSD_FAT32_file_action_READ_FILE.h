//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                             PIC32MZ2048EFM100 - microSD DRIVER - FAT32 - FILE ACTION - READ FILE                         //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_READ_FILE(unsigned char mode,unsigned long index,unsigned char *name,unsigned char action_with_data,unsigned char vs1003b_show_info,unsigned char TFT_slidshow);
void microSD_FAT32_action_with_data_PRINT_ON_PC(signed long long file_size,unsigned long cluster_to_read);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action READ FILE***  /////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_READ_FILE(unsigned char mode,unsigned long index,unsigned char *name,unsigned char action_with_data,unsigned char vs1003b_show_info,unsigned char TFT_slidshow)
{
    unsigned char file_found_flag,song_kind,picture_kind;
    unsigned long cluster_to_read_fat32;
    signed long long file_size_fat32=0;

    if(microSD_CD==0 && microSD_flag==microSD_CARD_READY)
    {
        //CPU_STATUS_LEDS(SYSTEM_OPERATING);

        switch(mode)
        {
            case microSD_MODE_index:    file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,index,0,0); break;  //Read the ROOT of the file we want
            case microSD_MODE_name:     file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,0,name,0);  break;  //Read the ROOT of the file we want
        }

        //////////////////////////////////////////////////////////////
        if(file_found_flag==0)                                                                 //File didn't found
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
            /*FIND THE SIZE TO READ ALL THE BYTES OF THE FILE*/
            file_size_fat32=microSD_ROOT_data[28];                                          //LSB
            file_size_fat32=(file_size_fat32 + (microSD_ROOT_data[29]<<8));
            file_size_fat32=(file_size_fat32 + (microSD_ROOT_data[30]<<16));
            file_size_fat32=(file_size_fat32 + (microSD_ROOT_data[31]<<24));                //MSB
                
            /*FIND CURRENT CLUSTER NUMBER*/
            cluster_to_read_fat32=((microSD_ROOT_data[21]<<24) + (microSD_ROOT_data[20]<<16) + (microSD_ROOT_data[27]<<8) + microSD_ROOT_data[26]);

            /*READ THE FILE AND DO SOMETHING WITH IT BY THE ACTION*/
            switch(action_with_data)
            {
                case microSD_with_PC:
                    microSD_FAT32_action_with_data_PRINT_ON_PC(file_size_fat32,cluster_to_read_fat32);
                    break;
                case microSD_with_VS1003B:
                    /*For every song we check if it's MP3 or WAV, by checking the name's file, first ROOT*/
                    /*If MP3*/
                    if(((microSD_ROOT_data[8]=='M' && microSD_ROOT_data[9]=='P') || (microSD_ROOT_data[8]=='m' && microSD_ROOT_data[9]=='p')) && microSD_ROOT_data[10]=='3')
                    {
                        song_kind=1; //Song is MP3    
                    }
                    else
                    {
                        /*If WAV*/
                        if((microSD_ROOT_data[8]=='W' && microSD_ROOT_data[9]=='A' && microSD_ROOT_data[10]=='V') || (microSD_ROOT_data[8]=='w' && microSD_ROOT_data[9]=='a' && microSD_ROOT_data[10]=='v'))
                        {
                            song_kind=2; //Song is WAV
                        }
                        else
                        {
                            song_kind=0; //Not MP3 or WAV - won't play this file! 
                            file_found_flag=0;
                        }
                    }
                          
                    if(song_kind==1 || song_kind==2)  //Play MP3 or WAV only!
                    {
                        microSD_FAT32_action_with_data_PLAY_MUSIC_WITH_VS1003B(song_kind,file_size_fat32,cluster_to_read_fat32,vs1003b_show_info);
                    }
                    break;
                case microSD_with_ILI9341:
                    /*If BMP*/
                    if((microSD_ROOT_data[8]=='B' && microSD_ROOT_data[9]=='M' && microSD_ROOT_data[10]=='P') || (microSD_ROOT_data[8]=='b' && microSD_ROOT_data[9]=='m' && microSD_ROOT_data[10]=='p'))
                    {
                        if(TFT_slidshow==1)    //On slidshow only
                        {
                            if(file_size_fat32==TFT_slideshow_full_screen_bytes)//Size in bytes for full screen 
                            {
                                picture_kind=1; //Picture is BMP/bmp file and has 153,670 bytes
                            }
                            else
                            {
                                picture_kind=0; //Won't print this file! 
                                file_found_flag=0;
                            } 
                        }
                        else
                        {
                            picture_kind=1;                            
                        }
                    }
                    else
                    {
                        picture_kind=0; //Won't print this file! 
                        file_found_flag=0;
                    }                    

                    if(picture_kind==1)
                    {
                        microSD_FAT32_action_with_data_SHOW_ON_TFT_ILI9341(file_size_fat32,cluster_to_read_fat32);
                    }
                    break;
                case microSD_with_MT29F2G16ABAEAWP:
                    /*If BMP*/
                    if((microSD_ROOT_data[8]=='B' && microSD_ROOT_data[9]=='M' && microSD_ROOT_data[10]=='P') || (microSD_ROOT_data[8]=='b' && microSD_ROOT_data[9]=='m' && microSD_ROOT_data[10]=='p'))
                    {
                        microSD_FAT32_action_with_data_SAVE_ON_MT29F2G16ABAEAWP(file_size_fat32,cluster_to_read_fat32); 
                    }
                    else
                    {
                        file_found_flag=0;  //No BMP file
                    }
                    break;
                case  microSD_with_SSD1963:
                    /*If BMP*/
                    if((microSD_ROOT_data[8]=='B' && microSD_ROOT_data[9]=='M' && microSD_ROOT_data[10]=='P') || (microSD_ROOT_data[8]=='b' && microSD_ROOT_data[9]=='m' && microSD_ROOT_data[10]=='p'))
                    {
                        if(TFT_slidshow==1)    //On slidshow only
                        {
                            if(file_size_fat32==TFT_slideshow_full_screen_bytes)//Size in bytes for full screen 
                            {
                                picture_kind=1; //Picture is BMP/bmp file and has 153,670 bytes
                            }
                            else
                            {
                                picture_kind=0; //Won't print this file! 
                                file_found_flag=0;
                            } 
                        }
                        else
                        {
                            picture_kind=1;                            
                        }
                    }
                    else
                    {
                        picture_kind=0; //Won't print this file! 
                        file_found_flag=0;
                    }                    

                    if(picture_kind==1)
                    {
                        microSD_FAT32_action_with_data_SHOW_ON_TFT_SSD1963(file_size_fat32,cluster_to_read_fat32);
                    }
                    break;
                case microSD_with_W25Q128FV:
                    /*If BMP*/
                    if((microSD_ROOT_data[8]=='B' && microSD_ROOT_data[9]=='M' && microSD_ROOT_data[10]=='P') || (microSD_ROOT_data[8]=='b' && microSD_ROOT_data[9]=='m' && microSD_ROOT_data[10]=='p'))
                    {
                        microSD_FAT32_action_with_data_SAVE_ON_W25Q128FV(file_size_fat32,cluster_to_read_fat32);
                    }
                    else
                    {
                        file_found_flag=0;  //No BMP file
                    }
                    break;                    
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
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 action with data PRINT ON PC***  ////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_action_with_data_PRINT_ON_PC(signed long long file_size,unsigned long cluster_to_read)
{
    unsigned int data_byte_number;
    unsigned long sector_number;

    while(file_size>0)                                                                                              //Read the file
    {
        microSD_temp_address_in_SECTORS=cluster_to_read - 2;                                                        //First cluster is '2' ('0' and '1' doesn't exist!)
        microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS * microSD_FAT32_Sectors_per_Cluster;
        microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_ROOT_and_DATA_Region_start;

        for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
        {
            microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);
            microSD_temp_address_in_SECTORS++;

            if(microSD_flag==microSD_CARD_NOT_ERROR)
            {
                for(data_byte_number=16;data_byte_number<528 && file_size>0;data_byte_number++)
                {
                    printf("%c",microSD_data[data_byte_number]);

                    file_size--;
                }
            }
            else
            {
                file_size=0;                                                                                        //Stop because error
                microSD_flag==microSD_CARD_ERROR;
            }
        }

        cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
        if(microSD_flag==microSD_CARD_ERROR && cluster_to_read==0x00000000 && cluster_to_read==0x00000001 && (cluster_to_read>=0x0ffffff0 || cluster_to_read<=0x0ffffff7))
        {
            file_size=0;                                                                                            //Stop because error
            microSD_flag==microSD_CARD_ERROR;
        }
    }
}