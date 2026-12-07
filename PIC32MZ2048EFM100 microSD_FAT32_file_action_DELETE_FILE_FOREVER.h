//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                         PIC32MZ2048EFM100 - microSD DRIVER - FAT32 - FILE ACTION - DELETE FILE FOREVER                   //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_DELETE_FILE_FOREVER(unsigned char delete_in_fat_table,unsigned long index);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action DELETE FILE***  ///////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_DELETE_FILE_FOREVER(unsigned char delete_in_fat_table,unsigned long index)
{
    /*IMPORTANT: this action delete the file, and can't be recoverd.
     (change the 3 first characters of the name to '0xe5' and change: ROOT + FAT table + DATA)*/
    
    unsigned char file_found_flag=0;
    unsigned long bytes_per_cluster,cluster_to_read=0;
    unsigned long long file_size=0;
    
    if(microSD_CD==0 && microSD_flag==microSD_CARD_NOT_ERROR)
    {
        //CPU_STATUS_LEDS(SYSTEM_OPERATING);
        
        file_found_flag=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_find_delete_file,microSD_READ_ROOT,index,0,microSD_MODE_write_LFN_ROOT);   //Read the ROOT of the file we want

        /*Now we have the cluster, sector and place on sector for the first LFN ROOT*/
//microSD_flag=microSD_CARD_ERROR;
//printf("\rmicroSD_FAT32_new_FILE_cluster=%lu",microSD_FAT32_new_FILE_cluster);
//printf("\rmicroSD_FAT32_new_FILE_address_sector=%lu",microSD_FAT32_new_FILE_address_sector);
//printf("\rmicroSD_FAT32_new_FILE_place=%d",microSD_FAT32_new_FILE_place);
//printf("\rLFN_first_ROOT=%d",LFN_first_ROOT);
//printf("\rvhjvcfhtxhtjctd=%d",((microSD_FAT32_new_FILE_place*32)+16));

        if(microSD_flag==microSD_CARD_NOT_ERROR)                         
        {
            /*FIND THE SIZE TO READ ALL THE BYTES OF THE FILE*/
            file_size=microSD_ROOT_data[28];                                                    //LSB
            file_size=(file_size + (microSD_ROOT_data[29]<<8));
            file_size=(file_size + (microSD_ROOT_data[30]<<16));
            file_size=(file_size + (microSD_ROOT_data[31]<<24));                                //MSB

            //////////////////////////////////////////////////////////////
            if(file_size!=0)
            {
                file_size=microSD_FAT32_CALCULATE_FILE_SIZE(file_size);                             //Calculate file size as FAT (in cluster)

                /*SAVE THE CHANGES ON THE GLOBAL VARIABLE*/
                microSD_capacity_used=microSD_capacity_used - file_size;
                microSD_capacity_free=microSD_capacity-microSD_capacity_used;
            }
            
            microSD_FAT32_number_of_DELETED_FILES--;
            
            /*For 'delete forever' normal - delete the file in FAT table, for 'delete forever' in 'RECOVER FILE' - DON'T delete in FAT table*/
            if(delete_in_fat_table==microSD_DELETE_in_FAT_TABLE)
            {            
                /*FIND ALL CLUSTERS OF THE FILE AND PUT '0000'*/
                bytes_per_cluster=microSD_FAT32_Sectors_per_Cluster * 512;

                /*FIND CURRENT CLUSTER NUMBER*/
                cluster_to_read=((microSD_ROOT_data[21]<<24) + (microSD_ROOT_data[20]<<16) + (microSD_ROOT_data[27]<<8) + microSD_ROOT_data[26]);

                while(file_size>0)                                                                  //Read the file to delete
                {
                    cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(cluster_to_read,0);

                    if(microSD_flag==microSD_CARD_NOT_ERROR)
                    {
                        file_size=file_size - bytes_per_cluster;
                    }
                    else
                    {
                        file_size=0;                                                                //Stop becuase of an error
                    }
                }
            }
            
            if(microSD_flag==microSD_CARD_NOT_ERROR)
            {
                if(file_found_flag==2)  //LFN name
                {
                    do
                    {
                        microSD_ROOT_data[0]=0xe5;
                        microSD_ROOT_data[1]=0xe5;
                        microSD_ROOT_data[2]=0xe5; 
//printf("\rcluster=%lu",microSD_FAT32_new_FILE_cluster);
//printf("sector=%lu",microSD_FAT32_new_FILE_address_sector);
//printf("place=%d",microSD_FAT32_new_FILE_place);
//printf("\rLFN_first_ROOT=%d",LFN_first_ROOT);                        
                        file_found_flag=microSD_FAT32_WRITE_LFN_ROOT();
                        if(file_found_flag==1)
                        {
                            LFN_first_ROOT--;
                            
                            if(LFN_first_ROOT>0)
                            {
                                microSD_FAT32_new_FILE_place++;
                                if(microSD_FAT32_new_FILE_place==16)
                                {
                                    microSD_FAT32_new_FILE_place=0;
                                    microSD_FAT32_new_FILE_address_sector++;
                                    if(microSD_FAT32_new_FILE_address_sector==microSD_FAT32_Sectors_per_Cluster)
                                    {
                                        microSD_FAT32_new_FILE_place=0;
                                        microSD_FAT32_new_FILE_address_sector=0;
                                        microSD_FAT32_new_FILE_cluster=microSD_FAT32_FIND_NEXT_CLUSTER(microSD_FAT32_new_FILE_cluster);
                                        if(microSD_flag==microSD_CARD_ERROR && microSD_FAT32_new_FILE_cluster==0x00000000 && microSD_FAT32_new_FILE_cluster==0x00000001 && (microSD_FAT32_new_FILE_cluster>=0x0ffffff0 || microSD_FAT32_new_FILE_cluster<=0x0ffffff7))
                                        {
                                            microSD_FAT32_new_FILE_cluster=0x0fffffff;                                                                          //To stop loop
                                        }
                                    }
                                }
                            }
                        }
                        else
                        {
                            LFN_first_ROOT=0;  //Stop because of an error   
                        }
                    }
                    while(LFN_first_ROOT>0);
                }
                
                /*When 3 first bytes are 'e5h' the file delete forever, delete the 'main ROOT'*/
                microSD_ROOT_data[2]=0xe5;
                
                microSD_FAT32_ROOT_ACTIONS(microSD_MODE_find_delete_file,microSD_WRITE_ROOT,index,0,0);    //Write the 'SD_ROOT_data[]' to the microSD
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
