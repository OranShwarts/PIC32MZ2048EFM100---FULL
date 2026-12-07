//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                      PIC32MZ2048EFM100 - VS1003B DRIVER - PLAY MUSIC                                     //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * 'PLAY MUSIC' file:
 * The functions in this file are used to read a file from microSD and play it on earphones/LM386 speakers/external amplifier.
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char VS1003B_PLAY_SONG(unsigned char mode,unsigned long index,unsigned char *name,unsigned char show_info);
void VS1003B_PLAY_ALL(unsigned long index);
void microSD_FAT32_action_with_data_PLAY_MUSIC_WITH_VS1003B(unsigned char song_kind,signed long long file_size,unsigned long cluster_to_read,unsigned char show_info);
void microSD_READ_BLOCK_AND_SEND_TO_VS1003B(unsigned long address,unsigned long block_len);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY SONG***  /////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char VS1003B_PLAY_SONG(unsigned char mode,unsigned long index,unsigned char *name,unsigned char show_info)
{
    unsigned char file_found_flag=1;
    unsigned int command_1,command_2;

    if(VS1003B_flag==VS1003B_READY)
    {
        VS1003B_cancel_playing=0;   //Reset
        
        VS1003B_VOLUME_SCALE(); //Set the volume (if the last song stopped in the middle-the volume=0)
        
        if(show_info==VS1003B_PLAY_and_SHOW_INFO)
        {
            VS1003B_WRITE_SETTING_TO_EEPROM_24FC1026(); //Save in the EEPROM the volume, bass and current song index number
        }
        
        VS1003B_WRITE_COMMAND(VS1003B_reg_DECODE_TIME_address,0x0000);//Reset #1
        PIC32MZ2048EFM100_delay_mSECONDS(1);
        VS1003B_WRITE_COMMAND(VS1003B_reg_DECODE_TIME_address,0x0000);//Reset #2
        
        /*PLAY THE MUSIC - READ THE FILE FROM microSD*/
        file_found_flag=microSD_FAT32_file_action_READ_FILE(mode,index,name,microSD_with_VS1003B,show_info,0);

        /*AFTER THE SONG - SEND 2048 BYTES OF '0h'*/
        VS1003B_ZEROS_AFTER_SONG();

        if(file_found_flag==1 || file_found_flag==2)  //If file found/*.MP3/*.WAV, 8.3 name or LFN name
        {
            /*WAIT THE DECODING OF THE SONG COMPLETE*/
            do
            {
                command_1=VS1003B_READ_COMMAND(VS1003B_reg_HDAT0_address);
                command_2=VS1003B_READ_COMMAND(VS1003B_reg_HDAT1_address);
            }
                while(command_1!=0 && command_2!=0);

            VS1003B_SOFTEARE_RESET();
        }
    }

    return file_found_flag; //'0'-didn't found the file/not MP3 or WAV, '1'-file found 8.3 format name, '2'-file found LFN format name
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_PLAY_ALL(unsigned long index)  //'index' can be from 1 to...
{
    /*
     * There are 2 options for 'PLAY ALL':
     * 1) Start playing from the number of file inserted to the function ('index' > 0).
     * 2) Continue playing from the last index saved in the EEPROM ('index' = 0).
     */
    
    unsigned long save_index;
    
    if(VS1003B_flag==VS1003B_READY)
    {
        if(index>0)
        {
            VS1003B_song_INDEX=index;   //Play from the index inserted to the function    
        }
        
        if(index>microSD_FAT32_number_of_FILES) //If the index is bigger than number of files
        {
            VS1003B_song_INDEX=1;   //Go to the first file
        }
        
        for(;VS1003B_song_INDEX<(microSD_FAT32_number_of_FILES+1);VS1003B_song_INDEX++)    //Search on all files on microSD for MP3/WAV files
        {        
            printf("\rVS1003B_song_INDEX=%lu",VS1003B_song_INDEX);
            VS1003B_PLAY_SONG(microSD_MODE_index,VS1003B_song_INDEX,0,VS1003B_PLAY_and_SHOW_INFO);
            
            if(VS1003B_song_INDEX==microSD_FAT32_number_of_FILES)
            {
                VS1003B_song_INDEX=0;    //We came to the last song, so go to the first file ('1') on the next round
            }
            
            /*
             * If 'STOP' key pressed when playing there are 2 options:
             * 1) Continue playnig from the next song.
             * 2) Cancel 'VS1003B_PLAY_ALL' function.
             */
            if(VS1003B_cancel_playing==1 || VS1003B_STOP_MUSIC==1)
            {
                VS1003B_cancel_playing=0;   //Reset
                PIC32MZ2048EFM100_delay_SECONDS(1);
                printf("\rPress 'PAUSE_PLAY' to play next song or 'STOP' to cancel player");
                while(VS1003B_PAUSE_PLAY_MUSIC==0 && VS1003B_STOP_MUSIC==0);    //Continue or cancel
                
                if(VS1003B_STOP_MUSIC==1)
                {
                    save_index=VS1003B_song_INDEX;  //Save for later
                    VS1003B_song_INDEX=microSD_FAT32_number_of_FILES+1;    
                }                
            }
        }
        
        VS1003B_song_INDEX=save_index;  //Return the true index
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 action with data PLAY MUSIC WITH VS1003B***  ////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_action_with_data_PLAY_MUSIC_WITH_VS1003B(unsigned char song_kind,signed long long file_size,unsigned long cluster_to_read,unsigned char show_info)
{
    unsigned char show_info_counter,percent,seconds,minutes,stop;
    unsigned int data,hours;
    unsigned long sector_number;
    signed long long song_size,percent_l;
    
    /*DO IF THE SONG IS MP3/WAV*/
    vs1003b_kind_of_song=song_kind; //'1'-MP3, '2'-WAV
    
    SCI_chip_SELECT=1;
    SDI_chip_SELECT=1;

    song_size=file_size;    //Keep the total size of the file to calculate percent for 'show info'
    show_info_counter=0;    //Reset
        
    while(file_size>0)                                                                                              //Read the file
    {           
        microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

        for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
        {
            microSD_READ_BLOCK_AND_SEND_TO_VS1003B(microSD_temp_address_in_SECTORS,512);

            microSD_temp_address_in_SECTORS++;
            file_size=file_size-512;
        }

        cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);

        /*
         * On 'SHOW INFO' mode:
         * 1) Show information on the current song:
         *    Percent and time.
         * 2) User can use keys to control the song:
         *    Play/pause, stop, volume up, volume down, bass up and bass down.
         */
        if(show_info==VS1003B_PLAY_and_SHOW_INFO)
        {
            printf("\r");
            
            /*PERCENT of the song*/
            percent_l=(float) file_size / song_size * 100;
            percent=100 -(unsigned char) percent_l;
            printf("PERCENT: %d",percent);

            /*TIME of the song*/
            data=VS1003B_READ_COMMAND(VS1003B_reg_DECODE_TIME_address);
            hours=data / 3600;
            /*
             * Sometimes when reading 'DECODE_TIME' register for time, the data output is:
             * hours= 18 minutes= 12 seconds= 15
             */
            if(data>0 && hours!=18)
            {
                data=data-(hours * 3600);   //Decreament the hours from the count
                minutes=data / 60;
                seconds=data-(minutes * 60);//Decreament the minutes from the count
                printf("   TIME (H.M.S): %d %d %d",hours,minutes,seconds);
            }
            
            /*Control the song by keys*/
            stop=VS1003B_CHECK_KEYS();   //PAUSE/PLAY, STOP, VOLUME UP, VOLUME DOWN, BASS UP, BASS DOWN
            if(stop==1)
            {
                file_size=0;    //Stop reading the file 
                VS1003B_cancel_playing=1;   //Sign to stop for 'VS1003B_PLAY_ALL' function    
            }             
        }      
    }    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD READ BLOCK AND SEND TO VS1003B***  ////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_READ_BLOCK_AND_SEND_TO_VS1003B(unsigned long address,unsigned long block_len)
{
    /*
     * Command 17 - Read a block
     */
    unsigned char i;
    unsigned char respons_R1=0xff;
    unsigned int data_byte_number;

    microSD_chip_SELECT;                                                                       //Enable CS
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0x51);                                                 //Command
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>24);                                          //Argument byte 4 (MSB)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>16);                                          //Argument byte 3
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>8);                                           //Argument byte 2
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address);                                              //Argument byte 1 (LSB)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);                                                 //CRC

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
            for(data_byte_number=16;data_byte_number<block_len+16;)   //The data start from place 16!
            {
                while(VS1003B_DREQ==0);                     //Wait until DREQ is high
                SDI_chip_SELECT=0;

                /*We can send to VS1003B 32 bytes befor checking DREQ pin on the next time*/
                for(i=0;i<16;i++)
                {
                    microSD_data[data_byte_number]=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);
                    VS1003B_SDI_WRITE(microSD_data[data_byte_number]);
                    data_byte_number++;
                    microSD_data[data_byte_number]=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);
                    VS1003B_SDI_WRITE(microSD_data[data_byte_number]);
                    data_byte_number++;
                }

                SDI_chip_SELECT=1;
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
}





