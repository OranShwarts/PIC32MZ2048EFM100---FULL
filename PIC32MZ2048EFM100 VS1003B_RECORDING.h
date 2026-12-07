//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                      PIC32MZ2048EFM100 - VS1003B DRIVER - RECORDING                                      //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_RECORDING(unsigned char recording_source,unsigned char echo,unsigned char sample_rate);
unsigned long microSD_FAT32_file_action_WRITE_TO_FILE_FROM_VS1003B(unsigned char recording_source);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B RECORDING***  /////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_RECORDING(unsigned char recording_source,unsigned char echo,unsigned char sample_rate)
{
    unsigned char file_flag;
    unsigned long vs1003b_recording_wav_header_cluster;

    if(VS1003B_flag==VS1003B_READY)
    {
        printf("\rINITIAL VS1003B: RECORD MODE");
        ///CPU_STATUS_LEDS(SYSTEM_OPERATING);

        VS1003B_WRITE_SETTING_TO_EEPROM_24FC1026(); //Save in the EEPROM the volume and bass
        
        PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_2,SPI_mode_0,SPI_baud_rate_10Mhz);  //Slow speed for microSD   
        PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_1,SPI_mode_0,SPI_baud_rate_2Mhz);  //Slow speed for VS1003B
        VS1003B_WRITE_COMMAND(VS1003B_reg_CLOCKF_address,0x6696);//(*1.5)2000h- , (*2)4000h-12 , (*2.5)6000h- , (*3)8000h-18 , (*3.5)a000h-  
        PIC32MZ2048EFM100_delay_mSECONDS(100); 
        
        file_flag=microSD_FAT32_file_action_CREATE_NEW_FILE();  //Create an empty new file

        if(file_flag==1)    //There is at least one empty space for a new file
        {
            /*Initial VS1003B for RECORDING*/
            vs1003b_bass=0;   
            VS1003B_BASS_SCALE();   //Disable bass

            switch(echo)
            {
                case VS1003B_RECORDING_ECHO:    VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,0x1414);  break;
                case VS1003B_RECORDING_NO_ECHO: vs1003b_volume=0;   VS1003B_VOLUME_SCALE();             break;  //Mute volume
            }


            
            switch(sample_rate)
            {
                /*49,152,000/(256*24)= 8,000*/
                case VS1003B_REC_SAMPLE_RATE_8000Hz:    VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,12);  recording_sample_rate=8000;     break;
                case VS1003B_REC_SAMPLE_RATE_9600Hz:    VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,20);  recording_sample_rate=9600;     break;     
                case VS1003B_REC_SAMPLE_RATE_12000Hz:   VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,16);  recording_sample_rate=12000;    break;     
                case VS1003B_REC_SAMPLE_RATE_12800Hz:   VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,15);  recording_sample_rate=12800;    break;    
                case VS1003B_REC_SAMPLE_RATE_16000Hz:   VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,9);  recording_sample_rate=16000;    break;     
                case VS1003B_REC_SAMPLE_RATE_19200Hz:   VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,10);  recording_sample_rate=19200;    break;    
                case VS1003B_REC_SAMPLE_RATE_24000Hz:   VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,8);   recording_sample_rate=24000;    break;     
                case VS1003B_REC_SAMPLE_RATE_32000Hz:   VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,6);   recording_sample_rate=32000;    break;   
                case VS1003B_REC_SAMPLE_RATE_38400Hz:   VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,5);   recording_sample_rate=38400;    break;    
                case VS1003B_REC_SAMPLE_RATE_48000Hz:   VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,4);   recording_sample_rate=48000;    break;    
            }
            
            PIC32MZ2048EFM100_delay_mSECONDS(100);

            switch(recording_source)
            {
                case VS1003B_RECORDING_SOURCE_MIC:      VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL1_address,512); break;//Gain=0.5
                case VS1003B_RECORDING_SOURCE_LINE_IN:  VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL1_address,0);   break;//Auto gain
            }

            vs1003b_recording_wav_block_counts=0;   //Reset counter

            /*RECORDING*/                   
            printf("\rfile_name = %s",new_file_name);
            vs1003b_recording_wav_header_cluster=microSD_FAT32_file_action_WRITE_TO_FILE_FROM_VS1003B(recording_source);  //Write in the file (by name) we created

            /*AFTER RECORDING*/
            VS1003B_UPDATE_WAVE_HEADER_AFTER_RECORDING(vs1003b_recording_wav_header_cluster);
            
            while(VS1003B_DREQ==0);                                     //Wait until DREQ is high
            PIC32MZ2048EFM100_delay_SECONDS(3);
            
            /*RESET VS1003B and return to PLAY mode*/
            VS1003B_SOFTEARE_RESET();
        
            VS1003B_READ_SETTING_FROM_EEPROM_24FC1026();  
            VS1003B_VOLUME_SCALE(); //Set the volume (from 0 to 10, when 0 is mute) 
            VS1003B_BASS_SCALE();   //Set the bass (from 0 to 10, when 0 is mute)
            
            printf("\rINITIAL VS1003B: MUSIC MODE");           
            printf("\rVOLUME=%d",vs1003b_volume*10);
            printf("\rBASS=%d",vs1003b_bass*10);
            printf("\rLAST SONG PLAYED=%lu",VS1003B_song_INDEX);  
            
            //////////////////////////////////////////////
            if(microSD_flag==microSD_CARD_NOT_ERROR)    //
            {                                           //
                microSD_flag=microSD_CARD_READY;        //
            }                                           //
                                                        //
            //CPU_STATUS_LEDS(SYSTEM_READY);              //
            ////////////////////////////////////////////// 
            
            PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_2,SPI_mode_0,SPI_baud_rate_25Mhz);  //Return to normal speed for microSD
        }        
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 action with data WRITE FROM VS1003B***  /////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long microSD_FAT32_file_action_WRITE_TO_FILE_FROM_VS1003B(unsigned char recording_source)
{
    unsigned char file_found_flag,stop_flag=0,seconds,minutes,keep_file_name[257]="\0";
    unsigned int data_byte_number,vs1003b_data,hours,i;
    unsigned long vs1003b_recording_wav_header_cluster,bytes_counter=0,sector_number,temp_cap,cluster_to_read,timer=0,back_cluster=0x0fffffff,check_size;

    if(microSD_flag==microSD_CARD_READY)
    {
        for(data_byte_number=0;new_file_name[data_byte_number]!='\0';data_byte_number++)
        {
            keep_file_name[data_byte_number]=new_file_name[data_byte_number];   
        }
        printf("\rfile_name = %s",keep_file_name);
        
        file_found_flag=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_name,microSD_READ_ROOT,0,keep_file_name,0);  //Read the ROOT of the file we want
printf("\rfile_name = %s",keep_file_name);
        if(file_found_flag==0)                                                                      //File didn't found
        {
            printf("\r\rERROR! THE FILE FOR NAME '%s' ISN'T FOUND!",keep_file_name);
        }

        if(microSD_flag==microSD_CARD_NOT_ERROR && (file_found_flag==1 || file_found_flag==2))                              //If file found
        {
            /*FIND A NEW FIRST CLUSTER*/
            cluster_to_read=microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(0);

            temp_cap=cluster_to_read;
            vs1003b_recording_wav_header_cluster=temp_cap;                                  //Save the WAV HEADER cluster, to update after finish recirding
            microSD_ROOT_data[26]=temp_cap;                                                 //LSB
            temp_cap=(temp_cap>>8);   microSD_ROOT_data[27]=temp_cap;
            temp_cap=(temp_cap>>8);   microSD_ROOT_data[20]=temp_cap;
            temp_cap=(temp_cap>>8);   microSD_ROOT_data[21]=temp_cap;                       //MSB

            /*WRITE TO THE FILE ON microSD THE WAV HEADER*/
            for(data_byte_number=16;data_byte_number<68;data_byte_number++)
            {
                microSD_data[data_byte_number]=vs1003b_wav_header_1[data_byte_number-16]; //Write the WAVE HEADER (60 bytes)
            }
            for(;data_byte_number<520;data_byte_number++)
            {
                microSD_data[data_byte_number]=0x30; //Write the WAVE HEADER (60 bytes)
            } 
            for(;data_byte_number<528;data_byte_number++)
            {
                microSD_data[data_byte_number]=vs1003b_wav_header_2[data_byte_number-520]; //Write the WAVE HEADER (60 bytes)
            }
            bytes_counter=512;
            microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)
            microSD_CMD_24_WRITE_BLOCK(microSD_temp_address_in_SECTORS,512);            //Write current sector to microSD
            
            
            
            
            /*COMPARE WHICH ONE IS SMALLER - MAX FILE SIZE=4GB (2^32)*/
            if(microSD_capacity_free<0xffffffff)    //'0xffffffff' is the limit of 'bytes_counter' (unsigned long)
            {
                check_size=microSD_capacity_free;
            }
            else
            {
                check_size=0xffffffff;
            }
               
            /*START RECORDING*/
            printf("\rRECORD MODE: START RECORDING... (PUSH 'STOP' BOTTON TO STOP)");
            switch(recording_source)
            {
                case VS1003B_RECORDING_SOURCE_MIC:
                        VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,0x1804);
                        PIC32MZ2048EFM100_delay_mSECONDS(10); 
                        vs1003b_data=VS1003B_READ_COMMAND(VS1003B_reg_MODE_address);//Should be=c000h
                        printf("\rMODE=%x",vs1003b_data); 
                        PIC32MZ2048EFM100_delay_mSECONDS(10);                         
                        VS1003B_WRITE_COMMAND(VS1003B_reg_CLOCKF_address,0x6696);
                        PIC32MZ2048EFM100_delay_mSECONDS(10);                         
                        vs1003b_data=VS1003B_READ_COMMAND(VS1003B_reg_CLOCKF_address);//Should be=c000h
                        printf("\rCLOCKF=%x",vs1003b_data);                     
                    break;
                case VS1003B_RECORDING_SOURCE_LINE_IN:
                        VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,0x5804);
                        PIC32MZ2048EFM100_delay_mSECONDS(10); 
                        vs1003b_data=VS1003B_READ_COMMAND(VS1003B_reg_MODE_address);//Should be=c000h
                        printf("\rMODE=%x",vs1003b_data); 
                        PIC32MZ2048EFM100_delay_mSECONDS(10);                         
                        VS1003B_WRITE_COMMAND(VS1003B_reg_CLOCKF_address,0x6696);
                        PIC32MZ2048EFM100_delay_mSECONDS(10);                         
                        vs1003b_data=VS1003B_READ_COMMAND(VS1003B_reg_CLOCKF_address);//Should be=c000h
                        printf("\rCLOCKF=%x",vs1003b_data); 
                    break;
            }


            
            if(stop_flag<30)
            {        
                     
            printf(" - ON");
            
            P_RF13=0;

            //while(stop_flag==0);
            
            /*READ FROM VS1003B AND WRITE TO THE FILE, UNTILL microSD CAPACITY IS FULL, OR UNTILL THE KEY PRESSED*/
            stop_flag=0;    //Reset flag
            while(bytes_counter<check_size && stop_flag==0)
            {
                P_RF13=!P_RF13;
                //TIMER AND SIZE
                timer++;
                hours=timer / 3600;
                timer=timer-(hours * 3600);   //Decreament the hours from the count
                minutes=timer / 60;
                seconds=timer-(minutes * 60);//Decreament the minutes from the count
                printf("\rTIME (H.M.S): %d %d %d",hours,minutes,seconds);
                printf("\rSIZE OF FILE: %lu/%lu",bytes_counter,check_size);

                //WRITE THE FILE
                microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)
                    //i=0;
                    if(cluster_to_read==vs1003b_recording_wav_header_cluster)
                    {
                        sector_number=1;
                        microSD_temp_address_in_SECTORS++;
                    }
                    else
                    {
                        sector_number=0;   
                    }
                for(;sector_number<microSD_FAT32_Sectors_per_Cluster;sector_number++)     //Write all sectors in current cluster
                {

                    //P_RF13=!P_RF13;
                    //printf("\rvsector_number= %d",sector_number);

//PIC32MZ2048EFM100_delay_mSECONDS(50);
                    //HDAT1 register has the number of bytes that are ready to read
                    do
                    {
                        vs1003b_data=VS1003B_READ_COMMAND(VS1003B_reg_HDAT1_address);
                        PIC32MZ2048EFM100_delay_uSECONDS(100);
                    }
                    while(vs1003b_data < 256 || vs1003b_data>= 896); //wait until 512 bytes available
                    //printf("\r%d   %d,%d",vs1003b_data,sector_number,i);    //50 msec
                    //i++;
                    //PIC32MZ2048EFM100_delay_mSECONDS(50);
                        //printf("   saved");
                        vs1003b_recording_wav_block_counts=vs1003b_recording_wav_block_counts+2;

                        for(data_byte_number=16;data_byte_number<528;)
                        {
                            vs1003b_data=VS1003B_READ_COMMAND_FOR_RECORDING(VS1003B_reg_HDAT0_address);
                            //PIC32MZ2048EFM100_delay_uSECONDS(200);//380=1 sec
                            microSD_data[data_byte_number]=(vs1003b_data>>8);   //High byte
                            data_byte_number++;
                            microSD_data[data_byte_number]=(vs1003b_data);      //Low byte
                            data_byte_number++;
                        }
                    
                        microSD_CMD_24_WRITE_BLOCK(microSD_temp_address_in_SECTORS,512);            //Write current sector to microSD
                        microSD_temp_address_in_SECTORS++;
                        bytes_counter=bytes_counter+512;//20 msec
                }

                if(VS1003B_STOP_RECORDING==1)
                {
                    printf("\rRECORD MODE: STOPPED...");
                    stop_flag=1;   //STOP RECORDING...
                    microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(cluster_to_read,0x0fffffff);    //Mark the last cluster on FAT table with '0fffffffh'
                }
                else
                {
                    back_cluster=cluster_to_read;
                    cluster_to_read=microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(back_cluster);
                    microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(back_cluster,cluster_to_read);  //Write the cluster on FAT table with cluster number
                }
            };
            
            /*UPDATE THE FILE'S ROOT AND TOTAL CAPACITY ON microSD*/
            if(microSD_flag==microSD_CARD_NOT_ERROR)
            {
                microSD_ROOT_data[28]=bytes_counter;                             //LSB
                microSD_ROOT_data[29]=(bytes_counter>>8);
                microSD_ROOT_data[30]=(bytes_counter>>16);
                microSD_ROOT_data[31]=(bytes_counter>>24);                       //MSB

                bytes_counter=microSD_FAT32_CALCULATE_FILE_SIZE(bytes_counter);   //Calculate the file's size on disk after write
                microSD_capacity_used=microSD_capacity_used + bytes_counter;      //Updating the total microSD capacity

                /*CALCULATE FREE CAPACITY ON microSD*/
                microSD_capacity_free=microSD_capacity-microSD_capacity_used;
printf("\rfile_name = %s",keep_file_name);
                file_found_flag=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_name,microSD_WRITE_ROOT,0,keep_file_name,0); //Write the 'SD_ROOT_data[]' to the microSD (main ROOT)

                if(file_found_flag==0)                                                                  //File didn't found
                {
                    printf("\r\rCOULDN'T WRITE TO FILE!");
                }
            }
        }
        else
        {
                printf(" - FAILED TO RECORD");
        }
        
            return vs1003b_recording_wav_header_cluster;
        }
    }
}





