//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                       PIC32MZ2048EFM100 - microSD DRIVER - FAT32 - FILE ACTION - TOTAL files TOTAL size                  //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_TOTAL_FILES_AND_TOTAL_SIZE(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 file action TOTAL FILES AND TOTAL SIZE***  //////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_TOTAL_FILES_AND_TOTAL_SIZE(void)
{
    unsigned char check_first_character,lfn_root_counter,i,lfn_end_sign=0;
    unsigned int sector_number,first_char,place,a;
    unsigned long cluster_number,file_size,root_clusters_counter=0;
    unsigned long long file_size_big=0;

    if(microSD_CD==0 && microSD_flag==microSD_CARD_READY)
    {
        //CPU_STATUS_LEDS(SYSTEM_OPERATING);

        microSD_temp_address_in_SECTORS=microSD_FAT32_ROOT_and_DATA_Region_start;
        microSD_FAT32_number_of_FILES=0;
        microSD_FAT32_number_of_DELETED_FILES=0;
        microSD_capacity_used=0;                                                                            //Reset counter

        printf("\rFILE NAME      FILE SIZE");

        cluster_number=microSD_FAT32_ROOT_first_cluster;

        while(cluster_number!=0x0fffffff)                                                                   //Read all ROOT's clusters untill the last (0x0fffffff sign)
        {
            root_clusters_counter++;

            microSD_temp_address_in_SECTORS=cluster_number - 2;                                             //First cluster is '2' ('0' and '1' doesn't exist!)
            microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS * microSD_FAT32_Sectors_per_Cluster;
            microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_ROOT_and_DATA_Region_start;

            for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster;sector_number++)      //Read the cluster
            {
                microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);
                microSD_temp_address_in_SECTORS++;

                if(microSD_flag==microSD_CARD_ERROR)
                {
                    sector_number=microSD_FAT32_Sectors_per_Cluster;                                  //Error, so stop to search
                    cluster_number=0x0fffffff;                                                              //Error, so stop to search
                }
                else
                {
                    for(first_char=16;first_char<528;)                                                      //Read the sector
                    {
                        check_first_character=microSD_CHECK_FIRST_CHARACTER_NAME(microSD_data[first_char],microSD_data[first_char+11]);
                       
                        if(check_first_character==1)    //8.3 name
                        {
                            microSD_FAT32_number_of_FILES++;                                          //Count the files

                            file_size=microSD_data[first_char+28];                                          //LSB
                            file_size=(file_size + (microSD_data[first_char+29]<<8));
                            file_size=(file_size + (microSD_data[first_char+30]<<16));
                            file_size=(file_size + (microSD_data[first_char+31]<<24));

                            if(lfn_end_sign==1)
                            {
                                printf("\r%s   %lu bytes",new_file_name,file_size);                                                                                 
                                
                                lfn_end_sign=0; //Reset the flag for the 'main ROOT' of current LFN                            
                            }
                            else
                            {
                                printf("\r%c%c%c%c%c%c%c%c.%c%c%c   %lu bytes",microSD_data[first_char],microSD_data[first_char+1],microSD_data[first_char+2],microSD_data[first_char+3],microSD_data[first_char+4],microSD_data[first_char+5],microSD_data[first_char+6],microSD_data[first_char+7]
                                                                              ,microSD_data[first_char+8],microSD_data[first_char+9],microSD_data[first_char+10]
                                                                              ,file_size);
                            }
                            if(file_size!=0)
                            {
                                file_size_big=microSD_FAT32_CALCULATE_FILE_SIZE(file_size);
                                microSD_capacity_used=microSD_capacity_used + file_size_big;
                            }
                        }
                        /////////////////////////////////////////////////////////////////
                        if(check_first_character==3 || check_first_character==2)    //LFN name
                        {
                            if(check_first_character==3)
                            {
                                lfn_end_sign=0; //Reset the flag for the 'main ROOT' of current LFN
                                
                                lfn_root_counter=microSD_data[first_char] & 0x1f; //keep the number of roots only
                                
                                /*Reset the string that keeps the name of the file with '\0'*/
                                for(place=0;place<257;place++)
                                {
                                    new_file_name[place]='\0';
                                }
                            }
                            
                            a=first_char+1; //The start of the name on the ROOT (byte no.2)
                            place=(lfn_root_counter-1) * 13;    //Every LFN ROOT has 13 chars
                            
                            for(i=0;i<13;i++)
                            {
                                new_file_name[place]=microSD_data[a];   //Take the 13 chars from the ROOT 
                                place++;
                                a=a+2;
                                if(i==4)
                                {
                                    a=first_char+14;    
                                }
                                if(i==10)
                                {
                                    a=first_char+28;    
                                }                                
                            }
                            
                            lfn_root_counter--;                           
                            if(lfn_root_counter==0)
                            {
                                lfn_end_sign=1;
                            }
                            
                            if(check_first_character==3)
                            {
                                place=(lfn_root_counter) * 13;    //Every LFN ROOT has 13 chars
                                for(i=0;i<13;i++)
                                {
                                    if(new_file_name[place]==0x2e)  //Ascii .
                                    {  
                                        place++;
                                        i++;
                                        
                                        for(;i<13;i++)
                                        {
                                            a=microSD_CHECK_FIRST_CHARACTER_NAME(new_file_name[place],0x20);
                                            if(a==1)
                                            {
                                                place++;    
                                            }
                                            else
                                            {
                                                new_file_name[place]='\0';
                                                i=13;
                                            }  
                                        }
                                    }
                                    place++;
                                }
                            }
                        }                        
                        /////////////////////////////////////////////////////////////////
                        if(microSD_data[first_char]==0xe5 && microSD_data[first_char+1]==0xe5 && microSD_data[first_char+2]!=0xe5)    //For deleted files
                        {
                            microSD_FAT32_number_of_DELETED_FILES++;                                          //Count the deleted files

                            file_size=microSD_data[first_char+28];                                          //LSB
                            file_size=(file_size + (microSD_data[first_char+29]<<8));
                            file_size=(file_size + (microSD_data[first_char+30]<<16));
                            file_size=(file_size + (microSD_data[first_char+31]<<24));
                            
                            if(lfn_end_sign==1)
                            {
                                printf("\r(deleted) %s   %lu bytes",new_file_name,file_size);                                                                                 
                                
                                lfn_end_sign=0; //Reset the flag for the 'main ROOT' of current LFN                            
                            }
                            else
                            {
                                printf("\r(deleted) %c%c%c%c%c%c%c%c.%c%c%c   %lu bytes",microSD_data[first_char],microSD_data[first_char+1],microSD_data[first_char+2],microSD_data[first_char+3],microSD_data[first_char+4],microSD_data[first_char+5],microSD_data[first_char+6],microSD_data[first_char+7]
                                                                                        ,microSD_data[first_char+8],microSD_data[first_char+9],microSD_data[first_char+10]
                                                                                        ,file_size);
                            }
                            if(file_size!=0)
                            {
                                file_size_big=microSD_FAT32_CALCULATE_FILE_SIZE(file_size);
                                microSD_capacity_used=microSD_capacity_used + file_size_big;
                            }
                        }                        
                        /////////////////////////////////////////////////////////////////
                        if(microSD_data[first_char]==0x00)                                                  //The ROOT's end
                        {
                            first_char=528;                                                                 //To stop loop
                            sector_number=microSD_FAT32_Sectors_per_Cluster;                          //To stop loop
                        }

                        first_char=first_char+32;
                    }
                }
            }

            cluster_number=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_number);

            if(microSD_flag==microSD_CARD_ERROR && cluster_number==0x00000000 && cluster_number==0x00000001 && (cluster_number>=0x0ffffff0 || cluster_number<=0x0ffffff7))
            {
                cluster_number=0x0fffffff;                                                                  //To stop loop
            }
        }

        if(microSD_flag==microSD_CARD_NOT_ERROR)
        {
            file_size_big=root_clusters_counter * microSD_FAT32_Sectors_per_Cluster;                  //One ROOT cluster= sectors per cluster * 512
            file_size_big=file_size_big * 512;

            microSD_capacity_used=microSD_capacity_used + file_size_big;                                    //Add total ROOT bytes
        }

        /*CALCULATE FREE CAPACITY ON microSD*/
        microSD_capacity_free=microSD_capacity-microSD_capacity_used;

        printf("\rTOTAL FILES ON microSD: %lu",microSD_FAT32_number_of_FILES);
        printf("\rTOTAL deleted FILES ON microSD: %lu",microSD_FAT32_number_of_DELETED_FILES);
        printf("\rmicroSD CAPACITY: %llu / %llu FREE= %llu (bytes)",microSD_capacity_used,microSD_capacity,microSD_capacity_free);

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
