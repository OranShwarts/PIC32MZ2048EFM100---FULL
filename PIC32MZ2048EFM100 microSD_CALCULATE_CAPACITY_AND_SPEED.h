//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                PIC32MZ2048EFM144 - microSD DRIVER - CALCULATE CAPACITY AND SPEED                         //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CALCULATE_CAPACITY_AND_SPEED(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CALCULATE CAPACITY AND SPEED***  //////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CALCULATE_CAPACITY_AND_SPEED(void)
{
    /*
     * Calculating block size, max speed, and microSD total capacity, using CSD data we recieved from CMD 9
     */

    unsigned int block_length;
    unsigned char data_1;
    unsigned long c_size;

    //********** READ_BL_LEN **********
    data_1=microSD_data[10];                                    //CSD Bits 80-83 ver 1 + ver 2 (SDSC+SDHC)
    data_1=data_1 & 0x0f;                                       //Delete the high bits

    switch(data_1)
    {
        case 0x09:  block_length=512;   break;                  //Block size=512 bytes
        default:    microSD_flag=microSD_CARD_ERROR;            //Error
    }

    //********** TRAN_SPEED **********
    data_1=microSD_data[12];                                    //CSD Bits 96-103 ver 1 + ver 2 (SDSC+SDHC)
    data_1=data_1 & 0b01111000;                                 //Delete all bits except bit3-bit6
    data_1=data_1>>3;                                           //Move to the right
    printf("\r%x",data_1);
    if(data_1==0x01)
    {
        printf("\rThis microSD run on 10MHz");
        PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_2,SPI_mode_0,SPI_baud_rate_10Mhz); //Re-initial the SPI with the new speed        
    }    
    if(data_1>0x01 && data_1<0x0b)
    {
        printf("\rThis microSD run on 25MHz");
        PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_2,SPI_mode_0,SPI_baud_rate_25Mhz); //Re-initial the SPI with the new speed        
    }    
    if(data_1>=0x0b)
    {
        printf("\rThis microSD run on 50MHz");
        PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_2,SPI_mode_0,SPI_baud_rate_50MhzMAX); //Re-initial the SPI with the new speed        
    } 

    //********** C_SIZE **********
    data_1=microSD_data[6];                                 //CSD Bits 48-55 ver 2 (SDHC)
    c_size=0;
    c_size=c_size+data_1;

    data_1=microSD_data[7];                                 //CSD Bits 56-63 ver 2 (SDHC)
    c_size=(c_size+(data_1<<8));

    data_1=microSD_data[8];                                 //CSD Bits 64-69 ver 2 (SDHC)
    data_1=data_1 & 0x3f;                                   //Delete bit6+bit7
    c_size=(c_size+(data_1<<16))+1;

    /* Final */
    microSD_capacity= c_size * 512;                         //'528,288' = 512*512*2 = 512Kbytes
    microSD_capacity= microSD_capacity * 512;
    microSD_capacity= microSD_capacity * 2;

    microSD_number_of_sectors_on_card=microSD_capacity / 512;

    printf("\rblock_length     = %d",block_length);
    printf("\rmicroSD_capacity = %llu",microSD_capacity);
    printf("\rmicroSD_sectors  = %llu",microSD_number_of_sectors_on_card);
}

