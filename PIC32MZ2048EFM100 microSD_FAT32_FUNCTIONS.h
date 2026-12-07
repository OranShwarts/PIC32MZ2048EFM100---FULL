//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                     PIC32MZ2048EFM100 - microSD DRIVER - FAT32 FUNCTIONS                                 //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long long microSD_FAT32_CALCULATE_FILE_SIZE(unsigned long size);    //In bytes only!
unsigned long microSD_FAT32_FIND_NEXT_CLUSTER(unsigned long current_cluster);   //For ROOT and DATA clusters
unsigned char microSD_FAT32_ROOT_ACTIONS(unsigned char mode,unsigned char action,unsigned long index,unsigned char *name,unsigned char write_lfn);
unsigned char microSD_FAT32_WRITE_LFN_ROOT(void);
unsigned long microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(unsigned long current_cluster,unsigned long data);
unsigned long microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(unsigned long except_cluster);
unsigned char microSD_FAT32_CALCULATE_CHECKSUM_LFN(unsigned char *new_name);
unsigned char microSD_FAT32_TRANSFORM_ASCII_CHECKSUM_LFN(unsigned char data);
unsigned char microSD_FAT32_CREATE_A_FILE(unsigned char mode_of_the_file,unsigned char mode,unsigned long index,unsigned char *name);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 CALCULATE FILE SIZE***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long long microSD_FAT32_CALCULATE_FILE_SIZE(unsigned long size)
{
    unsigned int bytes_per_cluster;
    unsigned long total=0,number_of_clusters;

    bytes_per_cluster=microSD_FAT32_Sectors_per_Cluster * 512;

    number_of_clusters=(size / bytes_per_cluster) + 1;  //Divide the size of the file to clusters

    while(number_of_clusters>0)
    {
        total=total + bytes_per_cluster;

        number_of_clusters--;
    }

    return total;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 FIND NEXT CLUSTER***  ///////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long microSD_FAT32_FIND_NEXT_CLUSTER(unsigned long current_cluster)
{
    unsigned long next_cluster='\0',fat_sector;

    fat_sector=current_cluster / 128;                                                   //Every cluster is 4 bytes on FAT table so: 512 bytes/4=128

    microSD_temp_address_in_SECTORS=microSD_FAT32_FAT_Region_start + fat_sector;  //Adrress of the 4 bytes of current cluster

    microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);

    if(microSD_flag==microSD_CARD_NOT_ERROR)
    {
        for(;fat_sector>0;fat_sector--)
        {
            current_cluster=current_cluster - 128;                                      //Every sector has 128 'clusters'
        }

        current_cluster=current_cluster * 4;                                            //Every cluster is 4 bytes on FAT table
        
        next_cluster=((microSD_data[current_cluster+19]<<24) + (microSD_data[current_cluster+18]<<16) + (microSD_data[current_cluster+17]<<8) + microSD_data[current_cluster+16]);    //'next_cluster' can be between 0x0002 to 0xffef
    }

    return next_cluster;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 ROOT ACTIONS***  ////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_ROOT_ACTIONS(unsigned char mode,unsigned char action,unsigned long index,unsigned char *name,unsigned char write_lfn)
{
    unsigned int sector_number,first_char,place,mach_ans=1,a;
    unsigned char check_first_character,file_flag=0,byte_number,lfn_root_counter,i,lfn_end_sign=0,name_mode=0,root_counter=0;
    unsigned long file_counter=0,file_delete_counter=0,cluster_number,cluster_number_keep;
    unsigned long long root_capacity;
    
    if(mode==microSD_MODE_check_NEW_name)
    {
        check_first_character=microSD_CHECK_FIRST_CHARACTER_NAME(name[0],0x20);
        if(check_first_character==0)
        {
            file_flag=1;                                                //Error
        }
    }

    if(mode==microSD_MODE_empty_ROOT)
    {
        microSD_FAT32_new_FILE_cluster=0;                               //Reset
        microSD_FAT32_new_FILE_address_sector=0;                        //Reset
        microSD_FAT32_new_FILE_place=0;                           //Reset
    }

    cluster_number=microSD_FAT32_ROOT_first_cluster;

    if(file_flag==0)                                                    //When mode='microSD_MODE_check_NEW_name', don't do this loop if the first character is wrong (upstairs)
    {
        while(cluster_number!=0x0fffffff)                               //Read all ROOT's clusters untill the last (0x0fffffff sign)
        {
            microSD_temp_address_in_SECTORS=cluster_number - 2;         //First cluster is '2' ('0' and '1' doesn't exist!)
            microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS * microSD_FAT32_Sectors_per_Cluster;
            microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_ROOT_and_DATA_Region_start;

            for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster;sector_number++)    //Read the cluster
            {
                microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);
                microSD_temp_address_in_SECTORS++;

                if(microSD_flag==microSD_CARD_ERROR)
                {
                    sector_number=microSD_FAT32_Sectors_per_Cluster;                              //Error, so stop to search
                    cluster_number=0x0fffffff;                                                          //Error, so stop to search
                }
                else
                {
                    //if(mode==microSD_MODE_empty_ROOT && cluster_number==microSD_FAT32_ROOT_first_cluster && sector_number==0)    //Don't check ROOT no.0 ,ROOT no.1 and ROOT no.2
                    //{
                    //    first_char=16 + 32 + 32 + 32;
                    //}
                    //else
                    //{
                        first_char=16;
                    //}
                
                    for(;first_char<528;)                                                               //Read the sector
                    {//printf("\rname_mode = %d",name_mode);
                        ///////////////////////////////////////////////For search for ROOT (read) and write to ROOT, by index or by name and for creating a new file
                        if(mode==microSD_MODE_index || mode==microSD_MODE_name || mode==microSD_MODE_check_NEW_name || mode==microSD_MODE_find_delete_file)
                        {
                            check_first_character=microSD_CHECK_FIRST_CHARACTER_NAME(microSD_data[first_char],microSD_data[first_char+11]);
                            //printf("\rcheck_first_character = %d",check_first_character);
                            if(check_first_character==1 || check_first_character==2 || check_first_character==3 || mode==microSD_MODE_find_delete_file)
                            {
                                /////////////////////////////////////////////////////////////////
                                if(check_first_character==3 || check_first_character==2)    //LFN name
                                {
                                    name_mode=1;    //LFN name
                                    
                                    if(check_first_character==3)
                                    {
                                        lfn_end_sign=0; //Reset the flag for the 'main ROOT' of current LFN
                                
                                        lfn_root_counter=microSD_data[first_char] & 0x1f; //keep the number of roots only
                                        
                                        /*Reset the string that keeps the name of the file with '\0'*/
                                        for(place=0;place<257;place++)
                                        {
                                            new_file_name[place]='\0';
                                        } 
                                        
                                        if(write_lfn==microSD_MODE_write_LFN_ROOT)
                                        {
                                            microSD_FAT32_new_FILE_cluster=cluster_number;          //Point to the current cluster
                                            microSD_FAT32_new_FILE_address_sector=sector_number;    //Point to the sector we found available ROOT
                                            microSD_FAT32_new_FILE_place=(first_char-16) / 32;      //Point to the place on current sector (every sector has 16 ROOTs)  
                                            LFN_first_ROOT=lfn_root_counter;
                                        }
                                    }
                            
                                    a=first_char+1; //The start of the name on the ROOT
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
                                        lfn_end_sign=2; //Sign as '2' so on the next round we read/write the ROOT (on the 'main ROOT')
                                    }
                            
                                    /*We search for '.' and than check where the kind of the file ends*/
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
                                if(check_first_character==1 && lfn_end_sign==2) //Do only if we on the 'main ROOT' after reading the lfn ROOTs
                                {
                                    lfn_end_sign=1;
                                    
                                    if(write_lfn==microSD_MODE_check_LFN_main_ROOT)
                                    {
                                        name_mode=0;    //Even that this name is LFN, sign as 8.3 name to check the 'main ROOT'   
                                    }
                                }
                                if((check_first_character==1 || mode==microSD_MODE_find_delete_file) && name_mode==0)   //8.3 name
                                {
                                    lfn_end_sign=1;  
                                }
                                if(check_first_character==0 && mode==microSD_MODE_find_delete_file && name_mode==1 && lfn_end_sign==2)   //LFN name
                                {
                                    lfn_end_sign=1;  
                                }
                                /*MAKES ERROR!!!*/
                                //if(check_first_character==1 && name[11]=='\0')
                                //{
                                //    lfn_end_sign=1;
                                //    name_mode=0;
                                //}
                                /////////////////////////////////////////////////////////////////
                                /*We come here only if we found a 8.3 ROOT correct or LFN ROOT correct*/                                
                                if(mode==microSD_MODE_index && lfn_end_sign==1)
                                {
                                    file_counter++;                                                     //Count the files
                                }
                                if((mode==microSD_MODE_name || mode==microSD_MODE_check_NEW_name) && lfn_end_sign==1)
                                {
                                    if(name_mode==0)    //8.3 name
                                    {
                                        for(byte_number=0;byte_number<11;byte_number++)                     //Copy the 11 characters of the 'name' from the ROOT
                                        {
                                            new_file_name[byte_number]=microSD_data[first_char+byte_number];
                                        }
                                        new_file_name[byte_number]='\0';
                                    }
                                    
                                    mach_ans=strcmp(name,new_file_name);                                     //Compare the strings to find a mach
                                    //printf("\rmach_ans=%d",mach_ans);
                                    if(name_mode==1)    //LFN name
                                    {
                                        if(mach_ans==-255 || mach_ans==0)
                                        {
                                            mach_ans=0; //Match    
                                        }
                                        else
                                        {
                                            mach_ans=1; //Not match    
                                        }                                    
                                    
                                        /*If the name that we check is LFN we have to check the 'main ROOT' also*/
                                        if(mach_ans==1 && mode==microSD_MODE_check_NEW_name)
                                        {
                                            for(byte_number=0;byte_number<11;byte_number++)                     //Copy the 11 characters of the 'name' from the ROOT
                                            {
                                                new_file_name[byte_number]=microSD_data[first_char+byte_number];
                                            }
                                            new_file_name[byte_number]='\0';
                                  
                                            mach_ans=strcmp(name,new_file_name);                                     //Compare the strings to find a mach ('main ROOT')                                    
                                            //printf("\rmach_ans=%d",mach_ans);
                                        }
                                    }
                                }
                                if(mode==microSD_MODE_find_delete_file && microSD_data[first_char]==0xe5 && microSD_data[first_char+1]==0xe5 && microSD_data[first_char+2]!=0xe5 && lfn_end_sign==1)
                                {
                                    file_delete_counter++;    
                                }

                                if((mode==microSD_MODE_index && file_counter==index) || (mode==microSD_MODE_name && mach_ans==0) || (mode==microSD_MODE_check_NEW_name && mach_ans==0) || (mode==microSD_MODE_find_delete_file && file_delete_counter==index))                                                   
                                {
                                    switch(action)
                                    {
                                        case microSD_READ_ROOT:
                                            for(place=0;place<32;place++)
                                            {
                                                microSD_ROOT_data[place]=microSD_data[first_char];                  //Save only the ROOT we want to arr (32 bytes)
                                                first_char++;                                                       //Increment to the next byte in ROOT
                                            }
                                            if(mode!=microSD_MODE_find_delete_file && microSD_ROOT_data[0]==0xe5 && microSD_ROOT_data[1]==0xe5)    //If delete file or delete file forever
                                            {
                                                file_flag=3;    //Don't do any action!   
                                            }
                                            break;
                                        case microSD_WRITE_ROOT:
                                            for(place=0;place<32;place++)
                                            {
                                                microSD_data[first_char]=microSD_ROOT_data[place];                  //Save only the ROOT we want to arr (32 bytes)
                                                first_char++;                                                       //Increment to the next byte in ROOT
                                            }

                                            /*WRITE THE ROOT TO THE microSD*/
                                            microSD_temp_address_in_SECTORS--;
                                            microSD_CMD_24_WRITE_BLOCK(microSD_temp_address_in_SECTORS,512);
                                            break;
                                    }

                                    first_char=528;                                                                 //To stop loop
                                    sector_number=microSD_FAT32_Sectors_per_Cluster;                          //To stop loop
                                    cluster_number=0x0fffffff;                                                      //To stop loop

                                    if(file_flag!=3 && name_mode==0)    //8.3 name
                                    {
                                        file_flag=1;                                                                   //To indicates that we found the file
                                    }
                                    if(file_flag!=3 && name_mode==1)    //LFN name
                                    {
                                        name_mode=0;   //8.3 name
                                        file_flag=2;                                                                    //To indicates that we found the file
                                    }                                    
                                }
                            }

                            if(lfn_end_sign==1)
                            {
                                name_mode=0;    //Reset after reading a 8.3 name or a LFN name (+'main ROOT')
                            }
                            
                            if(microSD_data[first_char]==0x00 && (file_counter!=index || mach_ans!=0))              //The ROOT's end, and didn't found the file
                            {
                                first_char=528;                                                                     //To stop loop
                                sector_number=microSD_FAT32_Sectors_per_Cluster;                              //To stop loop
                            }
                        }

                        ///////////////////////////////////////////////For search for space for 8.3/LFN ROOT
                        if(mode==microSD_MODE_empty_ROOT)
                        {
                            /*Search all the ROOTs for free space as 'LFN_ROOT_count' and return cluster+sector+place*/
                            if(microSD_data[first_char]==0x00 || (microSD_data[first_char]==0xe5 && microSD_data[first_char+1]==0xe5 && microSD_data[first_char+2]==0xe5))  //Ascii of '00' (available) or 3 'e5h' - delete forever
                            {   
                                if(root_counter==0)   //Start to count from now and save the place 
                                {
                                    microSD_FAT32_new_FILE_cluster=cluster_number;          //Point to the current cluster
                                    microSD_FAT32_new_FILE_address_sector=sector_number;    //Point to the sector we found available ROOT
                                    microSD_FAT32_new_FILE_place=(first_char-16) / 32;      //Point to the place on current sector (every sector has 16 ROOTs)
                                }
                                
                                root_counter++;   //Count the ROOTs availables
                               
                                if(root_counter==LFN_ROOT_count)
                                {
                                    first_char=528;                                                                     //To stop loop
                                    sector_number=microSD_FAT32_Sectors_per_Cluster;                              //To stop loop
                                    cluster_number=0x0fffffff;                                                          //To stop loop

                                    file_flag=1;                                                                        //To indicates that we found empty ROOT    
                                }
                            }
                            else
                            {
                                root_counter=0; //Reset the counter for the next time   
                            }
                        }
                        
                        first_char=first_char+32;                                                                   //Increament to the next ROOT                  
                    }
                }
            }

            cluster_number_keep=cluster_number; //Save the current cluster number if we have to make a new ROOT cluster
            
            if(cluster_number!=0x0fffffff)                                                                          //Find the next cluster, except when we did found the file we searched for
            {
                cluster_number=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_number);
            }

            if(microSD_flag==microSD_CARD_ERROR && cluster_number==0x00000000 && cluster_number==0x00000001 && (cluster_number>=0x0ffffff0 || cluster_number<=0x0ffffff7))
            {
                cluster_number=0x0fffffff;                                                                          //To stop loop
            }
        }
    }
    ///////////////////////////////////////////////
    //If all the ROOT's clusters are full:
    if(mode==microSD_MODE_empty_ROOT && file_flag==0)                                                               //We didn't found empty space on current ROOT cluster
    {
        //cluster_number=microSD_FAT32_new_FILE_cluster;                                                              //Save the last ROOT cluster
        
        microSD_FAT32_new_FILE_cluster=microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(0);

        if(microSD_FAT32_new_FILE_cluster==0)
        {
            file_flag=0;                                                                                            //No empty cluster
        }
        else
        {
            file_flag=1;                                                                                            //There is free space for a new ROOT

            /*Update the FAT table with the new ROOT cluster*/
            microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(cluster_number_keep,microSD_FAT32_new_FILE_cluster);             //Write the last cluster on FAT table
            microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(microSD_FAT32_new_FILE_cluster,0x0fffffff);                 //Write the new cluster on FAT table
            
            /*If the LFN name devided to 2 clusters, we start from cluster #1 and continue to cluster #2*/       
            if(root_counter<LFN_ROOT_count && root_counter>0) 
            {
                microSD_FAT32_new_FILE_cluster=cluster_number_keep;                                                      //Save the cluster #1
            }

            root_capacity=microSD_FAT32_Sectors_per_Cluster * 512;                                            //One ROOT cluster= sectors per cluster * 512
            microSD_capacity_used=microSD_capacity_used + root_capacity;                                            //Add total ROOT bytes
            microSD_capacity_free=microSD_capacity-microSD_capacity_used;
        }
    }

    return file_flag;   //LFN sign as '2', 8.3 sign as '1', if '0'-file didn't found, if '3' the file is delete or delete forever
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 ROOT ACTIONS***  ////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_WRITE_LFN_ROOT(void)
{
    unsigned char file_flag=0;
    unsigned int place,first_char;
    
    if(microSD_FAT32_new_FILE_cluster!=0x0fffffff)                               //Read all ROOT's clusters untill the last (0x0fffffff sign)
    {
        microSD_temp_address_in_SECTORS=microSD_FAT32_new_FILE_cluster - 2;         //First cluster is '2' ('0' and '1' doesn't exist!)
        microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS * microSD_FAT32_Sectors_per_Cluster;
        microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_ROOT_and_DATA_Region_start;
        microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_new_FILE_address_sector;
        
        microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512); //Upload the ROOT

        if(microSD_flag!=microSD_CARD_ERROR)
        {
            first_char=(microSD_FAT32_new_FILE_place*32)+16;
            
            for(place=0;place<32;place++)
            {
                microSD_data[first_char]=microSD_ROOT_data[place];                  //Save only the ROOT we want to arr (32 bytes)
                //printf("%c |",microSD_ROOT_data[place]);
                first_char++;                                                       //Increment to the next byte in ROOT
            }

            microSD_CMD_24_WRITE_BLOCK(microSD_temp_address_in_SECTORS,512);
                    
            if(microSD_flag!=microSD_CARD_ERROR)
            {
                file_flag=1;    //Sign as the current LFN ROOT has written
            }
            else
            {
                file_flag=0;    //Error
            }                
        }
        else
        {
            file_flag=0;    //Error
        }          
    }
//printf("\rfile_flag=%d",file_flag);
    return file_flag;   //LFN sign as '1', if '0'-file didn't found
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 FIND NEXT CLUSTER AND REWRITE***  ///////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(unsigned long current_cluster,unsigned long data)
{
    unsigned long next_cluster='\0',fat_sector;

    fat_sector=current_cluster / 128;                                                   //Every cluster is 4 bytes on FAT table so: 512 bytes/4=128

    microSD_temp_address_in_SECTORS=microSD_FAT32_FAT_Region_start + fat_sector;  //Adrress of the 4 bytes of current cluster

    microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);

    if(microSD_flag==microSD_CARD_NOT_ERROR)
    {
        for(;fat_sector>0;fat_sector--)
        {
            current_cluster=current_cluster - 128;                                      //Every sector has 128 'clusters'
        }

        current_cluster=current_cluster * 4;                                            //Every cluster is 4 bytes on FAT table

        next_cluster=((microSD_data[current_cluster+19]<<24) + (microSD_data[current_cluster+18]<<16) + (microSD_data[current_cluster+17]<<8) + microSD_data[current_cluster+16]);  //'next_cluster' can be between 0x0002 to 0xffef

        microSD_data[current_cluster+16]=data;                                          //LSB
        data=(data>>8);                         microSD_data[current_cluster+17]=data;
        data=(data>>8);                         microSD_data[current_cluster+18]=data;
        data=(data>>8);                         microSD_data[current_cluster+19]=data;  //MSB

        microSD_CMD_24_WRITE_BLOCK(microSD_temp_address_in_SECTORS,512);                //Rewrite the sector including the NEW 2 bytes
    }

    return next_cluster;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 FIND EMPTY CLUSTER ON FAT TABLE***  /////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(unsigned long except_cluster)
{
    unsigned int sector_number,FAT_first_byte;
    unsigned long FAT_Region_size,cluster_number=0;

    microSD_temp_address_in_SECTORS=microSD_FAT32_FAT_Region_start;

    FAT_Region_size=microSD_FAT32_FAT_Region_size / microSD_FAT32_Number_of_FAT_copies;

    for(sector_number=0;sector_number<FAT_Region_size;sector_number++)                          //Do this loop as FAT's sectors number
    {
        microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);
        microSD_temp_address_in_SECTORS++;                                                      //Adress to the next sector

        if(microSD_flag==microSD_CARD_ERROR)
        {
            sector_number=FAT_Region_size;                                                      //Error, so stop to search
        }
        else                                                                                    //Check the current sector in ROOT
        {
            for(FAT_first_byte=16;FAT_first_byte<528;)
            {
                /*Calculate the cluster number we check now*/
                cluster_number=sector_number * 128;                                         //Every sector on FAT has 128 'fat's' (each 4 bytes)
                cluster_number=cluster_number + ((FAT_first_byte - 16) / 4);

                if(cluster_number!=except_cluster)
                {
                    if( microSD_data[FAT_first_byte]==0x00 && microSD_data[FAT_first_byte+1]==0x00 && microSD_data[FAT_first_byte+2]==0x00 && microSD_data[FAT_first_byte+3]==0x00) //Ascii of '00000000' - available
                    {
                        FAT_first_byte=528;                                                         //To stop loop
                        sector_number=FAT_Region_size;                                              //To stop loop
                    }
                    else
                    {
                        cluster_number=0;
                    }
                }

                FAT_first_byte=FAT_first_byte+4;
            }
        }
    }

    return cluster_number;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 FIND EMPTY CLUSTER ON FAT TABLE***  /////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_CALCULATE_CHECKSUM_LFN(unsigned char *new_name)
{
    unsigned char sum=0,arr[13],temp[13],sign;
    unsigned int place,i;
    unsigned long number=1,keep;
    
    /*Take the first 8 bits from the name of the file*/
    for(place=0;place<6;place++)
    {
        arr[place]=new_name[place];

        arr[place]=microSD_FAT32_TRANSFORM_ASCII_CHECKSUM_LFN(arr[place]);  //Transforn the ascii
    }
    arr[6]='~';
    arr[7]='1';
    
    /*Find the end of the name*/
    place=0;
    do
    {
        place++;
    }
    while(new_name[place]!='\0');   //End of the string
    
    /*Write the kind of the file*/
    arr[8]=new_name[place-3];
    arr[8]=microSD_FAT32_TRANSFORM_ASCII_CHECKSUM_LFN(arr[8]);  //Transform the ascii
    arr[9]=new_name[place-2];
    arr[9]=microSD_FAT32_TRANSFORM_ASCII_CHECKSUM_LFN(arr[9]);  //Transform the ascii
    arr[10]=new_name[place-1];
    arr[10]=microSD_FAT32_TRANSFORM_ASCII_CHECKSUM_LFN(arr[10]);  //Transform the ascii    
    
    /*We copy the name from 'arr[]' to 'temp[]' to make the changes (number of the file)*/
    //printf("\r");                    
    for(place=0;place<11;place++)
    {
        temp[place]=arr[place]; //Copy
        //printf("%c ,",temp[place]);                             
    }
    
    temp[place]='\0'; //Sign as the end of the string

    /*Check if there is already a file with the same name (8.3 file format or LFN (read the 'main ROOT'))*/
    do
    {
        place=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_check_NEW_name,0,0,temp,microSD_MODE_check_LFN_main_ROOT);    //Checking the name we entered
        //printf("\rplace=%d",place);
        /*If place=0 - no such name, if place=1 - there is already such name*/
        if(place==1)
        {
            number++;
            //printf("\r");                            
            //printf("number=%lu     ",number);        
            keep=number;
            sign=0; //Reset the place for every count
            /*The number is 0 between 999,999*/
            temp[2]=(keep/100000)+0x30;   keep=keep%100000;  if(sign==0 && temp[2]!=0x30){sign=1;}   
            temp[3]=(keep/10000)+0x30;    keep=keep%10000;   if(sign==0 && temp[3]!=0x30){sign=2;}           
            temp[4]=(keep/1000)+0x30;     keep=keep%1000;    if(sign==0 && temp[4]!=0x30){sign=3;}            
            temp[5]=(keep/100)+0x30;      keep=keep%100;     if(sign==0 && temp[5]!=0x30){sign=4;}     
            temp[6]=(keep/10)+0x30;       keep=keep%10;      if(sign==0 && temp[6]!=0x30){sign=5;}     
            temp[7]=(keep)+0x30;                             if(sign==0 && temp[7]!=0x30){sign=6;}      
                         
            //printf("%d ",temp[2]);
            //printf("%d ",temp[3]); 
            //printf("%d ",temp[4]); 
            //printf("%d ",temp[5]); 
            //printf("%d ",temp[6]); 
            //printf("%d",temp[7]);
        }
        if(place==0 && number==1)   //If there isn't a file with the name on 'arr'
        {
            sign=11;
        }
        
        //printf("\rsign=%d",sign);
    
        /*Now rewrite the 'arr[]' with the correct number of file*/
        for(i=0;i<sign;i++)
        {
            temp[i]=arr[i];     //Take the name of the file
        }
        temp[i]='~';            //Put the ascii sign ~
        
        //printf("\r");                    
        //for(i=0;i<11;i++)
        //{
        //    printf("%c ,",temp[i]);
        //}
    }
    while(place==1 && number<=999999);
    
    /*Now rewrite the 'arr[]' with the correct number of file*/
    for(place=0;place<sign;place++)
    {
        new_file_name[place]=arr[place];    //Take the name of the file
    }
    new_file_name[place]='~';               //Put the ascii sign ~
    place++;
    for(;place<11;place++)
    {
        new_file_name[place]=temp[place];   //Take the number of the file
    }    
    
    printf("\rnew_file_name=");                    
    for(place=0;place<11;place++)
    {
        printf("%c ,",new_file_name[place]);
    }
    
    /*We calculate the checksum of the name (this action was taken from the internet!)*/
    for(place=0;place<11;place++) 
    {
        sum=(sum >> 1) + ((sum & 1) << 7);  /* Rotate */
        sum=sum+new_file_name[place];                       /* add next name byte */
    } 
    printf("\rsum=%x",sum);
    
    return sum; //Return the checksum ('sum') + the name for the 'main ROOT' ('new_file_name[]')
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 FIND EMPTY CLUSTER ON FAT TABLE***  /////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_TRANSFORM_ASCII_CHECKSUM_LFN(unsigned char data)
{
    if(data>='a' && data<='z')
    {
        data=data-0x20;  
    }
    else
    {
        if(data<'0' || data>'9' && data<'A' || data>'Z')
        {
            data='_';
        }
    }

    return data;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 FIND EMPTY CLUSTER ON FAT TABLE***  /////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_CREATE_A_FILE(unsigned char mode_of_the_file,unsigned char mode,unsigned long index,unsigned char *name)
{
    signed int data_byte_number,keep_number;
    unsigned int number_of_chars;
    unsigned char file_found_flag=1,check_ans=0,file_name_arr[257]="\0",file_main_root[34]="\0",lfn_place,checksum,file_flag,lfn_end_sign,check_first_character;
    unsigned int place;

    if(mode_of_the_file==microSD_action_CHANGE_THE_NAME || mode_of_the_file==microSD_action_RECOVER_A_FILE)
    {
        /*Read and upload the ROOT of the file, and keep it in 'microSD_ROOT_data[]'*/
        if(mode_of_the_file==microSD_action_CHANGE_THE_NAME)
        {
            switch(mode)
            {
                case microSD_MODE_index:    file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,index,0,0); break;  //Read the ROOT of the file we want
                case microSD_MODE_name:     file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,0,name,0);  break;  //Read the ROOT of the file we want
            }
        }
        if(mode_of_the_file==microSD_action_RECOVER_A_FILE)
        {
            file_found_flag=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_find_delete_file,microSD_READ_ROOT,index,0,0); //Read the ROOT of the file we want   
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
            printf("\rTHE ORIGINAL FILE:");
            /*Save the 'main ROOT' data*/
            for(data_byte_number=0;data_byte_number<32;data_byte_number++)
            {
                file_main_root[data_byte_number]=microSD_ROOT_data[data_byte_number];
                printf("%c |",file_main_root[data_byte_number]);
            }
        }
    }
    
    if(file_found_flag==1 || file_found_flag==2)
    {
        /*Get the file name + check if there is a file with the same name*/
        switch(mode_of_the_file)
        {
            case microSD_action_CREATE_A_NEW_FILE:  printf("\rPLEASE ENTER NAME FOR THE NEW FILE:\r");          break;
            case microSD_action_CHANGE_THE_NAME:    printf("\rPLEASE ENTER NEW NAME FOR THE FILE:\r");          break;
            case microSD_action_RECOVER_A_FILE:     printf("\rPLEASE ENTER NAME FOR THE RECOVERED FILE:\r");    break;            
        }       
        
        do    
        {
            check_ans=0;    //Reset
            
            for(data_byte_number=0;data_byte_number<255 && check_ans==0;data_byte_number++)  
            {
                do
                {
                    file_name_arr[data_byte_number]=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
                }
                while(file_name_arr[data_byte_number]=='\0'); 
                
                check_first_character=microSD_CHECK_FIRST_CHARACTER_NAME(file_name_arr[data_byte_number],0x20);
                if(check_first_character==0)    //Error - the character is one of the unwanted list
                {
                    printf("\rA file name can't have this sign!");
                    data_byte_number--; //Decrease by one place                    
                    file_name_arr[data_byte_number+1]='\0'; //End string just for print!
                    printf("\r%s",file_name_arr);                                                
                }
                else
                {
                    switch(file_name_arr[data_byte_number])
                    {
                        case 8:     //'8'-'BACK SPACE' on pc keyboard (ascii)!
                            data_byte_number=data_byte_number-2; //Decrease by one place
                            file_name_arr[data_byte_number+1]='\0'; //End string just for print!
                            printf("\r%s",file_name_arr);
                            break;
                        case 13:    //'13'-'ENTER' on pc keyboard (ascii)!
                            file_name_arr[data_byte_number]='\0';   //End of the string
                            check_ans=1;    //Stop
                            break;
                    }   
                }
            }        
           
            data_byte_number--; //Decrease by 1 to get the real number of characters (because of the loop)
            printf("\rdata_byte_number=%d",data_byte_number);
            keep_number=data_byte_number;
            if(data_byte_number<12) //If smaller than 8.3
            {
                printf("\rERROR: You entered too short name!");
                switch(mode_of_the_file)
                {
                    case microSD_action_CREATE_A_NEW_FILE:  printf("\rPLEASE ENTER NAME FOR THE NEW FILE:\r");          break;
                    case microSD_action_CHANGE_THE_NAME:    printf("\rPLEASE ENTER NEW NAME FOR THE FILE:\r");          break;
                    case microSD_action_RECOVER_A_FILE:     printf("\rPLEASE ENTER NAME FOR THE RECOVERED FILE:\r");    break;            
                }  
            }
            else
            {
                if(data_byte_number==12) //If 8.3 name, rotat the kind of the file 3 bits to left, we don't need the '.'
                {
                    file_name_arr[8]=file_name_arr[9];
                    file_name_arr[9]=file_name_arr[10];
                    file_name_arr[10]=file_name_arr[11]; 
                    file_name_arr[11]='\0';
                    
                    for(place=0;place<11;place++)   //Convert the characters of the name to big ABC
                    {
                        //file_name_arr[place]=microSD_FAT32_TRANSFORM_ASCII_CHECKSUM_LFN(file_name_arr[place]);
                        if(file_name_arr[place]>='a' && file_name_arr[place]<='z')
                        {
                            file_name_arr[place]=file_name_arr[place]-0x20;  
                        }
                    }                    
                    printf("\rfile_name_arr=%s",file_name_arr); 
                }

                check_ans=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_check_NEW_name,0,0,file_name_arr,0);    //Checking the name we entered
                if(check_ans==1 || check_ans==2)
                {
                    printf("\rERROR! YOUR FILE'S NAME IS ALREADY EXIST!");
                    switch(mode_of_the_file)
                    {
                        case microSD_action_CREATE_A_NEW_FILE:  printf("\rPLEASE ENTER NAME FOR THE NEW FILE:\r");          break;
                        case microSD_action_CHANGE_THE_NAME:    printf("\rPLEASE ENTER NEW NAME FOR THE FILE:\r");          break;
                        case microSD_action_RECOVER_A_FILE:     printf("\rPLEASE ENTER NAME FOR THE RECOVERED FILE:\r");    break;            
                    } 
                }
            }
        }
        while(check_ans==1 || check_ans==2);
        /*We have the new name for the file*/
                
        /*Search for free space, as the number of ROOTs need*/
        if(data_byte_number==12) //If 8.3 name
        {
            LFN_ROOT_count=1;   //Use 1 ROOT only
        }
        else    //LFN name (calculate)
        {
            LFN_ROOT_count=data_byte_number/13;    //In LFN name every ROOT has 13 characters
            check_ans=data_byte_number%13;
            if(check_ans>0)
            {
                LFN_ROOT_count=LFN_ROOT_count+2;    //'2' = the 'sheherit' + 'main ROOT'   
            }
            else
            {
                LFN_ROOT_count++;    //+ 'main ROOT'                  
            }
            
            number_of_chars=data_byte_number - ((LFN_ROOT_count - 2) * 13);   //Calculate the number of characters left for the last ROOT (decreas the 'main ROOT'+last ROOT)
            if(number_of_chars<13)
            {
                data_byte_number++; //One more character ADD to the name we entered
                file_name_arr[data_byte_number]=0x00;
                number_of_chars++;  
            }
            printf("\rnumber_of_chars=%d/data_byte_number=%d",number_of_chars,data_byte_number);        
        }
        printf("\rLFN_ROOT_count=%d",LFN_ROOT_count);         
        
        /*Now search*/
        check_ans=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_empty_ROOT,0,0,0,0);
        /*We get the START of the free space: cluster + sector + place*/

        if(LFN_ROOT_count==1)
        {
            LFN_ROOT_count=0;   //Sign the 8.3 name as '0'
        }
        
        if(check_ans==1)    //There is a free space
        {
            printf("\rTHERE IS A FREE SPACE!");
  
            /*Now write the new file name*/
            if(microSD_flag==microSD_CARD_NOT_ERROR)                         
            {                          
                if(LFN_ROOT_count>1)  //LFN name
                {
                    printf("\rYOU ENRETED A LFN NAME!");

                    /*Make the checksum for the 'main ROOT'*/
                    checksum=microSD_FAT32_CALCULATE_CHECKSUM_LFN(file_name_arr);
                    
                    LFN_ROOT_count--;   //Decrease the 'main ROOT'
                    
                    for(lfn_place=LFN_ROOT_count;lfn_place>0 && microSD_FAT32_new_FILE_cluster!=0x0fffffff;lfn_place--)
                    {                                               
                        if(lfn_place==LFN_ROOT_count)   //For the first ROOT, first character (the end of the name)
                        {
                            microSD_ROOT_data[0]=0x40;
                            if(number_of_chars>0)
                            {
                                lfn_end_sign=1;
                            }
                            else
                            {
                                lfn_end_sign=0;   
                            }
                        }
                        else
                        {
                            microSD_ROOT_data[0]=0x00;
                            lfn_end_sign=0;
                        }
                        
                        microSD_ROOT_data[0]=microSD_ROOT_data[0]+lfn_place;
                        
                        place=(lfn_place * 13) - 13;   //The start of the 13 characters per ROOT
                        
                        for(data_byte_number=1;data_byte_number<11;)  //Character 1-5
                        {
                            if(lfn_end_sign==1) //If the name takes part of the ROOT, not full
                            {
                                if(number_of_chars>0)   //Fill part from the ROOT
                                {
                                    microSD_ROOT_data[data_byte_number]=file_name_arr[place];
                                    data_byte_number++;
                                    microSD_ROOT_data[data_byte_number]=0x00;
                                    data_byte_number++;                                    
                                    number_of_chars--;    
                                }                                
                                else    //Fill the whole ROOT
                                {
                                    microSD_ROOT_data[data_byte_number]=0xff;
                                    data_byte_number++;
                                    microSD_ROOT_data[data_byte_number]=0xff;
                                    data_byte_number++;
                                }      
                            }
                            else    //The name fill the whole ROOT
                            {
                                microSD_ROOT_data[data_byte_number]=file_name_arr[place];
                                data_byte_number++;
                                microSD_ROOT_data[data_byte_number]=0x00;
                                data_byte_number++;                                  
                            }

                            place++;                           
                        }

                        /*Attributes*/
                        microSD_ROOT_data[11]=0x0f;
                        
                        microSD_ROOT_data[12]=0x00;    //Zero                        
                       
                        /*Checksum of the short file name*/
                        microSD_ROOT_data[13]=checksum;
                        
                        for(data_byte_number=14;data_byte_number<26;)  //Character 6-11
                        {
                            if(lfn_end_sign==1) //If the name takes part of the ROOT, not full
                            {
                                if(number_of_chars>0)   //Fill part from the ROOT
                                {
                                    microSD_ROOT_data[data_byte_number]=file_name_arr[place];
                                    data_byte_number++;
                                    microSD_ROOT_data[data_byte_number]=0x00;
                                    data_byte_number++;                                    
                                    number_of_chars--;    
                                }                                
                                else    //Fill the whole ROOT
                                {
                                    microSD_ROOT_data[data_byte_number]=0xff;
                                    data_byte_number++;
                                    microSD_ROOT_data[data_byte_number]=0xff;
                                    data_byte_number++;
                                }      
                            }
                            else    //The name fill the whole ROOT
                            {
                                microSD_ROOT_data[data_byte_number]=file_name_arr[place];
                                data_byte_number++;
                                microSD_ROOT_data[data_byte_number]=0x00;
                                data_byte_number++;                                  
                            }

                            place++;                           
                        }                      
                        
                        microSD_ROOT_data[26]=0x00;    //Zero
                        microSD_ROOT_data[27]=0x00;    //Zero                      
                        
                        for(data_byte_number=28;data_byte_number<32;)  //Character 11-12
                        {
                            if(lfn_end_sign==1) //If the name takes part of the ROOT, not full
                            {
                                if(number_of_chars>0)   //Fill part from the ROOT
                                {
                                    microSD_ROOT_data[data_byte_number]=file_name_arr[place];
                                    data_byte_number++;
                                    microSD_ROOT_data[data_byte_number]=0x00;
                                    data_byte_number++;                                    
                                    number_of_chars--;    
                                }                                
                                else    //Fill the whole ROOT
                                {
                                    microSD_ROOT_data[data_byte_number]=0xff;
                                    data_byte_number++;
                                    microSD_ROOT_data[data_byte_number]=0xff;
                                    data_byte_number++;
                                }      
                            }
                            else    //The name fill the whole ROOT
                            {
                                microSD_ROOT_data[data_byte_number]=file_name_arr[place];
                                data_byte_number++;
                                microSD_ROOT_data[data_byte_number]=0x00;
                                data_byte_number++;                                  
                            }

                            place++;                           
                        }                      
                        
                        microSD_ROOT_data[32]='\0'; //Sign the end of string
                        
                        /*Print the 32 ROOT's bytes*/
                        printf("\r[%d]=",lfn_place);
                        for(data_byte_number=0;data_byte_number<32;data_byte_number++)
                        {
                            switch(data_byte_number)
                            {
                                case 0:     printf("%x ,",microSD_ROOT_data[data_byte_number]);    break;   
                                case 11:    printf("%x ,",microSD_ROOT_data[data_byte_number]);    break;   //Atribbutes
                                default:    printf("%c ,",microSD_ROOT_data[data_byte_number]);    break;                               
                            }
                        }                        
                        //printf("\rnumber_of_chars=%d",number_of_chars);
                        
                        /*Write the current LFN ROOT*/
                        printf("\rcluster=%lu",microSD_FAT32_new_FILE_cluster);
                        printf("sector=%lu",microSD_FAT32_new_FILE_address_sector);
                        printf("place=%d",microSD_FAT32_new_FILE_place);                       
                        check_ans=microSD_FAT32_WRITE_LFN_ROOT();
//check_ans=1;
                        /*Find the next empty space for the next LFN ROOT/'main ROOT'*/
                        if(check_ans==1)    //LFN ROOT has written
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
                        else
                        {
                            lfn_place=0;  //Stop because of an error
                            printf("\rERROR!Couldn't make the file!");
                            microSD_FAT32_new_FILE_cluster=0x0fffffff;  //Stop
                        }
                    }
                }
                
                /*Write the 'main ROOT'*/
                printf("\rcluster=%lu",microSD_FAT32_new_FILE_cluster);
                printf("sector=%lu",microSD_FAT32_new_FILE_address_sector);
                printf("place=%d",microSD_FAT32_new_FILE_place);                  
                if(check_ans==1)    //LFN ROOT has written
                {
                    if(LFN_ROOT_count==0)   //8.3 name
                    {
                        printf("\rYOU ENRETED A 8.3 NAME!");
                        for(data_byte_number=0;data_byte_number<11;data_byte_number++)  //Save the name (8 chars) 
                        {
                            microSD_ROOT_data[data_byte_number]=file_name_arr[data_byte_number];
                        }                        
                    }
                    else    //LFN name
                    {
                        for(data_byte_number=0;data_byte_number<11;data_byte_number++)  //Save the name 
                        {
                            microSD_ROOT_data[data_byte_number]=new_file_name[data_byte_number];                        
                        } 
                    }
                    
                    switch(mode_of_the_file)
                    {
                        case microSD_action_CREATE_A_NEW_FILE:
                            /*FILE'S ATTRIBUTES*/
                            microSD_ROOT_data[11]=0x20;  //Archive
                            /*RESERVED*/
                            microSD_ROOT_data[12]=0;
                            /*FILE'S TIMES*/
                            microSD_ROOT_data[13]=0;                                                //File Creation Time (ms portion)
                            microSD_ROOT_data[15]=0x00;      microSD_ROOT_data[14]=0x00;            //File Creation Time (hours, minutes and seconds)
                            microSD_ROOT_data[17]=0x00;      microSD_ROOT_data[16]=0x21;            //File Creation Date
                            microSD_ROOT_data[19]=0x00;      microSD_ROOT_data[18]=0x21;            //Last Access Date
                            /*UNUSED*/
                            microSD_ROOT_data[21]=0;         microSD_ROOT_data[20]=0;
                            /*FILE'S TIMES*/
                            microSD_ROOT_data[23]=0x00;      microSD_ROOT_data[22]=0x00;            //Last Update Time (hours, minutes and seconds)
                            microSD_ROOT_data[25]=0x00;      microSD_ROOT_data[24]=0x21;            //Last Update Date
                            /*FILE'S FIRST CLUSTER & SIZE*/
                            for(data_byte_number=26;data_byte_number<32;data_byte_number++)
                            {
                                microSD_ROOT_data[data_byte_number]=0;
                            }
                            break;
                        ////////////////////////////////////////////////////////
                        case microSD_action_CHANGE_THE_NAME:
                        case microSD_action_RECOVER_A_FILE:    
                            /*Write the 'main ROOT' data that we saved from the original file*/
                            for(data_byte_number=11;data_byte_number<32;data_byte_number++)
                            {
                                microSD_ROOT_data[data_byte_number]=file_main_root[data_byte_number];   
                            }
                            break;
                        ////////////////////////////////////////////////////////                            
                    }

                    check_ans=microSD_FAT32_WRITE_LFN_ROOT();    //Write the 'SD_ROOT_data[]' to the microSD
                    if(check_ans==0)
                    {
                        printf("\rERROR!Couldn't make the file!");
                    }
                    else
                    {
                        /*SAVE THE CHANGES ON THE GLOBAL VARIABLE*/
                        //if(mode_of_the_file==microSD_action_CREATE_A_NEW_FILE)
                        //{
                        //    microSD_FAT32_number_of_FILES++;
                        //}
                        
                        printf("\rSUCCED!");
                    }
                }
                
                /*Print the data*/
                printf("\rmain ROOT=");
                for(data_byte_number=0;data_byte_number<32;data_byte_number++)
                {
                    switch(data_byte_number)
                    {
                        case 11:    printf("%x ,",microSD_ROOT_data[data_byte_number]);    break;   //Atribbutes
                        default:    printf("%c ,",microSD_ROOT_data[data_byte_number]);    break;                               
                    }
                }                 
            }
            
            file_flag=1;    //Sign that we succeded to make the file
        }
        else    //No free space
        {
            printf("\rTHERE ISN'T FREE SPACE!");
            file_flag=0;
        }
    }
    else
    {
        printf("\rTHERE ISN'T FREE SPACE!");
        file_flag=0;   
    }

    /*Copy the name of the file (8.3 or LFN) to a global variable*/
    if(keep_number==12) //8.3 name
    {
        keep_number=11; //No need for '.'
    }
    for(data_byte_number=0;data_byte_number<keep_number;data_byte_number++)
    {
        new_file_name[data_byte_number]=file_name_arr[data_byte_number];   
    }
    new_file_name[data_byte_number]='\0';   //Sign the end of the string
    //printf("\rname: %s",new_file_name);
    
    return file_flag;   //'0'-microSD is full, '1'-there is at least one empty space for a new file   
}
