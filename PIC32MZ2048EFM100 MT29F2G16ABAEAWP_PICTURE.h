//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                    PIC32MZ2048EFM100 - MT29F2G16ABAEAWP DRIVER - PICTURE                                 //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * Pictures list:
 * (Change the name of each picture) 
 * Use this list in the 'picture_index' in 'MT29F2G16ABAEAWP_DELETE_PICTURE', 'MT29F2G16ABAEAWP_READ_PICTURE'. 
 * The numbers of picture are:
 * For TFT 320*240  =2048 blocks/2 blocks   =1024 pictures
 * For TFT 480*272  =2048 blocks/2 blocks   =1024 pictures
 * For TFT 800*480  =2048 blocks/6 blocks   =341 pictures
 * For TFT 1024*600 =2048 blocks/10 blocks  =204 pictures
 */

#define MT29F2G16ABAEAWP_picture_1          0          
#define MT29F2G16ABAEAWP_picture_2          1 
#define MT29F2G16ABAEAWP_picture_3          2          
#define MT29F2G16ABAEAWP_picture_4          3 
#define MT29F2G16ABAEAWP_picture_5          4          
#define MT29F2G16ABAEAWP_picture_6          5 
#define MT29F2G16ABAEAWP_picture_7          6          
#define MT29F2G16ABAEAWP_picture_8          7 
#define MT29F2G16ABAEAWP_picture_9          8          
#define MT29F2G16ABAEAWP_picture_10         9 
#define MT29F2G16ABAEAWP_picture_11         10          
#define MT29F2G16ABAEAWP_picture_12         11 
#define MT29F2G16ABAEAWP_picture_13         12          
#define MT29F2G16ABAEAWP_picture_14         13 
#define MT29F2G16ABAEAWP_picture_15         14          
#define MT29F2G16ABAEAWP_picture_16         15 
#define MT29F2G16ABAEAWP_picture_17         16          
#define MT29F2G16ABAEAWP_picture_18         17 
#define MT29F2G16ABAEAWP_picture_19         18          
#define MT29F2G16ABAEAWP_picture_20         19 
#define MT29F2G16ABAEAWP_picture_21         20          
#define MT29F2G16ABAEAWP_picture_22         21 
#define MT29F2G16ABAEAWP_picture_23         22          
#define MT29F2G16ABAEAWP_picture_24         23
#define MT29F2G16ABAEAWP_picture_25         24 
#define MT29F2G16ABAEAWP_picture_26         25          
#define MT29F2G16ABAEAWP_picture_27         26 
#define MT29F2G16ABAEAWP_picture_28         27          
#define MT29F2G16ABAEAWP_picture_29         28 
#define MT29F2G16ABAEAWP_picture_30         29 
//You can add more to this list as above!
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_DELETE_PICTURE(unsigned int picture_index);
void MT29F2G16ABAEAWP_READ_PICTURE(unsigned int picture_index,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height);



//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_DELETE_PICTURE(unsigned int picture_index)
{    
    unsigned char flag;
    unsigned int count,start_block;
    
    start_block=picture_index * MT29F2G16ABAEAWP_TFT_set_RESOLUTION;    //First block of the picture
            
    MT29F2G16ABAEAWP_WP=1;  
    PIC32MZ2048EFM100_delay_mSECONDS(1);
        
    MT29F2G16ABAEAWP_CE=0;
    
    for(count=0;count<MT29F2G16ABAEAWP_TFT_set_RESOLUTION;count++)
    {    
        flag=MT29F2G16ABAEAWP_ERASE_BLOCK(start_block);    
        start_block++;  //Increament to the next block
        
        if(flag==0) //Error
        {
            count=MT29F2G16ABAEAWP_TFT_set_RESOLUTION;  //Stop    
        }
    }
       
    MT29F2G16ABAEAWP_CE=1;  
    
    PIC32MZ2048EFM100_delay_mSECONDS(1);    
    MT29F2G16ABAEAWP_WP=0;  
    PIC32MZ2048EFM100_delay_mSECONDS(1);
 
    if(flag==0) //If error accured
    {
        count--;     
    }
    
    switch(flag)
    {
        case 0: 
            printf("\rNAND blocks erase - error");
            mt29f2g16abaeawp_couldnt_write_to_flash_flag=1;
            break;         
        case 1: 
            printf("\rNAND blocks erase done (%d)",count);
            mt29f2g16abaeawp_couldnt_write_to_flash_flag=0;
            break; 
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MT29F2G16ABAEAWP_READ_PICTURE(unsigned int picture_index,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height)
{
    unsigned long position;
    unsigned char high_byte,low_byte;
    unsigned long test;
mt29f2g16abaeawp_page_index=0;
    mt29f2g16abaeawp_block_index=picture_index * MT29F2G16ABAEAWP_TFT_set_RESOLUTION; //First block of the picture
    
    ILI9341_SPI_PAGE_ADDRESS_SET(page_start,(page_start+height-1));    
    ILI9341_SPI_COLUMN_ADDRESS_SET(column_start,(column_start+length-1));  
    
    mt29f2g16abaeawp_words_to_read=length * height;  //Words to print on the TFT
    test=mt29f2g16abaeawp_words_to_read;
    
    ILI9341_chip_SELECT;
    ILI9341_DCX=0;                                                              //Control pin: command
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(ILI9341_use_SPI_module,0x2c);         //Command
    ILI9341_DCX=1;  //Control pin: data
    ILI9341_chip_deSELECT;

    do
    {
        mt29f2g16abaeawp_words_to_write=1;
        
        MT29F2G16ABAEAWP_CE=0;
        MT29F2G16ABAEAWP_READ_PAGE(MT29F2G16ABAEAWP_READ_one_PAGE,0,mt29f2g16abaeawp_page_index,mt29f2g16abaeawp_block_index); 
        MT29F2G16ABAEAWP_CE=1;
    mt29f2g16abaeawp_page_index++;
    if(mt29f2g16abaeawp_page_index==64)
    {
        mt29f2g16abaeawp_page_index=0;
        mt29f2g16abaeawp_block_index++;
    }
    
        ILI9341_chip_SELECT;
        for(position=0;position<mt29f2g16abaeawp_words_to_write;position++)
        {
            low_byte=mt29f2g16abaeawp_data[position];
            high_byte=mt29f2g16abaeawp_data[position]>>8;

            ILI9341_SPI_FAST_WRITE(high_byte);  //Data, high byte
            ILI9341_SPI_FAST_WRITE(low_byte);     //Data, low byte            
        }
        ILI9341_chip_deSELECT;
    }
    while(mt29f2g16abaeawp_words_to_read>0);
}


