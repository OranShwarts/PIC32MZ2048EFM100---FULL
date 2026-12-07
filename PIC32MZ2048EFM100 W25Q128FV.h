//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         PIC32MZ2048EFM100 - W25Q128FV DRIVER                                             //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/spi/plib_spi.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * Max SPI clock:
 * For all instructios, except 'READ DATA' (0x30) = 104MHz
 * For 'READ DATA' (0x30) = 50MHz - so this is our limit
 * 
 * Save a picture on W25Q128FV:
 * 1) Search the file in the microSD by index (number).
 * 2) Get the picture size (bytes) and first cluster.
 * 3) Read the file, but don't save the first 70 bytes (the BMP header) - dummy read.
 * 4) When reading, every byte that read, the total picture size counter decrease by 1.
 * 5) And increament the bytes counter for saving, waiting to 256 bytes to read (one page), and than write on W25Q128FV.
 * 6) The file read untill the file ends.
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*******************************************************************************************************/
#define W25Q128FV_use_SPI_module        SPI_ID_5            //Change the SPI used with this device
#define W25Q128FV_chip_SELECT           P_RA0=0;            //Change the CS of SPI used with this device
#define W25Q128FV_chip_deSELECT         P_RA0=1;            //Change the CS of SPI used with this device
/*******************************************************************************************************/
//Memory protection:
#define W25Q128FV_PROTECT_MEMORY_none			0b00000000
#define W25Q128FV_PROTECT_MEMORY_all			0b00011100	//16Mbyte

//////////////////////////////////////Commands:
//Reset:
#define W25Q128FV_ENABLE_RESET_command              0x66
#define W25Q128FV_RESET_DEVICE_command              0x99
//Status registers:
#define W25Q128FV_WRITE_ENABLE_command              0x06
#define W25Q128FV_WRITE_DISABLE_command             0x04
#define W25Q128FV_READ_STATUS_REGISTER_1_command    0x05
#define W25Q128FV_READ_STATUS_REGISTER_2_command    0x35
#define W25Q128FV_READ_STATUS_REGISTER_3_command    0x15
#define W25Q128FV_WRITE_STATUS_REGISTER_1_command   0x01
#define W25Q128FV_WRITE_STATUS_REGISTER_2_command   0x31
#define W25Q128FV_WRITE_STATUS_REGISTER_3_command   0x11
//Device ID:
#define W25Q128FV_DEVICE_ID_command                 0x90
#define W25Q128FV_READ_UNIQUE_ID_NUMBER_command     0x4b
#define W25Q128FV_READ_JEDEC_ID_command             0x9f
//Read data:
#define W25Q128FV_READ_DATA_command                 0x03
#define W25Q128FV_FAST_READ_command                 0x0b
//Write data:
#define W25Q128FV_PAGE_PROGRAM_command              0x02
//Erase data:
#define W25Q128FV_SECTOR_ERASE_command              0x20
#define W25Q128FV_BLOCK_ERASE_32KB_command          0x52
#define W25Q128FV_BLOCK_ERASE_64KB_command          0xd8
#define W25Q128FV_CHIP_ERASE_command                0xc7
//Power modes:
#define W25Q128FV_POWER_DOWN_command                0xb9
#define W25Q128FV_RELEASE_POWER_DOWN_command        0xab
//////////////////////////////////////
unsigned char w25q128fv_data[260]="0";

//To save pictures on W25Q128FV:
unsigned long w25q128fv_save_address;
unsigned char w25q128fv_first_sector_flag;
signed long w25q128fv_size_of_the_picture;
unsigned int w25q128fv_bytes_to_save;
unsigned long w25q128fv_pages_saved;

//To print on TFT:
unsigned int w25q128fv_page_start;
unsigned int w25q128fv_column_start;
///////////////////////////////////////////////////
/*
 * Memory map for W25Q128FV:
 * (between pictures, make sure to make a distance!)
 */
#define W25Q128FV_picture_1_ADDRESS     0
#define W25Q128FV_picture_2_ADDRESS     65536
#define W25Q128FV_picture_3_ADDRESS     131072

#define W25Q128FV_picture_4_ADDRESS     262144
#define W25Q128FV_picture_5_ADDRESS     524288
#define W25Q128FV_picture_6_ADDRESS     786432
#define W25Q128FV_picture_7_ADDRESS     1048576
#define W25Q128FV_picture_8_ADDRESS     1310720
#define W25Q128FV_picture_9_ADDRESS     1572864

///////////////////////////////////////////////////
/*
 * Don't forger to set befor use '#define':
 * w25q128fv_page_start
 * w25q128fv_column_start
 * 
 * The memory divided to pages of 256 bytes!
 */
//                                                                                                   _____________________________________
//                                                                                                  |   start address   |   end address   |   
//                                                                                                  |___________________|_________________|
#define W25Q128FV_PICTURE_1     W25Q128FV_PRINT_TO_TFT(W25Q128FV_picture_1_ADDRESS,100,100);  //          0                   65536        
#define W25Q128FV_PICTURE_2     W25Q128FV_PRINT_TO_TFT(W25Q128FV_picture_2_ADDRESS,100,100);  //         
#define W25Q128FV_PICTURE_3     W25Q128FV_PRINT_TO_TFT(W25Q128FV_picture_3_ADDRESS,100,100);  //
#define W25Q128FV_PICTURE_4     W25Q128FV_PRINT_TO_TFT(W25Q128FV_picture_4_ADDRESS,240,320);  // 
#define W25Q128FV_PICTURE_5     W25Q128FV_PRINT_TO_TFT(W25Q128FV_picture_5_ADDRESS,240,320);  // 
#define W25Q128FV_PICTURE_6     W25Q128FV_PRINT_TO_TFT(W25Q128FV_picture_6_ADDRESS,240,320);  // 
#define W25Q128FV_PICTURE_7     W25Q128FV_PRINT_TO_TFT(W25Q128FV_picture_7_ADDRESS,240,320);  // 
#define W25Q128FV_PICTURE_8     W25Q128FV_PRINT_TO_TFT(W25Q128FV_picture_8_ADDRESS,240,320);  // 
#define W25Q128FV_PICTURE_9     W25Q128FV_PRINT_TO_TFT(W25Q128FV_picture_9_ADDRESS,240,320);  // 

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_WRITE_ENABLE(void);
void W25Q128FV_WRITE_DISABLE(void);
unsigned char W25Q128FV_READ_STATUS(unsigned char command);
void W25Q128FV_WRITE_STATUS(unsigned char command,unsigned char data);
void W25Q128FV_READ_DATA(unsigned long address,unsigned long number_of_bytes);
void W25Q128FV_WRITE_PAGE(unsigned long address,unsigned int number_of_bytes);
void W25Q128FV_ERASE_DATA(unsigned char command,unsigned long address);
void W25Q128FV_READ_MANUFACTURE_DEVICE_ID(void);
void W25Q128FV_READ_UNIQUE_ID_NUMBER(void);
void W25Q128FV_READ_JEDEC_ID(void);
void W25Q128FV_RESET(void);
void W25Q128FV_WAIT_BUSY(void);
void W25Q128FV_WAIT_WRITE_ENABLE(void);
void W25Q128FV_WAIT_WRITE_DISABLE(void);
////////////////////
void W25Q128FV_INITIAL(void);
void W25Q128FV_SAVE_PICTURE(unsigned char *pixel);
void W25Q128FV_PRINT_TO_TFT(unsigned long address,unsigned int length,unsigned int height);
void W25Q128FV_SAVE_PICTURE_FROM_microSD(unsigned long index,unsigned long address);
void microSD_FAT32_action_with_data_SAVE_ON_W25Q128FV(signed long long file_size,unsigned long cluster_to_read);
void W25Q128FV_BOOT_MEMORY(void);
void W25Q128FV_POWER_DOWN(void);
void W25Q128FV_POWER_UP(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_WRITE_ENABLE(void)
{
    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_WRITE_ENABLE_command); 
    W25Q128FV_chip_deSELECT;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_WRITE_DISABLE(void)
{
    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_WRITE_DISABLE_command); 
    W25Q128FV_chip_deSELECT;     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char W25Q128FV_READ_STATUS(unsigned char command)
{
    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,command);      
    command=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00); //Read data
    W25Q128FV_chip_deSELECT;
    
    return command;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_WRITE_STATUS(unsigned char command,unsigned char data)
{
    W25Q128FV_WAIT_BUSY();
    
    W25Q128FV_WRITE_ENABLE();
    W25Q128FV_WAIT_WRITE_ENABLE();

    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,command);        
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,data); //Write data
    W25Q128FV_chip_deSELECT;
    
    PIC32MZ2048EFM100_delay_mSECONDS(15);   //tW
    
    W25Q128FV_WAIT_BUSY();
    W25Q128FV_WAIT_WRITE_DISABLE();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_READ_DATA(unsigned long address,unsigned long number_of_bytes)
{
    /*
     * 'address' = from 0 to 16777215 (2^24)
     * 'number_of_bytes' = from 1 to 16777216 (2^24)
     */
    unsigned char data;
    
    W25Q128FV_WAIT_BUSY();

    W25Q128FV_chip_SELECT; 
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_READ_DATA_command);        
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address>>16));  //Write address (A23-A16)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address>>8));   //Write address (A15-A8)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address));      //Write address (A7-A0) 
    
    do
    {
        data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00);  //Read data
        printf("\rdata=%d",data);
        number_of_bytes--;
    }
    while(number_of_bytes>0);
    W25Q128FV_chip_deSELECT;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_WRITE_PAGE(unsigned long address,unsigned int number_of_bytes)
{
    /*
     * 'address' = from 0 to 16777215 (2^24), with jumps of 256 bytes
     * The number of bytes writen can't be more than 256!
     */
    unsigned int w25q128fv_index=0;  //Reset
    
    W25Q128FV_WAIT_BUSY();
    
    W25Q128FV_WRITE_ENABLE();
    W25Q128FV_WAIT_WRITE_ENABLE();
    
    W25Q128FV_chip_SELECT; 
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_PAGE_PROGRAM_command);        
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address>>16));  //Write address (A23-A16)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address>>8));   //Write address (A15-A8)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address));      //Write address (A7-A0) 
    
    do
    {
        PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,w25q128fv_data[w25q128fv_index]);  //Read data
        number_of_bytes--;
        w25q128fv_index++;
    }
    while(w25q128fv_index<256 && number_of_bytes>0);
    W25Q128FV_chip_deSELECT; 
    
    PIC32MZ2048EFM100_delay_mSECONDS(3);   //tPP
    
    W25Q128FV_WAIT_BUSY();
    W25Q128FV_WAIT_WRITE_DISABLE(); 
    
    //printf("\rBytes wrote=%d",w25q128fv_index);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_ERASE_DATA(unsigned char command,unsigned long address)
{
    W25Q128FV_WAIT_BUSY();
    
    W25Q128FV_WRITE_ENABLE();
    W25Q128FV_WAIT_WRITE_ENABLE();
    
    W25Q128FV_chip_SELECT; 
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,command);
    if(command!=W25Q128FV_CHIP_ERASE_command)
    {
        PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address>>16));  //Write address (A23-A16)
        PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address>>8));   //Write address (A15-A8)
        PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address));      //Write address (A7-A0) 
    }
    W25Q128FV_chip_deSELECT; 
    
    switch(command)
    {
        case W25Q128FV_SECTOR_ERASE_command:        PIC32MZ2048EFM100_delay_mSECONDS(400);  break;  //tSE          
        case W25Q128FV_BLOCK_ERASE_32KB_command:    PIC32MZ2048EFM100_delay_mSECONDS(1600); break;  //tBE1   
        case W25Q128FV_BLOCK_ERASE_64KB_command:    PIC32MZ2048EFM100_delay_mSECONDS(2000); break;  //tBE2  
        case W25Q128FV_CHIP_ERASE_command:          W25Q128FV_WAIT_BUSY();  PIC32MZ2048EFM100_delay_SECONDS(2);   break;  //tCE  
    }
    
    W25Q128FV_WAIT_BUSY();
    W25Q128FV_WAIT_WRITE_DISABLE();     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_READ_MANUFACTURE_DEVICE_ID(void)
{
    unsigned char data;
    
    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_DEVICE_ID_command);
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00);   //Address
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00);   //Address
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00);   //Address
    data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00); //Read data
    printf("\rMANUFACTURE=%x",data);    //Should be 0xef
    data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00); //Read data
    printf("   DEVICE_ID=%x",data);    //Should be 0x17
    W25Q128FV_chip_deSELECT;  
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_READ_UNIQUE_ID_NUMBER(void)
{
    unsigned char place,data;
    
    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_READ_UNIQUE_ID_NUMBER_command);
    for(place=0;place<4;place++)
    {
        PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00);   //Dummy
    }
    printf("\rUNIQUE_ID_NUMBER=");
    for(place=0;place<8;place++)
    {    
        data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00); //Read data
        printf(" %x",data);  
    }
    W25Q128FV_chip_deSELECT;   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_READ_JEDEC_ID(void)
{
    unsigned char data,keep;
    
    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_READ_JEDEC_ID_command);
    data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00); //Read data  
    printf("\rMANUFACTURE=%x",data);    //Should be 0xef 
    data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00); //Read data  
    printf("\rMEMORY TYPE=%x",data);    //Should be 0x40
    keep=data;
    data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00); //Read data   
    printf("\rCAPACITY=%x",data);       //Should be 0x18     
    W25Q128FV_chip_deSELECT;
    
    if(data==0x18)
    {
        switch(keep)
        {
            case 0x40:  printf("\rW25Q128FV on SPI mode");  break;
            case 0x60:  printf("\rW25Q128FV on QPI mode");  break; 
            default:    printf("\rNo SPI/QPI - error");     break; 
        }   
    }
    else
    {
        printf("\rNo SPI/QPI - error");    
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_RESET(void)
{  
    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_ENABLE_RESET_command);  
    W25Q128FV_chip_deSELECT;
    
    PIC32MZ2048EFM100_delay_uSECONDS(10);
    
    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_RESET_DEVICE_command);  
    W25Q128FV_chip_deSELECT; 

    PIC32MZ2048EFM100_delay_mSECONDS(1);   //tRST 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_WAIT_BUSY(void)
{
	/*Wait untill the operation has complete (BUSY ='0')*/
	unsigned char status;
    
    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_READ_STATUS_REGISTER_1_command);      
	do
	{
		status=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00); //Read data
		status=status & 0x01;   
	}
	while(status==0x01);
    W25Q128FV_chip_deSELECT;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_WAIT_WRITE_ENABLE(void)
{
	/*Wait untill the 'WRITE_ENABLE' bit is set (WEL='1')*/
	unsigned char status;
    
    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_READ_STATUS_REGISTER_1_command);      
	do
	{
		status=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00); //Read data
		status=status & 0x02;  
	}
	while(status==0x00);
    W25Q128FV_chip_deSELECT;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_WAIT_WRITE_DISABLE(void)
{
	/*Wait untill the 'WRITE_ENABLE' bit is set (WEL='0')*/
	unsigned char status;

    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_READ_STATUS_REGISTER_1_command);      
	do
	{
		status=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00); //Read data
		status=status & 0x02;  
	}
	while(status==0x02);
    W25Q128FV_chip_deSELECT;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_INITIAL(void)
{
    unsigned char data;
    
    PIC32MZ2048EFM100_delay_mSECONDS(100);   //Wait to VCC to stable

    W25Q128FV_RESET();

    /*Test the 'WEL' bit*/
    W25Q128FV_WRITE_ENABLE();
    W25Q128FV_WAIT_WRITE_ENABLE();
    data=W25Q128FV_READ_STATUS(W25Q128FV_READ_STATUS_REGISTER_1_command);
    printf("\rdata=%x",data);   //0x20
    W25Q128FV_WRITE_DISABLE();
    W25Q128FV_WAIT_WRITE_DISABLE();
    data=W25Q128FV_READ_STATUS(W25Q128FV_READ_STATUS_REGISTER_1_command);
    printf("\rdata=%x",data);   //0x00

    /*Device ID*/
    W25Q128FV_READ_MANUFACTURE_DEVICE_ID();
    W25Q128FV_READ_UNIQUE_ID_NUMBER();
    W25Q128FV_READ_JEDEC_ID();
    
    /*Set the status registers*/
    W25Q128FV_WRITE_STATUS(W25Q128FV_WRITE_STATUS_REGISTER_1_command,W25Q128FV_PROTECT_MEMORY_all);
    data=W25Q128FV_READ_STATUS(W25Q128FV_READ_STATUS_REGISTER_1_command);
    printf("\rREGISTER_1=%x",data); //0x1c 
    
    data=W25Q128FV_READ_STATUS(W25Q128FV_READ_STATUS_REGISTER_2_command);
    data=data & 0b00000010;
    W25Q128FV_WRITE_STATUS(W25Q128FV_WRITE_STATUS_REGISTER_2_command,data);
    printf("\rREGISTER_2=%x",data); //0x00 / 0x02 
    
    W25Q128FV_WRITE_STATUS(W25Q128FV_WRITE_STATUS_REGISTER_3_command,0x60);
    data=W25Q128FV_READ_STATUS(W25Q128FV_READ_STATUS_REGISTER_3_command);
    printf("\rREGISTER_3=%x",data); //0x60      

    printf("\rW25Q128FV ready (memory protection on)");
    
    printf("\rDo you want to BOOT? (y/n)");
    do
    {
        data=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
    }
    while(data=='\0');
    if(data=='y') 
    {
        W25Q128FV_BOOT_MEMORY();
    }
        
    //PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_5,SPI_mode_0,SPI_baud_rate_50MhzMAX);

}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_SAVE_PICTURE(unsigned char *pixel)
{
    unsigned long position,write_index=0,limit=20070;
    unsigned int page_counter=0;
    
    for(position=0;position<limit;position++)
    {
        if(page_counter==0 && (limit-position)<256)
        {
            for(;position<limit;position++)
            {
                w25q128fv_data[page_counter]=pixel[position];
                page_counter++;                
            }
            W25Q128FV_WRITE_PAGE(write_index,page_counter);
            page_counter=0;
        }
        else
        {
            w25q128fv_data[page_counter]=pixel[position];
            page_counter++;
            if(page_counter==256)
            {
                W25Q128FV_WRITE_PAGE(write_index,256);
                write_index=write_index + 256;
                page_counter=0;
            }
        }
    } 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void W25Q128FV_PRINT_TO_TFT(unsigned long address,unsigned int length,unsigned int height)
{  
    unsigned long count,land; 
    unsigned char high_byte,low_byte;

    ILI9341_SPI_PAGE_ADDRESS_SET(w25q128fv_page_start,(w25q128fv_page_start+height-1));    
    ILI9341_SPI_COLUMN_ADDRESS_SET(w25q128fv_column_start,(w25q128fv_column_start+length-1));  
    
    land=length * height; 
    
    ILI9341_chip_SELECT;
    ILI9341_DCX=0;                                                              //Control pin: command
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(ILI9341_use_SPI_module,0x2c);         //Command
    ILI9341_DCX=1;  //Control pin: data
    ////////////////////////////////////////////////////////////////    
    W25Q128FV_WAIT_BUSY();
    
    W25Q128FV_chip_SELECT; 
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_FAST_READ_command);        
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address>>16));  //Write address (A23-A16)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address>>8));   //Write address (A15-A8)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,(address));      //Write address (A7-A0) 
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00);           //Dummy clocks for 'FAST_READ' command
    ////////////////////////////////////////////////////////////////
    for(count=0;count<land;count++)
    {
        low_byte=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00);  //Read data
        high_byte=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,0x00);  //Read data

        ILI9341_SPI_FAST_WRITE(high_byte);  //Data, high byte
        ILI9341_SPI_FAST_WRITE(low_byte);     //Data, low byte                  
    }
    W25Q128FV_chip_deSELECT;
    ILI9341_chip_deSELECT;      
}
void W25Q128FV_SAVE_PICTURE_FROM_microSD(unsigned long index,unsigned long address)
{  
    w25q128fv_save_address=address; //The address for first byte

    w25q128fv_first_sector_flag=1;  //Sign the first page
    
    w25q128fv_pages_saved=0;        //Count total pages saved
   
    microSD_FAT32_file_action_READ_FILE(microSD_MODE_index,index,0,microSD_with_W25Q128FV,0,0);
    
    printf("\rPages_saved=%d",w25q128fv_pages_saved);    
}
void microSD_FAT32_action_with_data_SAVE_ON_W25Q128FV(signed long long file_size,unsigned long cluster_to_read)
{
    unsigned int data_place;
    unsigned long sector_number;
    
    w25q128fv_size_of_the_picture=file_size;
    w25q128fv_bytes_to_save=0;  //Reset    

    while(w25q128fv_size_of_the_picture>0)                                                                                              //Read the file
    {
        microSD_temp_address_in_SECTORS=cluster_to_read - 2;                                                        //First cluster is '2' ('0' and '1' doesn't exist!)
        microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS * microSD_FAT32_Sectors_per_Cluster;
        microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_ROOT_and_DATA_Region_start;

        for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && w25q128fv_size_of_the_picture>0;sector_number++)   //Read the cluster
        {
            microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);
            
            ////////////////////////////////////////////////////////////
            if(microSD_flag==microSD_CARD_NOT_ERROR)
            {
                if(w25q128fv_first_sector_flag==1)
                {
                    data_place=86;  //Jump to the end of BMP header
                    w25q128fv_first_sector_flag=0;
                }
                else
                {
                    data_place=16;
                }                    
                    
                for(;data_place<528 && w25q128fv_size_of_the_picture>0;data_place++)    //Read the deata reaf from the microSD, and save it on W25Q128FV
                {
                    w25q128fv_data[w25q128fv_bytes_to_save]=microSD_data[data_place];   //Save in arr for later (to write)
                    
                    w25q128fv_size_of_the_picture--;    //Total size of the picture
                    w25q128fv_bytes_to_save++;          //Count untill 256 = one page 
                    
                    if(w25q128fv_bytes_to_save==256)   //Check if 256 bytes (one page) is ready
                    {
                        W25Q128FV_WRITE_PAGE(w25q128fv_save_address,256);   //Save the page
                        w25q128fv_save_address=w25q128fv_save_address + 256;//Increament to the first byte on next page
                        w25q128fv_bytes_to_save=0;  //Reset 
                    
                        w25q128fv_pages_saved++;
                    }
                }
            }
            else
            {
                w25q128fv_size_of_the_picture=0;                                                                                        //Stop because error
                microSD_flag==microSD_CARD_ERROR;
            }            
            ////////////////////////////////////////////////////////////           
            microSD_temp_address_in_SECTORS++;
        }

        cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
        if(microSD_flag==microSD_CARD_ERROR && cluster_to_read==0x00000000 && cluster_to_read==0x00000001 && (cluster_to_read>=0x0ffffff0 || cluster_to_read<=0x0ffffff7))
        {
            w25q128fv_size_of_the_picture=0;                                                                                            //Stop because error
            microSD_flag==microSD_CARD_ERROR;
        }
    }
    
    if(w25q128fv_bytes_to_save>0)
    {
        W25Q128FV_WRITE_PAGE(w25q128fv_save_address,w25q128fv_bytes_to_save);   //Save the page
                    
        w25q128fv_pages_saved++;        
    }
}


void W25Q128FV_BOOT_MEMORY(void)
{
    printf("\rBOOT MODE");

    printf("\rMemory protection off");
    W25Q128FV_WRITE_STATUS(W25Q128FV_WRITE_STATUS_REGISTER_1_command,W25Q128FV_PROTECT_MEMORY_none);
    PIC32MZ2048EFM100_delay_mSECONDS(1);
    
    printf("\rErase chip (1 minute)...");
    W25Q128FV_ERASE_DATA(W25Q128FV_CHIP_ERASE_command,0);   //Erase all pictures on chip
 
    /////////////////////////////////////////////////////////////////////////
    W25Q128FV_SAVE_PICTURE_FROM_microSD(34,W25Q128FV_picture_1_ADDRESS);      
    W25Q128FV_SAVE_PICTURE_FROM_microSD(38,W25Q128FV_picture_2_ADDRESS);  
    W25Q128FV_SAVE_PICTURE_FROM_microSD(39,W25Q128FV_picture_3_ADDRESS);  
  
    W25Q128FV_SAVE_PICTURE_FROM_microSD(28,W25Q128FV_picture_4_ADDRESS);  
    W25Q128FV_SAVE_PICTURE_FROM_microSD(29,W25Q128FV_picture_5_ADDRESS); 
    W25Q128FV_SAVE_PICTURE_FROM_microSD(30,W25Q128FV_picture_6_ADDRESS);  
    W25Q128FV_SAVE_PICTURE_FROM_microSD(31,W25Q128FV_picture_7_ADDRESS);  
    W25Q128FV_SAVE_PICTURE_FROM_microSD(32,W25Q128FV_picture_8_ADDRESS);   
    W25Q128FV_SAVE_PICTURE_FROM_microSD(33,W25Q128FV_picture_9_ADDRESS);
    /////////////////////////////////////////////////////////////////////////
    
    printf("\rdone!");
    
    PIC32MZ2048EFM100_delay_mSECONDS(1);    
    W25Q128FV_WRITE_STATUS(W25Q128FV_WRITE_STATUS_REGISTER_1_command,W25Q128FV_PROTECT_MEMORY_all); 
    printf("\rMemory protection on");    
}

void W25Q128FV_POWER_DOWN(void)
{
    W25Q128FV_WAIT_BUSY();

    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_POWER_DOWN_command);        
    W25Q128FV_chip_deSELECT;
    
    PIC32MZ2048EFM100_delay_uSECONDS(10);   //tDP
    
    printf("\rPower down mode on");
    //Now entered to power-down mode, except to 'RELEASE_POWER_DOWN' command no commands will excepted
}
void W25Q128FV_POWER_UP(void)
{
    W25Q128FV_chip_SELECT;
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(W25Q128FV_use_SPI_module,W25Q128FV_RELEASE_POWER_DOWN_command);        
    W25Q128FV_chip_deSELECT;
    
    PIC32MZ2048EFM100_delay_uSECONDS(10);   //tRES1
    
    printf("\rPower down mode off");      
}
    
    

      