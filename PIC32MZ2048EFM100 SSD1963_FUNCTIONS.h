//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                      PIC32MZ2048EFM100 - SSD1963 DRIVER - FUNCTIONS                                      //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Commands:
void SSD1963_SOFTWARE_RESET(void);
void SSD1963_SET_OPERATION_MODE(unsigned char mode);
void SSD1963_WRITE_COMMAND_WITHOUT_RETURN(unsigned char command,unsigned char *data,unsigned char number_of_data_bytes);
void SSD1963_SET_FORM_VIEW(unsigned char form_view,unsigned char eeprom_save);
void SSD1963_COLUMN_ADDRESS_SET(unsigned int column_start,unsigned int column_end);
void SSD1963_PAGE_ADDRESS_SET(unsigned int page_start,unsigned int page_end);
void SSD1963_POWER_SAVING_MODE(unsigned char mode);
//Appearance:
void SSD1963_TFT_SETTING(void);
void SSD1963_SET_IMAGE_POST_PROCESSOR(void);
void SSD1963_SPECIAL_COLOR_EFFECT(unsigned char effect,unsigned char eeprom_save);
//EEPROM 24FC1026:
void SSD1963_READ_SETTING_FROM_EEPROM_24FC1026(void);
//Draw line/square:
void SSD1963_DRAW_WHOLE_DISPLAY(unsigned int color);
void SSD1963_DRAW_LINE(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int width);
void SSD1963_DRAW_SQUARE_EXTERNAL(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height,unsigned int width_lines);
void SSD1963_DRAW_SQUARE_INTERNAL(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height);
void SSD1963_DRAW_SQUARE_AND_FILL(unsigned int external_color,unsigned int internal_color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height,unsigned int width_lines);
//Print pictures from internal memory (length & height are the size of the picture):
void SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(unsigned char *pixel);
void SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(unsigned char *pixel,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height);
//Print pictures from microSD (length & height are the size of the picture):
void SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(unsigned long index,unsigned char ssd1963_slidshow);
void SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(unsigned long index,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height);
void microSD_FAT32_action_with_data_SHOW_ON_TFT_SSD1963(signed long long file_size,unsigned long cluster_to_read);
unsigned char microSD_READ_BLOCK_AND_SEND_TO_SSD1963_FULL_SCREEN(unsigned long address,unsigned long block_len);
unsigned char microSD_READ_BLOCK_AND_SEND_TO_SSD1963_NOT_FULL_SCREEN(unsigned long address,unsigned long block_len);
//Slidshow
void SSD1963_PICTURE_SLIDESHOW(unsigned char device,unsigned char *pixel,unsigned long index,unsigned char direction,unsigned long delay_in_msec);
void SSD1963_EXIT_PICTURES_SLIDESHOW(void);
void SSD1963_VERTICAL_SCROLLING_START_ADDRESS(unsigned int start_page);
void SSD1963_ALL_PICTURES_SLIDESHOW(unsigned long index);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_SOFTWARE_RESET(void)
{
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x01); //Command
    SSD1963_chip_deSELECT; 
    
    PIC32MZ2048EFM100_delay_mSECONDS(10);                                //Delay to load the default values 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_SET_OPERATION_MODE(unsigned char mode)
{
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;   
    PIC32MZ2048EFM100_PMP_WRITE(mode); //Command
    SSD1963_chip_deSELECT; 
    
    if(mode==SSD1963_operation_mode_ENTER_SLEEP_MODE || mode==SSD1963_operation_mode_SLEEP_OUT)
    {
        PIC32MZ2048EFM100_delay_mSECONDS(5);                              //Delay to the internal hardware
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_WRITE_COMMAND_WITHOUT_RETURN(unsigned char command,unsigned char *data,unsigned char number_of_data_bytes)
{
    unsigned char place;

    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(command);    //Command               
    SSD1963_DCX=1;//Control pin: data  
    for(place=0;place<number_of_data_bytes;place++)
	{
        PIC32MZ2048EFM100_PMP_WRITE(data[place]);
	} 
    SSD1963_chip_deSELECT;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_SET_FORM_VIEW(unsigned char form_view,unsigned char eeprom_save)
{
    /*
     * Use this function BEFOR send the picture/draw to the display.
     */
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;   
    PIC32MZ2048EFM100_PMP_WRITE(0x36);                     //Command
    SSD1963_DCX=1;                                                                          //Control pin: data  
    PIC32MZ2048EFM100_PMP_WRITE(form_view | SSD1963_SET_color_ORDER);      
    SSD1963_chip_deSELECT;
    
    if(eeprom_save==SSD1963_with_EEPROM_24FC1026_save)
    {
        EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_form_view_address,form_view);         
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_COLUMN_ADDRESS_SET(unsigned int column_start,unsigned int column_end)
{
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT; 
    PIC32MZ2048EFM100_PMP_WRITE(0x2a);         //Command
    SSD1963_DCX=1;                                                              //Control pin: data   
    PIC32MZ2048EFM100_PMP_WRITE(column_start>>8);  //Data, high byte, SC15-SC8
    PIC32MZ2048EFM100_PMP_WRITE(column_start);     //Data, low byte,  SC7-SC0
    PIC32MZ2048EFM100_PMP_WRITE(column_end>>8);    //Data, high byte, EC15-EC8
    PIC32MZ2048EFM100_PMP_WRITE(column_end);       //Data, low byte,  EC7-EC0
    SSD1963_chip_deSELECT;   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_PAGE_ADDRESS_SET(unsigned int page_start,unsigned int page_end)
{
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;   
    PIC32MZ2048EFM100_PMP_WRITE(0x2b);         //Command
    SSD1963_DCX=1;                                                              //Control pin: data    
    PIC32MZ2048EFM100_PMP_WRITE(page_start>>8);  //Data, high byte, SP15-SP8
    PIC32MZ2048EFM100_PMP_WRITE(page_start);     //Data, low byte,  SP7-SP0
    PIC32MZ2048EFM100_PMP_WRITE(page_end>>8);    //Data, high byte, EP15-EP8
    PIC32MZ2048EFM100_PMP_WRITE(page_end);       //Data, low byte,  EP7-EP0
    SSD1963_chip_deSELECT;   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_POWER_SAVING_MODE(unsigned char mode)
{ 
    switch(mode)
    {
        case SSD1963_power_saving_DISPLAY_enter:
            for(ssd1963_brightness=50;ssd1963_brightness>0;ssd1963_brightness--)
            {
                SSD1963_SET_IMAGE_POST_PROCESSOR(); 
                PIC32MZ2048EFM100_delay_mSECONDS(30);   
            }  
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_OFF);    
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_ENTER_SLEEP_MODE);            
            break;
        case SSD1963_power_saving_DISPLAY_exit:
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_SLEEP_OUT); 
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_ON);
            for(ssd1963_brightness=0;ssd1963_brightness<50;ssd1963_brightness++)
            {
                SSD1963_SET_IMAGE_POST_PROCESSOR(); 
                PIC32MZ2048EFM100_delay_mSECONDS(30);   
            }             

            ssd1963_brightness=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_brightness_address);
            SSD1963_SET_IMAGE_POST_PROCESSOR();           
            break;
        case SSD1963_power_saving_DISPLAY_and_SSD1963_enter:
            SSD1963_DCX=0;                                                              //Control pin: command    
            SSD1963_chip_SELECT;
            PIC32MZ2048EFM100_PMP_WRITE(SSD1963_operation_mode_ENTER_DEEP_SLEEP);                 
            SSD1963_chip_deSELECT;
            ssd1963_brightness=0;   SSD1963_SET_IMAGE_POST_PROCESSOR();
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_OFF); 
            printf("\rSSD1963 on deep sleep");              
            break;
        case SSD1963_power_saving_DISPLAY_and_SSD1963_exit:
            SSD1963_DCX=1;//Control pin: data            
            SSD1963_chip_SELECT;                
            PIC32MZ2048EFM100_PMP_READ();   //Dummy read
            PIC32MZ2048EFM100_PMP_READ();   //Dummy read
            SSD1963_chip_deSELECT;
    
            PIC32MZ2048EFM100_delay_uSECONDS(1);
    
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_SLEEP_OUT); 
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_ON); 
            
            ssd1963_brightness=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_brightness_address);
            SSD1963_SET_IMAGE_POST_PROCESSOR();
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_ON); 
            
            printf("\rSSD1963 exit deep sleep");             
            break;            
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_TFT_SETTING(void)
{
    /*Setting contrast, brightness and satiration (resolution= 0 to 255*/
    
    unsigned char key,exit_flag=0;
    
    //Load the setting:
    ssd1963_contrast=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_contrast_address);
    ssd1963_brightness=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_brightness_address);
    ssd1963_saturation=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_saturation_address);    
    
    do
    {
        printf("\rContrast: %d   Brightness: %d   Saturation: %d",ssd1963_contrast,ssd1963_brightness,ssd1963_saturation);
        do
        {
            key=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
        }
        while(key=='\0');
        
        /////////////////////////Contrast
        if(key=='a')    //Up
        {
            if(ssd1963_contrast<250)
            {
                ssd1963_contrast=ssd1963_contrast + 25;
            }
            else
            {
                ssd1963_contrast=25;              
            }
        }
        if(key=='b')    //Down
        {
            if(ssd1963_contrast>25)
            {
                ssd1963_contrast=ssd1963_contrast - 25;
            }
            else
            {
                ssd1963_contrast=250;
            }     
        }
        SSD1963_SET_IMAGE_POST_PROCESSOR(); //Set the SSD1963  
        /////////////////////////Brightness
        if(key=='c')    //Up
        {
            if(ssd1963_brightness<250)
            {
                ssd1963_brightness=ssd1963_brightness + 25;
            }
            else
            {
                ssd1963_brightness=25;              
            }
        }
        if(key=='d')    //Down
        {
            if(ssd1963_brightness>25)
            {
                ssd1963_brightness=ssd1963_brightness - 25;
            }
            else
            {
                ssd1963_brightness=250;
            }    
        }
        SSD1963_SET_IMAGE_POST_PROCESSOR(); //Set the SSD1963   
        /////////////////////////Saturation
        if(key=='e')    //Up
        {
            if(ssd1963_saturation<250)
            {
                ssd1963_saturation=ssd1963_saturation + 25;
            }
            else
            {
                ssd1963_saturation=25;              
            }
        }
        if(key=='f')    //Down
        {
            if(ssd1963_saturation>25)
            {
                ssd1963_saturation=ssd1963_saturation - 25;
            }
            else
            {
                ssd1963_saturation=250;
            }                      
        }
        SSD1963_SET_IMAGE_POST_PROCESSOR(); //Set the SSD1963  
        /////////////////////////Reset to default
        if(key=='r')    
        {
            ssd1963_contrast=75;
            ssd1963_brightness=125;
            ssd1963_saturation=75;                   
        }
        SSD1963_SET_IMAGE_POST_PROCESSOR(); //Set the SSD1963  
        /////////////////////////Exit
        if(key=='s')    
        {
            exit_flag=1;
        }        
                
        PIC32MZ2048EFM100_delay_mSECONDS(10);
    }
    while(exit_flag==0);
    
    /*Save the setting in EEPROM 24FC1026*/
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_contrast_address,ssd1963_contrast);
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_brightness_address,ssd1963_brightness);
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_saturation_address,ssd1963_saturation);
    
    printf("\rDISPLAY SETTING SAVED");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_SET_IMAGE_POST_PROCESSOR(void)
{
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0xbc);    //Command               
    SSD1963_DCX=1;//Control pin: data  
    PIC32MZ2048EFM100_PMP_WRITE(ssd1963_contrast);
    PIC32MZ2048EFM100_PMP_WRITE(ssd1963_brightness); 
    PIC32MZ2048EFM100_PMP_WRITE(ssd1963_saturation);
    PIC32MZ2048EFM100_PMP_WRITE(0x01);  //Enable post processor    
    SSD1963_chip_deSELECT;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_SPECIAL_COLOR_EFFECT(unsigned char effect,unsigned char eeprom_save)
{
    switch(effect)
    {
        case SSD1963_special_color_effect_CONVERT_BITS:
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_INVERSION_ON);
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_IDLE_MODE_OFF);            
            break;
        case SSD1963_special_color_effect_8_COLORS:
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_INVERSION_OFF);            
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_IDLE_MODE_ON);
            break; 
        case SSD1963_special_color_effect_CONVERT_BITS_and_8_COLORS:
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_INVERSION_ON);
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_IDLE_MODE_ON);            
            break; 
        case SSD1963_special_color_effect_NORMAL:
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_INVERSION_OFF);
            SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_IDLE_MODE_OFF); 
            break;             
    }
    
    if(eeprom_save==SSD1963_with_EEPROM_24FC1026_save)
    {
        EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_special_color_efect_address,effect);    
    }    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_READ_SETTING_FROM_EEPROM_24FC1026(void)
{
    unsigned char byte;
   
    printf("\rSSD1963 setting uploading from EEPROM 24FC1026:");
    ssd1963_contrast=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_contrast_address);
    printf("\rContrast = %d",ssd1963_contrast);
    ssd1963_brightness=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_brightness_address);
    printf("\rBrightness = %d",ssd1963_brightness);
    ssd1963_saturation=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_saturation_address);
    printf("\rSaturation = %d",ssd1963_saturation);    
    SSD1963_SET_IMAGE_POST_PROCESSOR();

    byte=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_form_view_address);
    printf("\rForm view = %x",byte);    
    SSD1963_SET_FORM_VIEW(byte,SSD1963_with_EEPROM_24FC1026_dont_save);
    byte=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_special_color_efect_address);
    printf("\rSpecial color efect = %d",byte); 
    SSD1963_SPECIAL_COLOR_EFFECT(byte,SSD1963_with_EEPROM_24FC1026_dont_save);
    
    //Last picture on slidshow    
    EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_last_picture_slidshow_start_address,4); 
    
    SSD1963_picture_INDEX_on_SLIDSHOW=0;   //Reset
    for(byte=0;byte<4;byte++)
    {
        SSD1963_picture_INDEX_on_SLIDSHOW=SSD1963_picture_INDEX_on_SLIDSHOW<<8;        
        SSD1963_picture_INDEX_on_SLIDSHOW=SSD1963_picture_INDEX_on_SLIDSHOW + eeprom_24fc1026_data[byte]; //From high byte to low byte
    }
    
    if(SSD1963_picture_INDEX_on_SLIDSHOW==0)   //Index of '0' is wrong because the first index should be '1'!
    {
        SSD1963_picture_INDEX_on_SLIDSHOW=1;
    }
    
    printf("\rSSD1963 picture INDEX on SLIDSHOW = %d",SSD1963_picture_INDEX_on_SLIDSHOW);     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_DRAW_WHOLE_DISPLAY(unsigned int color)
{
    unsigned long pixel;
            
    SSD1963_PAGE_ADDRESS_SET(0,(SSD1963_vertical_size-1));    //Fill all pages
    SSD1963_COLUMN_ADDRESS_SET(0,(SSD1963_horizontal_size-1));  //Fill all columns
    
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;   
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    SSD1963_DCX=1;                                                              //Control pin: data  
    for(pixel=0;pixel<ssd1963_full_resolution_bytes;pixel++)    //480*272=130,560 pixels
    {
        //PIC32MZ2048EFM100_PMP_WRITE(color);   //Data-slow
        PLIB_PMP_MasterSend(PMP_ID_0,color);   //Data-fast
    }
    SSD1963_chip_deSELECT;  
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_DRAW_LINE(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int width)
{
    unsigned long count,land;
                                                      
    SSD1963_PAGE_ADDRESS_SET(page_start,(page_start+width));    
    SSD1963_COLUMN_ADDRESS_SET(column_start,(column_start+length));  
    
    land=(length * width) + width;
    
    SSD1963_DCX=0;                                                              //Control pin: command        
    SSD1963_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    SSD1963_DCX=1;  //Control pin: data
    for(count=0;count<land;count++)    
    {
        PIC32MZ2048EFM100_PMP_WRITE(color);   //data (don't change to the fastiest way - it doesn't work)
    }
    SSD1963_chip_deSELECT; 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_DRAW_SQUARE_EXTERNAL(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height,unsigned int width_lines)
{
    SSD1963_DRAW_LINE(color,page_start,column_start,length,width_lines);  //Up line 
    SSD1963_DRAW_LINE(color,(page_start+height),column_start,length,width_lines); //Down line  
    SSD1963_DRAW_LINE(color,page_start,column_start,width_lines,height);   //Left line
    SSD1963_DRAW_LINE(color,page_start,(column_start+length),width_lines,(height+width_lines));   //Right line 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_DRAW_SQUARE_INTERNAL(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height)
{
    SSD1963_DRAW_LINE(color,page_start,column_start,length,height);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_DRAW_SQUARE_AND_FILL(unsigned int external_color,unsigned int internal_color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height,unsigned int width_lines)
{
    unsigned int internal_page,internal_column,internal_length,internal_height;
    
    SSD1963_DRAW_SQUARE_EXTERNAL(external_color,page_start,column_start,length,height,width_lines);
    
    //Calculate the internal start position (page,column)
    internal_page   =page_start + width_lines;
    internal_column =column_start + width_lines;
    
    //Decrease the 4 external lines
    internal_length =length - width_lines;
    internal_height =height - width_lines;  

    SSD1963_DRAW_SQUARE_INTERNAL(internal_color,internal_page,internal_column,internal_length,internal_height);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(unsigned char *pixel)
{
    unsigned long position,limit;
    unsigned int data_16bit;
    
    limit=ssd1963_full_resolution_bytes + 70;
    
    SSD1963_PAGE_ADDRESS_SET(0,(SSD1963_vertical_size-1));    //Fill all pages
    SSD1963_COLUMN_ADDRESS_SET(0,(SSD1963_horizontal_size-1));  //Fill all columns
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;  
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    SSD1963_DCX=1;                                                              //Control pin: data
    /*
     * '70'-every BMP file has at the start 70 info (header) bytes, after this 70 bytes, the data starts
     * '153670'-number of bytes per BMP file (480*272= 130,560 *2(16 bits per one pixel)  =261,120 +70 bytes (header)
     */  
    for(position=70;position<limit;)
    {
        data_16bit=pixel[position];
        position++;
        data_16bit=(pixel[position]<<8) | data_16bit;
        position++;
        //PIC32MZ2048EFM100_PMP_WRITE(data_16bit);   //Data-slow
        PLIB_PMP_MasterSend(PMP_ID_0,data_16bit);   //Data-fast
    }
    SSD1963_chip_deSELECT;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(unsigned char *pixel,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height)
{
    unsigned long position=70,count,land; //'70'-every BMP file has at the start 70 info (header) bytes, after this 70 bytes, the data starts
    unsigned int data_16bit;

    SSD1963_PAGE_ADDRESS_SET(page_start,(page_start+height-1));    
    SSD1963_COLUMN_ADDRESS_SET(column_start,(column_start+length-1));  
    
    land=length * height; 
    
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    SSD1963_DCX=1;  //Control pin: data
    for(count=0;count<land;count++)
    {
        data_16bit=pixel[position];
        position++;
        data_16bit=(pixel[position]<<8) | data_16bit;
        position++;
        //PIC32MZ2048EFM100_PMP_WRITE(data_16bit);   //Data-slow
        PLIB_PMP_MasterSend(PMP_ID_0,data_16bit);   //Data-fast
    }
    SSD1963_chip_deSELECT;           
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(unsigned long index,unsigned char ssd1963_slidshow)
{
    SSD1963_PAGE_ADDRESS_SET(0,(SSD1963_vertical_size-1));    //Fill all pages
    SSD1963_COLUMN_ADDRESS_SET(0,(SSD1963_horizontal_size-1));  //Fill all columns

    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    SSD1963_DCX=1;  //Control pin: data
   
    ssd1963_picture_from_microsd_kind=SSD1963_PICTURE_FULL_SCREEN;
    ssd1963_file_flag=microSD_FAT32_file_action_READ_FILE(microSD_MODE_index,index,0,microSD_with_SSD1963,0,ssd1963_slidshow);

    SSD1963_chip_deSELECT; 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(unsigned long index,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height)
{
    SSD1963_PAGE_ADDRESS_SET(page_start,(page_start+height-1));    
    SSD1963_COLUMN_ADDRESS_SET(column_start,(column_start+length-1));  
    
    ssd1963_pixel_limit=length * height; 

    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    SSD1963_DCX=1;  //Control pin: data
    
    ssd1963_picture_from_microsd_kind=ILI9341_PICTURE_NOT_FULL_SCREEN;
    microSD_FAT32_file_action_READ_FILE(microSD_MODE_index,index,0,microSD_with_SSD1963,0,0);

    SSD1963_chip_deSELECT;     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_action_with_data_SHOW_ON_TFT_SSD1963(signed long long file_size,unsigned long cluster_to_read)
{
    unsigned char stop_flag=0;
    unsigned long sector_number;

    ssd1963_pixel_counter=0;//Count bytes (reset)
    
    switch(ssd1963_picture_from_microsd_kind)
    {
        case SSD1963_PICTURE_FULL_SCREEN:
            while(stop_flag==0) //Write to TFT untill limit bytes                                                                                              //Read the file
            {
                microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

                for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
                {
                    stop_flag=microSD_READ_BLOCK_AND_SEND_TO_SSD1963_FULL_SCREEN(microSD_temp_address_in_SECTORS,512);
                    microSD_temp_address_in_SECTORS++;
                    file_size=file_size-512;
                }

                cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
            }
            break;
        
        case SSD1963_PICTURE_NOT_FULL_SCREEN:
            while(stop_flag==0) //Write to TFT untill the limit number                                                                                            //Read the file
            {
                microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

                for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
                {
                    stop_flag=microSD_READ_BLOCK_AND_SEND_TO_SSD1963_NOT_FULL_SCREEN(microSD_temp_address_in_SECTORS,512);
                    microSD_temp_address_in_SECTORS++;
                    file_size=file_size-512;
                }

                cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
            }
            break;
    }              
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD READ BLOCK AND SEND TO VS1003B***  ////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_READ_BLOCK_AND_SEND_TO_SSD1963_FULL_SCREEN(unsigned long address,unsigned long block_len)
{
    /*
     * Command 17 - Read a block
     */
    unsigned char high_byte,low_byte,respons_R1=0xff,stop_flag=0;
    unsigned int data_byte_number,data_16bit;

    microSD_chip_SELECT;                                                                       //Enable CS
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0x51);                                                 //Command
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>24);                                          //Argument byte 4 (MSB)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>16);                                          //Argument byte 3
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>8);                                           //Argument byte 2
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address);                                              //Argument byte 1 (LSB)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);  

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
            if(ssd1963_pixel_counter==0)//For the first sector on the first cluster only (contain the BMP HEADER)
            {  
                for(data_byte_number=16;data_byte_number<86;data_byte_number++)   //The data start from place 16! and read dummy all the BMP HEADER (70 bytes)
                {
                    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff); //Dummy
                }
            }
            else
            {
                /*
                 * If we are on the first sector on first cluster, 'data_byte_number'=86 - where the data starts
                 * If any other sector, start from the first byte:
                 */
                data_byte_number=16;
            }

            for(;data_byte_number<block_len+16;)   //The data start from place 16!
            {
                low_byte=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);
                data_byte_number++;
                high_byte=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);
                data_byte_number++;

                ssd1963_pixel_counter=ssd1963_pixel_counter+2;

                if(ssd1963_pixel_counter<ssd1963_full_resolution_bytes+2)
                {
                    data_16bit=((high_byte<<8) | low_byte);
                    //PIC32MZ2048EFM100_PMP_WRITE(data_16bit);   //Data-slow
                    PLIB_PMP_MasterSend(PMP_ID_0,data_16bit);   //Data-fast
                }
                else
                {
                    stop_flag=1;//To stop write to TFT (reached 153600 bytes)
                }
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

    return stop_flag;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_READ_BLOCK_AND_SEND_TO_SSD1963_NOT_FULL_SCREEN(unsigned long address,unsigned long block_len)
{
    /*
     * Command 17 - Read a block
     */
    unsigned char high_byte,low_byte,respons_R1=0xff,stop_flag=0;
    unsigned int data_byte_number,data_16bit;

    microSD_chip_SELECT;                                                                       //Enable CS
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0x51);                                                 //Command
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>24);                                          //Argument byte 4 (MSB)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>16);                                          //Argument byte 3
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address>>8);                                           //Argument byte 2
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,address);                                              //Argument byte 1 (LSB)
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);  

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
            if(ssd1963_pixel_counter==0)//For the first sector on the first cluster only (contain the BMP HEADER)
            {
                for(data_byte_number=16;data_byte_number<86;data_byte_number++)   //The data start from place 16! and read dummy all the BMP HEADER (70 bytes)
                {
                    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff); //Dummy
                }
            }
            else
            {
                /*
                 * If we are on the first sector on first cluster, 'data_byte_number'=86 - where the data starts
                 * If any other sector, start from the first byte:
                 */
                data_byte_number=16;
            }

            for(;data_byte_number<block_len+16;)   //The data start from place 16!
            {
                low_byte=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);
                data_byte_number++;
                high_byte=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(microSD_use_SPI_module,0xff);
                data_byte_number++;

                if(ssd1963_pixel_counter<ssd1963_pixel_limit) 
                {
                    data_16bit=((high_byte<<8) | low_byte);
                    //PIC32MZ2048EFM100_PMP_WRITE(data_16bit);   //Data-slow 
                    PLIB_PMP_MasterSend(PMP_ID_0,data_16bit);   //Data-fast
                    
                    ssd1963_pixel_counter++;
                }
                else
                {
                    stop_flag=1;//To stop write to TFT 
                }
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

    return stop_flag;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_PICTURE_SLIDESHOW(unsigned char device,unsigned char *pixel,unsigned long index,unsigned char direction,unsigned long delay_in_msec)
{
    /*Using VERTICAL SCROLLING mode*/
    unsigned int top_fixed_area=0,vertical_scroll_area=SSD1963_vertical_size,botton_fixed_area=0,place;   //Setting the whole screen to slideshow
    
    //Vertical scrolling definition
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x33);         //Command
    SSD1963_DCX=1;                                                              //Control pin: data
    PIC32MZ2048EFM100_PMP_WRITE(top_fixed_area>>8);   //data 
    PIC32MZ2048EFM100_PMP_WRITE(top_fixed_area);   //data 
    PIC32MZ2048EFM100_PMP_WRITE(vertical_scroll_area>>8);   //data 
    PIC32MZ2048EFM100_PMP_WRITE(vertical_scroll_area);   //data   
    PIC32MZ2048EFM100_PMP_WRITE(botton_fixed_area>>8);   //data 
    PIC32MZ2048EFM100_PMP_WRITE(botton_fixed_area);   //data       
    SSD1963_chip_deSELECT;
   
    //Print the picture
    switch(device)
    {
        case SSD1963_picture_from_internal_flash:
            SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pixel);
            ssd1963_file_flag=1;
            break;
        case SSD1963_picture_from_microSD:
            TFT_slideshow_full_screen_bytes=ssd1963_full_resolution_bytes + 70; //Full bytes of resolution + BMP header
            SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(index,1);
            break;
    }
    
    if(ssd1963_file_flag==1 || ssd1963_file_flag==2)
    {
        switch(direction)
        {
            case SSD1963_slideshow_direction_up:
                for(place=0;place<SSD1963_vertical_size;place++)
                {
                    SSD1963_VERTICAL_SCROLLING_START_ADDRESS(place);
                
                    PIC32MZ2048EFM100_delay_mSECONDS(delay_in_msec);
                            
                    if(SSD1963_slidshow_exit==1)
                    {
                        ssd1963_slidshow_exit_flag=1;   //Sign that 'stop' botton pressed   
                    }
                }
            break;
            case SSD1963_slideshow_direction_down:
                for(place=SSD1963_vertical_size;place>0;place--)
                {
                    SSD1963_VERTICAL_SCROLLING_START_ADDRESS(place);
                
                    PIC32MZ2048EFM100_delay_mSECONDS(delay_in_msec);
                    
                    if(SSD1963_slidshow_exit==1)
                    {
                        ssd1963_slidshow_exit_flag=1;   //Sign that 'stop' botton pressed   
                    }                     
                }            
                break;            
        }
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_EXIT_PICTURES_SLIDESHOW(void)
{
    SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_OFF);
    SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_NORMAL_DISPLAY_MODE_ON);
    SSD1963_SET_OPERATION_MODE(SSD1963_operation_mode_DISPLAY_ON);    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_VERTICAL_SCROLLING_START_ADDRESS(unsigned int start_page)
{
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x37);         //Command
    SSD1963_DCX=1;                                                              //Control pin: data
    PIC32MZ2048EFM100_PMP_WRITE(start_page>>8);   //data 
    PIC32MZ2048EFM100_PMP_WRITE(start_page);   //data      
    SSD1963_chip_deSELECT;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SSD1963_ALL_PICTURES_SLIDESHOW(unsigned long index)
{
    /*
     * There are 2 options for 'PLAY ALL':
     * 1) Start the slidshow from the number of file inserted to the function ('index' > 0).
     * 2) Continue the slidshow from the last index saved in the EEPROM ('index' = 0).
     */
    unsigned char byte;
    unsigned long save_index;
    
    ssd1963_slidshow_exit_flag=0;   //Reset flag
    
    if(index>0)
    {
        SSD1963_picture_INDEX_on_SLIDSHOW=index;   //Start from the index inserted to the function    
    }
        
    if(index>microSD_FAT32_number_of_FILES) //If the index is bigger than number of files
    {
        SSD1963_picture_INDEX_on_SLIDSHOW=1;   //Go to the first file
    }
        
    for(;SSD1963_picture_INDEX_on_SLIDSHOW<(microSD_FAT32_number_of_FILES+1);SSD1963_picture_INDEX_on_SLIDSHOW++)    //Search on all files on microSD for BMP files for full resolution bytes size
    {        
        printf("\rSSD1963_picture_INDEX_on_SLIDSHOW=%lu",SSD1963_picture_INDEX_on_SLIDSHOW);
        SSD1963_PICTURE_SLIDESHOW(SSD1963_picture_from_microSD,0,SSD1963_picture_INDEX_on_SLIDSHOW,SSD1963_slideshow_direction_up,50); 
        
        if(SSD1963_picture_INDEX_on_SLIDSHOW==microSD_FAT32_number_of_FILES)
        {
            SSD1963_picture_INDEX_on_SLIDSHOW=0;    //We came to the last picture, so go to the first file ('1') on the next round
        }

        ////////////////////////////////////////////////////////////////////////////
        byte=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);  //Change this to sw
        if(byte=='y')
        {
            SSD1963_EXIT_PICTURES_SLIDESHOW();
            printf("\rEXIT ALL PICTURE SLIDSHOW");
            save_index=SSD1963_picture_INDEX_on_SLIDSHOW;  //Save for later
            SSD1963_picture_INDEX_on_SLIDSHOW=microSD_FAT32_number_of_FILES+1;    
        }
        //////////////////////////////////////////////////////////////////////////// 
        //if(ssd1963_slidshow_exit_flag==1)
        //{
        //    SSD1963_EXIT_PICTURES_SLIDESHOW();
        //    printf("\rEXIT ALL PICTURE SLIDSHOW");
        //    save_index=SSD1963_picture_INDEX_on_SLIDSHOW;  //Save for later
        //    SSD1963_picture_INDEX_on_SLIDSHOW=microSD_FAT32_number_of_FILES+1;    
        //}        
    }
    
    SSD1963_picture_INDEX_on_SLIDSHOW=save_index;  //Return the true index
    
    //Save on the EEPROM 24FC1026
    for(byte=4;byte>0;byte--)
    {
        EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_SSD1963_last_picture_slidshow_start_address+byte-1,save_index); //From low byte to high byte
        save_index=save_index>>8; 
    }
}
