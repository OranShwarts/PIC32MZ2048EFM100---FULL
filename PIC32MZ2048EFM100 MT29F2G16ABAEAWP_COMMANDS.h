//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                  PIC32MZ2048EFM100 - MT29F2G16ABAEAWP DRIVER - COMMANDS                                  //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_RESET(void);
unsigned char MT29F2G16ABAEAWP_READ_STATUS(void);
void MT29F2G16ABAEAWP_READ_ID(void);
void MT29F2G16ABAEAWP_GET_FEATURES(void);
void MT29F2G16ABAEAWP_SET_FEATURES(unsigned int address,unsigned int data);
void MT29F2G16ABAEAWP_READ_PAGE(unsigned char mode,unsigned int column,unsigned char page,unsigned int block);
void MT29F2G16ABAEAWP_READ_PAGE_CACHE_SEQUENTIAL(void);
void MT29F2G16ABAEAWP_READ_PAGE_CACHE_LAST(void);
unsigned char MT29F2G16ABAEAWP_PROGRAM_PAGE(unsigned char page,unsigned int block);
unsigned char MT29F2G16ABAEAWP_ERASE_BLOCK(unsigned int block);


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_RESET(void)
{
    /*Write command*/
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;  
    PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_RESET);
    
    PIC32MZ2048EFM100_delay_uSECONDS(510);	//tWB + tRST
    
    MT29F2G16ABAEAWP_CLE=0;  
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char MT29F2G16ABAEAWP_READ_STATUS(void)
{
    /*
     * STATUS register:
     * 
     * bits:    bit7        bit6        bit5        bit4        bit3        bit2        bit1        bit0
     * '0' :    protect     busy        cache busy  -           -           -           -           Successful PROGRAM/ERASE/READ
     * '1' :    unprotect   ready       cache ready -           -           -           -           Error in PROGRAM/ERASE/READ
     */
    unsigned char data;
    
    /*Write command*/    
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;      
    PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_READ_STATUS);    
    MT29F2G16ABAEAWP_CLE=0;
    
    PIC32MZ2048EFM100_delay_uSECONDS(1);  //tWHR + tRP
    
    /*Read data*/    
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=0;     
    PIC32MZ2048EFM100_PMP_READ();   //Dummy read
    data=PIC32MZ2048EFM100_PMP_READ();
    
    return data;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_READ_ID(void)
{
    /*
     * We do 'READ ID' twice:
     * 1) For address 00h we get 5 bytes of manufacturer ID, device configuration, and part-specific information.
     * 2) For address 20h we get 4 bytes of ONFI identifier code.
     */
    
    unsigned char round,place,limit;
    unsigned int address;

    for(round=0;round<2;round++)
    {
        switch(round)   //Set the address for each read
        {
            case 0:printf("\rREAD ID: identifier code = ");      //Manufacturer ID - 2ch, Device ID - cah, 90h, d5h, 06h   
                address=0x0000; 
                limit=5;   
                break;   
            case 1:printf("\rREAD ID: ONFI identifier code = "); //4fh , 4eh, 46h, 49h 
                address=0x0020; 
                limit=4;   
                break;              
        }

        /*Write command*/    
        MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1; 
        PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_READ_ID);   
        MT29F2G16ABAEAWP_CLE=0; 

        /*Write address*/    
        MT29F2G16ABAEAWP_CLE=0;MT29F2G16ABAEAWP_ALE=1;     
        PIC32MZ2048EFM100_PMP_WRITE(address);    //Cycle #1    
        MT29F2G16ABAEAWP_ALE=0;     

        PIC32MZ2048EFM100_delay_mSECONDS(300);    //tWHR + tREA              

        /*Read data*/
        MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=0;      
        PIC32MZ2048EFM100_PMP_READ();   //Dummy read        
        for(place=0;place<limit;place++)
        {
            mt29f2g16abaeawp_data[place]=PIC32MZ2048EFM100_PMP_READ();
            printf("%x   ",mt29f2g16abaeawp_data[place]);
        }
        
        if(round==0)
        {
            if(mt29f2g16abaeawp_data[0]==0x2c && mt29f2g16abaeawp_data[1]==0xca && mt29f2g16abaeawp_data[2]==0x90 && mt29f2g16abaeawp_data[3]==0xd5 && mt29f2g16abaeawp_data[4]==0x06)
            {
                printf("\rNAND FLASH: MT29F2G16ABAEAWP");    
            }
            else
            {
                printf("\rNAND FLASH: unknown device");    
            } 
        }
    }     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_GET_FEATURES(void)
{
    /*
     * We do 'GET FEATURES' 4 times:
     * 1) For address 01h Timing mode.
     * 2) For address 80h Programmable output drive strength.
     * 3) For address 81h Programmable RB# pull-down strength.
     * 4) For address 90h Array operation mode.
     */
    
    unsigned char round,place;
    unsigned int address;
        
    printf("\rFEATURES: "); 
    for(round=0;round<4;round++)
    {
        switch(round)   //Set the address for each read
        {
            case 0: address=0x0001; break;  //Timing mode                           - 00h (max speed)
            case 1: address=0x0080; break;  //Programmable output drive strength    - 00h (full)
            case 2: address=0x0081; break;  //Programmable RB# pull-down strength   - 00h (full)
            case 3: address=0x0090; break;  //Array operation mode                  - 00h (normal operation, ECC off)            
        }

        /*Write command*/    
        MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;       
        PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_GET_FEATURES);   
        MT29F2G16ABAEAWP_CLE=0; 

        /*Write address*/    
        MT29F2G16ABAEAWP_CLE=0;MT29F2G16ABAEAWP_ALE=1;     
        PIC32MZ2048EFM100_PMP_WRITE(address);    //Cycle #1    
        MT29F2G16ABAEAWP_ALE=0;     
    
        PIC32MZ2048EFM100_delay_uSECONDS(3);  //tWB + tFEAT + tRR
        
        /*Read data*/
        MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=0;       
        PIC32MZ2048EFM100_PMP_READ();   //Dummy read
        mt29f2g16abaeawp_data[0]=PIC32MZ2048EFM100_PMP_READ();
        printf("%x   ",mt29f2g16abaeawp_data[0]); 
        for(place=0;place<3;place++)
        {
            PIC32MZ2048EFM100_PMP_READ();   //Reserved
        }
    }     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_SET_FEATURES(unsigned int address,unsigned int data)
{
    /*
     * For test write only:
     * We set ECC on (Array operation mode).
     */
    
    unsigned char place;
    
    /*Write command*/    
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;      
    PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_SET_FEATURES);   
    MT29F2G16ABAEAWP_CLE=0; 

    /*Write address*/    
    MT29F2G16ABAEAWP_CLE=0;MT29F2G16ABAEAWP_ALE=1;  
    PIC32MZ2048EFM100_PMP_WRITE(address);    //Cycle #1   
    MT29F2G16ABAEAWP_ALE=0;     
    
    PIC32MZ2048EFM100_delay_uSECONDS(1);  //tADL
        
    /*Write data*/
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=0;      
    PIC32MZ2048EFM100_PMP_WRITE(data);  //Write P1  
    for(place=0;place<3;place++)
    {
        PIC32MZ2048EFM100_PMP_WRITE(0x0000);    //Reserved (P2-P4)
    }
           
    PIC32MZ2048EFM100_delay_uSECONDS(3);  //tWB + tFEAT
    
    while(MT29F2G16ABAEAWP_R_B==0);      
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_READ_PAGE(unsigned char mode,unsigned int column,unsigned char page,unsigned int block)
{
    unsigned char address_C1,address_C2,address_R1=0,address_R2=0,address_R3=0;
    unsigned int place;
    
    /*Arrange the address (page 17 on datasheet)*/
    //Set COLUMN: ('column' can be from 0 to 2047)
    address_C1=column;  //Take CA0-CA7
    column=column>>8;
    address_C2=column;  //Take CA8-CA10    
    //Set PAGE: ('page' can be from 0 to 63)
    address_R1=page;    //Take PA0-PA5
    //Set BLOCK: ('block' can be from 0 to 2047)
    address_R1=address_R1 | (block<<6); //Take BA6, BA7
    block=block>>2;
    address_R2=address_R2 | block;   //Take BA8-BA15 
    block=block>>8;
    address_R3=address_R3 | block;   //Take BA16 
    
    //printf("\rAddress: %x %x %x %x %x",address_C1,address_C2,address_R1,address_R2,address_R3);
    
    /*Write command*/    
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;      
    PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_READ_PAGE_start);   
    MT29F2G16ABAEAWP_CLE=0; 

    /*Write address*/    
    MT29F2G16ABAEAWP_CLE=0;MT29F2G16ABAEAWP_ALE=1;    
    PIC32MZ2048EFM100_PMP_WRITE(0x0000 | address_C1);   //Cycle #1
    PIC32MZ2048EFM100_PMP_WRITE(0x0000 | address_C2);   //Cycle #2     
    PIC32MZ2048EFM100_PMP_WRITE(0x0000 | address_R1);   //Cycle #3 
    PIC32MZ2048EFM100_PMP_WRITE(0x0000 | address_R2);   //Cycle #4  
    PIC32MZ2048EFM100_PMP_WRITE(0x0000 | address_R3);   //Cycle #5      
    MT29F2G16ABAEAWP_ALE=0;
    
    /*Write command*/    
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;      
    PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_READ_PAGE_end);   
    MT29F2G16ABAEAWP_CLE=0; 
    
    PIC32MZ2048EFM100_delay_uSECONDS(25);    //tWB + tR + tRR    
    
    if(mode==MT29F2G16ABAEAWP_READ_one_PAGE)    //For chache we start reading with 'read page sequential'
    {
        /*Read data*/
        MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=0;     
        PIC32MZ2048EFM100_PMP_READ();   //Dummy read
        for(place=1;place<1025 && mt29f2g16abaeawp_words_to_read>0;place++) //Read all PAGE (1024 words) or untill 'mt29f2g16abaeawp_words_to_read' is '0'
        {
            mt29f2g16abaeawp_data[place]=PIC32MZ2048EFM100_PMP_READ();
            mt29f2g16abaeawp_words_to_read--;   //Decrease from the total size of the pictre we read
            mt29f2g16abaeawp_words_to_write++;  //Count the words to print on the TFT
        } 
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_READ_PAGE_CACHE_SEQUENTIAL(void)
{ 
    unsigned int place;
    
    /*Write command*/    
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;     
    PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_READ_PAGE_CACHE_SEQUENTIAL);   
    MT29F2G16ABAEAWP_CLE=0;
    
    PIC32MZ2048EFM100_delay_uSECONDS(3);    //tWB + tRCBSY + tRR        
    
    /*Read data*/
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=0;     
    PIC32MZ2048EFM100_PMP_READ();   //Dummy read
    for(place=0;place<1024;place++) //Read all PAGE (1024 words) 
    {
        mt29f2g16abaeawp_data[place]=PIC32MZ2048EFM100_PMP_READ();
        mt29f2g16abaeawp_words_to_read--;   //Decrease from the total size of the pictre we read
        mt29f2g16abaeawp_words_to_write++;  //Count the words to print on the TFT
    }    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_READ_PAGE_CACHE_LAST(void)
{ 
    unsigned int place;
    
    /*Write command*/    
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;    
    PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_READ_PAGE_CACHE_LAST);   
    MT29F2G16ABAEAWP_CLE=0;
    
    PIC32MZ2048EFM100_delay_uSECONDS(3);    //tWB + tRCBSY + tRR        
    
    /*Read data*/
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=0;     
    PIC32MZ2048EFM100_PMP_READ();   //Dummy read
    for(place=0;place<1024 && mt29f2g16abaeawp_words_to_read>0;place++) //Read all PAGE (1024 words) or untill 'mt29f2g16abaeawp_words_to_read' is '0'
    {
        mt29f2g16abaeawp_data[place]=PIC32MZ2048EFM100_PMP_READ();
        mt29f2g16abaeawp_words_to_read--;   //Decrease from the total size of the pictre we read
        mt29f2g16abaeawp_words_to_write++;  //Count the words to print on the TFT
    }    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char MT29F2G16ABAEAWP_PROGRAM_PAGE(unsigned char page,unsigned int block)
{
    unsigned char address_R1=0,address_R2=0,address_R3=0,status;
    unsigned int place;
    
    /*Arrange the address (page 17 on datasheet)*/
    //Set PAGE: ('page' can be from 0 to 63)
    address_R1=page;    //Take PA0-PA5
    //Set BLOCK: ('block' can be from 0 to 2047)
    address_R1=address_R1 | (block<<6); //Take BA6, BA7
    block=block>>2;
    address_R2=address_R2 | block;   //Take BA8-BA15 
    block=block>>8;
    address_R3=address_R3 | block;   //Take BA16 
    
    printf("\rAddress: 0 0 %x %x %x",address_R1,address_R2,address_R3);
    
    /*Write command*/    
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;     
    PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_PROGRAM_PAGE_start);   
    MT29F2G16ABAEAWP_CLE=0; 

    /*Write address*/    
    MT29F2G16ABAEAWP_CLE=0;MT29F2G16ABAEAWP_ALE=1;    
    PIC32MZ2048EFM100_PMP_WRITE(0x0000);                //Cycle #1 (C1) 
    PIC32MZ2048EFM100_PMP_WRITE(0x0000);                //Cycle #2 (C2)
    PIC32MZ2048EFM100_PMP_WRITE(0x0000 | address_R1);   //Cycle #3 
    PIC32MZ2048EFM100_PMP_WRITE(0x0000 | address_R2);   //Cycle #4  
    PIC32MZ2048EFM100_PMP_WRITE(0x0000 | address_R3);   //Cycle #5      
    MT29F2G16ABAEAWP_ALE=0;

    PIC32MZ2048EFM100_delay_uSECONDS(1);  //tADL
        
    /*Write data*/
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=0;          
    for(place=1;place<1025 && mt29f2g16abaeawp_words_to_write+1>0;place++) //Write all PAGE (1024 words) or untill 'mt29f2g16abaeawp_words_to_write' is '0'
    {
        PIC32MZ2048EFM100_PMP_WRITE(mt29f2g16abaeawp_data[place]);
        mt29f2g16abaeawp_words_to_write--;
    }
   
    for(;place<1025;place++) 
    {
        PIC32MZ2048EFM100_PMP_WRITE(0);
    }
    
    for(place=0;place<32;place++) 
    {
        PIC32MZ2048EFM100_PMP_WRITE(0);
    }
    
    /*Write command*/    
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;   
    PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_PROGRAM_PAGE_end);   
    MT29F2G16ABAEAWP_CLE=0; 
    
    /*Wait to the pragram operation complete*/    
    PIC32MZ2048EFM100_delay_mSECONDS(1);    //tWB + tPROG    
    
    status=MT29F2G16ABAEAWP_READ_STATUS();
    printf("\rProgram status=%x",status); 
    status=status & 0x01;   //Delete all except bit0 'FAIL' bit
    if(status==0x00)  //Program successful
    {
        status=1;   //Successful    
    }
    else
    {
        status=0;   //Error    
    }
    
    return status;     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char MT29F2G16ABAEAWP_ERASE_BLOCK(unsigned int block)
{
    unsigned char address_R1=0,address_R2=0,address_R3=0,status;
    
    /*Arrange the address (page 17 on datasheet)*/
    //'block' can be from 0 to 2047
    address_R1=address_R1 | (block<<6); //Take BA6, BA7
    block=block>>2;
    address_R2=address_R2 | block;   //Take BA8-BA15 
    block=block>>8;
    address_R3=address_R3 | block;   //Take BA16 
    
    printf("\rAddress: %x %x %x",address_R1,address_R2,address_R3);
    
    /*Write command*/    
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;    
    PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_ERASE_BLOCK_start);   
    MT29F2G16ABAEAWP_CLE=0; 

    /*Write address*/    
    MT29F2G16ABAEAWP_CLE=0;MT29F2G16ABAEAWP_ALE=1;      
    PIC32MZ2048EFM100_PMP_WRITE(0x0000 | address_R1);    //Cycle #1  
    PIC32MZ2048EFM100_PMP_WRITE(0x0000 | address_R2);    //Cycle #2 
    PIC32MZ2048EFM100_PMP_WRITE(0x0000 | address_R3);    //Cycle #3     
    MT29F2G16ABAEAWP_ALE=0;
    
    /*Write command*/    
    MT29F2G16ABAEAWP_ALE=0;MT29F2G16ABAEAWP_CLE=1;    
    PIC32MZ2048EFM100_PMP_WRITE(MT29F2G16ABAEAWP_command_ERASE_BLOCK_end);   
    MT29F2G16ABAEAWP_CLE=0;
    
    /*Wait to the erase operation complete*/
    PIC32MZ2048EFM100_delay_mSECONDS(10);    //tWB + tBERS
    
    status=MT29F2G16ABAEAWP_READ_STATUS();
    printf("\rErase status=%x",status);
    status=status & 0x01;   //Delete all except bit0 'FAIL' bit
    if(status==0x00)  //Erase successful
    {
        status=1;   //Successful    
    }
    else
    {
        status=0;   //Error    
    }
    
    return status;
}
