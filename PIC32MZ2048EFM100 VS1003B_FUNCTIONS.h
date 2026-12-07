//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                      PIC32MZ2048EFM100 - VS1003B DRIVER - FUNCTIONS                                      //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/spi/plib_spi.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//SCI and SDI protocols:
void VS1003B_WRITE_COMMAND(unsigned char address,unsigned int command);
unsigned int VS1003B_READ_COMMAND(unsigned char address);
void VS1003B_SDI_WRITE(unsigned char data);
//Resets:
void VS1003B_HARDWARE_RESET(void);
void VS1003B_SOFTEARE_RESET(void);
//Tests:
unsigned int VS1003B_SDI_TEST_memory_test(void);
void VS1003B_SDI_TEST_sine_test(void);
//Volume and bass
void VS1003B_VOLUME_SCALE(void);
void VS1003B_BASS_SCALE(void);
//When playing music:
unsigned char VS1003B_CHECK_KEYS(void); //PAUSE/PLAY, STOP, VOLUME UP, VOLUME DOWN, BASS UP, BASS DOWN
void VS1003B_STOP_WAV_DECODING(void);
void VS1003B_ZEROS_AFTER_SONG(void);
//With EEPROM 24FC1026
void VS1003B_READ_SETTING_FROM_EEPROM_24FC1026(void);
void VS1003B_WRITE_SETTING_TO_EEPROM_24FC1026(void);


//For recording:
unsigned int VS1003B_READ_COMMAND_FOR_RECORDING(unsigned char address);
void VS1003B_UPDATE_WAVE_HEADER_AFTER_RECORDING(unsigned long wave_cluster);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_WRITE_COMMAND(unsigned char address,unsigned int command)
{ 
    while(VS1003B_DREQ==0);                     //Wait until DREQ is high
    DELAY_50nsec;
    
    SDI_chip_SELECT=1;
    SCI_chip_SELECT=0;
    DELAY_50nsec;
    
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,0x02);        //Write instruction
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,address);      //Address
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,command>>8);   //MSB - data
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,command);     //LSB - data
    SCI_chip_SELECT=1;
    DELAY_50nsec;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B READ COMMAND***  //////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int VS1003B_READ_COMMAND(unsigned char address)
{
    unsigned int command_1,command_2;

    while(VS1003B_DREQ==0);                     //Wait until DREQ is high
    DELAY_50nsec;
    
    SDI_chip_SELECT=1;
    SCI_chip_SELECT=0;
    DELAY_50nsec;
    
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,0x03);             //Write instruction
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,address);          //Address
    command_1=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,0xff);   //MSB - data
    command_2=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,0xff);   //LSB - data
    SCI_chip_SELECT=1; 
    command_1=(command_1 << 8) | command_2;
    DELAY_50nsec;
    
    return command_1;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B SDI WRITE***  /////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_SDI_WRITE(unsigned char data)
{
    /*This function works with 200Mhz PIC32MZ, for fast MCU add delays*/
    PLIB_SPI_BufferWrite(VS1003B_use_SPI_module,data); 
    while(PLIB_SPI_IsBusy(VS1003B_use_SPI_module));     //Wait to all transmits done
    PLIB_SPI_BufferRead(VS1003B_use_SPI_module);        //Read to clear the buffer (reset)
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B HARDWARE RESET***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_HARDWARE_RESET(void)
{
    VS1003B_XRESRT=0;   //Hardware reset
    PIC32MZ2048EFM100_delay_mSECONDS(1);
    
    SCI_chip_SELECT=1;
    SDI_chip_SELECT=1;
    
    PIC32MZ2048EFM100_delay_mSECONDS(10);
    VS1003B_XRESRT=1;   //Hardware unreset
    PIC32MZ2048EFM100_delay_mSECONDS(10);

    VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,0xffff);//Immediately switch analog off

    VS1003B_WRITE_COMMAND(VS1003B_reg_AUDATA_address,10);  //Slowing down analog parts startup
    PIC32MZ2048EFM100_delay_mSECONDS(100);

    VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,0xfefe); //Switch on the analog parts
    VS1003B_WRITE_COMMAND(VS1003B_reg_AUDATA_address,44101); // 44.1kHz stereo

    VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,0x2020);    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B SOFTEARE RESET***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_SOFTEARE_RESET(void)
{   
    VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,0x0804);    //SM_SETTOZERO='1' - reset

    PIC32MZ2048EFM100_delay_mSECONDS(1);
    while(VS1003B_DREQ==0);                         //Wait until DREQ is high
    PIC32MZ2048EFM100_delay_mSECONDS(1);

    SCI_chip_SELECT=1;
    SDI_chip_SELECT=0;
    VS1003B_SDI_WRITE(0);
    VS1003B_SDI_WRITE(0);
    VS1003B_SDI_WRITE(0);
    VS1003B_SDI_WRITE(0);
    SDI_chip_SELECT=1;

    PIC32MZ2048EFM100_delay_mSECONDS(50);    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B TESTS***  /////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int VS1003B_SDI_TEST_memory_test(void)
{
    unsigned int test_result;

    VS1003B_XRESRT=0;   //Hardware reset
    PIC32MZ2048EFM100_delay_mSECONDS(100);
    SCI_chip_SELECT=1;
    SDI_chip_SELECT=1;
    VS1003B_XRESRT=1;   //Hardware unreset    
    PIC32MZ2048EFM100_delay_mSECONDS(100);    

    VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,0x0820);//SM_SDINEW='1', SM_TESTS='1'-enable SDI tests   
    while(VS1003B_DREQ==0);                     //Wait until DREQ is high

    SCI_chip_SELECT=1;
    SDI_chip_SELECT=0; 
    VS1003B_SDI_WRITE(0x4d); //Command
    VS1003B_SDI_WRITE(0xea); //Command
    VS1003B_SDI_WRITE(0x6d); //Command
    VS1003B_SDI_WRITE(0x54); //Command 
    VS1003B_SDI_WRITE(0x00);
    VS1003B_SDI_WRITE(0x00);
    VS1003B_SDI_WRITE(0x00);
    VS1003B_SDI_WRITE(0x00);
    SDI_chip_SELECT=1;

    PIC32MZ2048EFM100_delay_SECONDS(2);
    test_result=VS1003B_READ_COMMAND(VS1003B_reg_HDAT0_address);    
    printf("\rHDAT0=%x",test_result);//Should be=807fh
    
    if(test_result==0x807f)
    {
        test_result=1;  //All ok
    } 
    else
    {
        test_result=0;  //Error
    }     
    return test_result;
}    
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B TESTS***  /////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////    
void VS1003B_SDI_TEST_sine_test(void)
{
    VS1003B_XRESRT=0;   //Hardware reset
    PIC32MZ2048EFM100_delay_mSECONDS(100);
    SCI_chip_SELECT=1;
    SDI_chip_SELECT=1;
    VS1003B_XRESRT=1;   //Hardware unreset    
    PIC32MZ2048EFM100_delay_mSECONDS(100);  
    
    VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,0x0820);//SM_SDINEW='1', SM_TESTS='1'-enable SDI tests    
    while(VS1003B_DREQ==0);                     //Wait until DREQ is high

    SCI_chip_SELECT=1;
    SDI_chip_SELECT=0; 
    VS1003B_SDI_WRITE(0x53); //Command
    VS1003B_SDI_WRITE(0xef); //Command
    VS1003B_SDI_WRITE(0x6e); //Command
    VS1003B_SDI_WRITE(0x10); //Sample rate index='000'=44100 Hz, sine skip speed='10000'=16
    /*
    * By the formula:
    * Fout= Sample rate index * sine skip speed / 128
    * Fout= 44100 * 16 / 128 = 5,512.5 Hz
    */
    VS1003B_SDI_WRITE(0x00);
    VS1003B_SDI_WRITE(0x00);
    VS1003B_SDI_WRITE(0x00);
    VS1003B_SDI_WRITE(0x00);
    SDI_chip_SELECT=1;

    PIC32MZ2048EFM100_delay_SECONDS(3); //Delay to hear the sound

    /*TO STOP THE TEST*/
    while(VS1003B_DREQ==0);                     //Wait until DREQ is high

    SCI_chip_SELECT=1;
    SDI_chip_SELECT=0; 
    VS1003B_SDI_WRITE(0x45); //Command
    VS1003B_SDI_WRITE(0x78); //Command
    VS1003B_SDI_WRITE(0x69); //Command
    VS1003B_SDI_WRITE(0x74); //Command
    VS1003B_SDI_WRITE(0x00);
    VS1003B_SDI_WRITE(0x00);
    VS1003B_SDI_WRITE(0x00);
    VS1003B_SDI_WRITE(0x00);
    SDI_chip_SELECT=1; 
    
    printf("\rFINISHED!");    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B SET VOLUME***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_VOLUME_SCALE(void)
{
    switch(vs1003b_volume)
    {
        case 0:  VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_0);      break;  //Mute          
        case 1:  VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_10);     break;
        case 2:  VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_20);     break;
        case 3:  VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_30);     break;
        case 4:  VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_40);     break;
        case 5:  VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_50);     break;
        case 6:  VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_60);     break;
        case 7:  VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_70);     break;
        case 8:  VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_80);     break;
        case 9:  VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_90);     break; 
        case 10: VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_100);    break;          
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B SET BASS***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_BASS_SCALE(void)
{
    switch(vs1003b_bass)
    {
        case 0:  VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_0);      break;  //Mute          
        case 1:  VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_10);     break;
        case 2:  VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_20);     break;
        case 3:  VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_30);     break;
        case 4:  VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_40);     break;
        case 5:  VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_50);     break;
        case 6:  VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_60);     break;
        case 7:  VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_70);     break;
        case 8:  VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_80);     break;
        case 9:  VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_90);     break; 
        case 10: VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_100);    break;          
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B ZEROS AFTER SONG***  //////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char VS1003B_CHECK_KEYS(void)
{
    unsigned char stop=0;
    
    if(VS1003B_PAUSE_PLAY_MUSIC==1)
    {
        printf("\rPAUSE PRESSED");
        /*PLUES/PLAY pressed*/
        PIC32MZ2048EFM100_delay_mSECONDS(200);
        while(VS1003B_PAUSE_PLAY_MUSIC==0); //Wait to press again to continue
        printf("\rPLAY PRESSED");
        PIC32MZ2048EFM100_delay_mSECONDS(200);  
    }
            
    if(VS1003B_STOP_MUSIC==1)
    {
        printf("\rSTOP PRESSED");
        stop=1;    //Stop reading the file       
        VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_0);//Mute-Because we stop the song in the middle-we must mute the volume, so the noises won't hear 
        
        if(vs1003b_kind_of_song==2) //WAV
        {
            VS1003B_STOP_WAV_DECODING();    
        }
    }
            
    if(VS1003B_VOLUME_UP==1) 
    {
        if(vs1003b_kind_of_song==2) //WAV
        {
            PIC32MZ2048EFM100_delay_mSECONDS(100);  //This delay is between pushes
        }
        if(vs1003b_volume<10)
        {
            vs1003b_volume++;
            VS1003B_VOLUME_SCALE();
            printf("\rVOLUME=%d",vs1003b_volume*10);
        }
    }
            
    if(VS1003B_VOLUME_DOWN==1) 
    {
        if(vs1003b_kind_of_song==2) //WAV
        {
            PIC32MZ2048EFM100_delay_mSECONDS(100);  //This delay is between pushes
        }      
        if(vs1003b_volume>0)
        {
            vs1003b_volume--;
            VS1003B_VOLUME_SCALE();
            printf("\rVOLUME=%d",vs1003b_volume*10);
        }
    }
    
    if(VS1003B_BASS_UP==1) 
    {
        if(vs1003b_kind_of_song==2) //WAV
        {
            PIC32MZ2048EFM100_delay_mSECONDS(100);  //This delay is between pushes
        }
        if(vs1003b_bass<10)
        {
            vs1003b_bass++;
            VS1003B_BASS_SCALE();
            printf("\rBASS=%d",vs1003b_bass*10);
        }
    }
            
    if(VS1003B_BASS_DOWN==1) 
    {
        if(vs1003b_kind_of_song==2) //WAV
        {
            PIC32MZ2048EFM100_delay_mSECONDS(100);  //This delay is between pushes
        }      
        if(vs1003b_bass>0)
        {
            vs1003b_bass--;
            VS1003B_BASS_SCALE();
            printf("\rBASS=%d",vs1003b_bass*10);
        }
    }    
    return stop;    //'0'-do nothing, '1'-stop pressed    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B STOP WAV DECODING***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_STOP_WAV_DECODING(void)
{
    unsigned int data_1,data_2;
    unsigned char count;

    VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,0x0808); //SM_SDINEW='1', SM_OUTOFWAV='1' - jump out of WAV decoding

    do                                                              //Send data ('0') honouring DREQ until 'SCI_HDAT1' will clear
    {
        while(VS1003B_DREQ==0);                                     //Wait until DREQ is high
        SDI_chip_SELECT=0;
        for(count=0;count<32;count++)
        {
            VS1003B_SDI_WRITE(0);
        }
        SDI_chip_SELECT=1;
        
        data_1=VS1003B_READ_COMMAND(VS1003B_reg_MODE_address);  //Read the current value of MODE register
        data_2=VS1003B_READ_COMMAND(VS1003B_reg_HDAT1_address); //Read the current value of HDAT1 register
    }
    while(data_1!=0x0800 && data_2!=0);  
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B ZEROS AFTER SONG***  //////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_ZEROS_AFTER_SONG(void)
{
    unsigned char count;
    unsigned int bytes;

    SCI_chip_SELECT=1;
    SDI_chip_SELECT=1;

    for(bytes=0;bytes<2048;bytes++)
    {
        while(VS1003B_DREQ==0);                                     //Wait until DREQ is high
        SDI_chip_SELECT=0;
        for(count=0;count<32;count++)
        {
            VS1003B_SDI_WRITE(0);
        }
        SDI_chip_SELECT=1;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B ZEROS AFTER SONG***  //////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_READ_SETTING_FROM_EEPROM_24FC1026(void)
{
    unsigned char byte;
    
    vs1003b_volume=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_VS1003B_volume_address);
    vs1003b_bass=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_VS1003B_bass_address);
    
    //Last song played    
    EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_VS1003B_last_song_played_start_address,4); 
    
    VS1003B_song_INDEX=0;   //Reset
    for(byte=0;byte<4;byte++)
    {
        VS1003B_song_INDEX=VS1003B_song_INDEX<<8;        
        VS1003B_song_INDEX=VS1003B_song_INDEX + eeprom_24fc1026_data[byte]; //From high byte to low byte
    }
    
    if(VS1003B_song_INDEX==0)   //Index of '0' is wrong because the first index should be '1'!
    {
        VS1003B_song_INDEX=1;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B ZEROS AFTER SONG***  //////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_WRITE_SETTING_TO_EEPROM_24FC1026(void)
{
    unsigned char byte;
    unsigned long index;
    
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_VS1003B_volume_address,vs1003b_volume);
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_VS1003B_bass_address,vs1003b_bass);
   
    //Last song played
    index=VS1003B_song_INDEX;   //Use a variable so the global index of VS1003B won't change
    for(byte=4;byte>0;byte--)
    {
        EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_VS1003B_last_song_played_start_address+byte-1,index); //From low byte to high byte
        index=index>>8; 
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B UPDATE WAVE HEADER AFTER RECORDING***  ////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int VS1003B_READ_COMMAND_FOR_RECORDING(unsigned char address)
{
    unsigned int t=1;//250
    unsigned int command_1,command_2;

    while(VS1003B_DREQ==0);                     //Wait until DREQ is high

    SDI_chip_SELECT=1;
    SCI_chip_SELECT=0;
    PIC32MZ2048EFM100_delay_uSECONDS(1);
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,0x03);             //Write instruction
    PIC32MZ2048EFM100_delay_uSECONDS(1);
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,address);          //Address
    PIC32MZ2048EFM100_delay_uSECONDS(1);
    command_1=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,0x00);   //MSB - data
    PIC32MZ2048EFM100_delay_uSECONDS(1);
    command_1=command_1<<8;
    command_2=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(VS1003B_use_SPI_module,0x00);   //LSB - data
    PIC32MZ2048EFM100_delay_uSECONDS(1);
    command_1=command_1 | command_2;                //'OR' operation
    SCI_chip_SELECT=1;
    PIC32MZ2048EFM100_delay_uSECONDS(1);

    return command_1;    
}
void VS1003B_UPDATE_WAVE_HEADER_AFTER_RECORDING(unsigned long wave_cluster)
{
    /*GOOD !!!!!*/
    unsigned char a;
    unsigned long address,data,recorded_file_size;
    unsigned int data_byte_number;
    
    address=(((wave_cluster - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

    microSD_CMD_17_READ_BLOCK(address,512);
    
    printf("\rRECORD MODE: BLOCK: %lu",vs1003b_recording_wav_block_counts);

    recorded_file_size=vs1003b_recording_wav_block_counts * 256;    //RIFF header + ADPCM blocks
    
    data=recorded_file_size - 8;
    printf("\rRECORD MODE: CALCULATE vs_rec_file_size=%lu",data);       
    microSD_data[16+4]=data;        //Byte 0-LSByte
    microSD_data[16+5]=(data>>8);   //Byte 1
    microSD_data[16+6]=(data>>16);  //Byte 2
    microSD_data[16+7]=(data>>24);  //Byte 3-MSByte
    //////////////////////////////////////////////
    //printf("\rRECORD MODE: CALCULATE vs_rec_sample_rate=%lu",recording_sample_rate);
    //microSD_data[16+24]=recording_sample_rate;
    //microSD_data[16+25]=(recording_sample_rate>>8);
    //microSD_data[16+26]=(recording_sample_rate>>16);
    //microSD_data[16+27]=(recording_sample_rate>>24);
    //////////////////////////////////////////////
    //data=(recording_sample_rate * 256) / 505;  //For 8000Hz: sample rate=4055*8bit=32440 bps
    //printf("\rRECORD MODE: CALCULATE vs_rec_byte_rate=%lu",data);
    //microSD_data[16+28]=data;
    //microSD_data[16+29]=(data>>8);
    //microSD_data[16+30]=(data>>16);
    //microSD_data[16+31]=(data>>24);
    //////////////////////////////////////////////
    data=((recorded_file_size - 512) / 256) * 505;
    printf("\rRECORD MODE: CALCULATE vs_rec_num_of_samples=%lu",data);
    microSD_data[16+48]=data;
    microSD_data[16+49]=(data>>8);
    microSD_data[16+50]=(data>>16);
    microSD_data[16+51]=(data>>24);
    //////////////////////////////////////////////
    data=recorded_file_size - 512;
    printf("\rRECORD MODE: CALCULATE vs_rec_data_size=%lu",data);
    microSD_data[16+508]=data;
    microSD_data[16+509]=(data>>8);
    microSD_data[16+510]=(data>>16);
    microSD_data[16+511]=(data>>24);

    microSD_CMD_24_WRITE_BLOCK(address,512);
        
    printf("\rRIFF HEADER:");
    for(data_byte_number=16;data_byte_number<80;data_byte_number++)
    {
        a=data_byte_number % 16;
        if(a==0)
        {
            printf("\r");   
        }
        printf("%c |",microSD_data[data_byte_number]);
    }
    for(data_byte_number=512;data_byte_number<528;data_byte_number++)
    {
        a=data_byte_number % 16;
        if(a==0)
        {
            printf("\r");   
        }
        printf("%c |",microSD_data[data_byte_number]);
    }    
}

