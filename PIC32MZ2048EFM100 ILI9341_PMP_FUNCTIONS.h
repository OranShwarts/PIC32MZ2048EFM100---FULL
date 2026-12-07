//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                      PIC32MZ2048EFM100 - ILI9341 PMP - FUNCTIONS                                         //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//For initial/test
void ILI9341_PMP_TEST_REGISTERS(void);
//Commands:
void ILI9341_PMP_SOFTWARE_RESET(void);
void ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(unsigned char command,unsigned char *data,unsigned char number_of_data_bytes);
void ILI9341_PMP_SET_OPERATION_MODE(unsigned char mode);
void ILI9341_PMP_SET_FORM_VIEW(unsigned char form_view,unsigned char eeprom_save);
void ILI9341_PMP_SPECIAL_COLOR_EFFECT(unsigned char effect,unsigned char eeprom_save);
void ILI9341_PMP_COLUMN_ADDRESS_SET(unsigned int column_start,unsigned int column_end);
void ILI9341_PMP_PAGE_ADDRESS_SET(unsigned int page_start,unsigned int page_end);
//Power saving_mode:
void ILI9341_PMP_ENTER_SLEEP(void);
void ILI9341_PMP_WAKE_UP(void);
//EEPROM 24FC1026:
void ILI9341_PMP_READ_SETTING_FROM_EEPROM_24FC1026(void);
//Draw line/square:
void ILI9341_PMP_DRAW_WHOLE_DISPLAY(unsigned int color);
void ILI9341_PMP_DRAW_LINE(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int width);
void ILI9341_PMP_DRAW_SQUARE_EXTERNAL(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height,unsigned int width_lines);
void ILI9341_PMP_DRAW_SQUARE_INTERNAL(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height);
void ILI9341_PMP_DRAW_SQUARE_AND_FILL(unsigned int external_color,unsigned int internal_color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height,unsigned int width_lines);
//Print pictures from internal memory (length & height are the size of the picture):
void ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(unsigned char *pixel);
void ILI9341_PMP_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(unsigned char *pixel,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height);
//Print pictures from microSD (length & height are the size of the picture):
void ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(unsigned long index,unsigned char ili9341_slidshow);
void ILI9341_PMP_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(unsigned long index,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height);
unsigned char microSD_READ_BLOCK_AND_SEND_TO_ILI9341_PMP_FULL_SCREEN(unsigned long address,unsigned long block_len);
unsigned char microSD_READ_BLOCK_AND_SEND_TO_ILI9341_PMP_NOT_FULL_SCREEN(unsigned long address,unsigned long block_len);
//Slidshow
void ILI9341_PMP_PICTURE_SLIDESHOW(unsigned char device,unsigned char *pixel,unsigned long index,unsigned char direction,unsigned long delay_in_msec);
void ILI9341_PMP_EXIT_PICTURES_SLIDESHOW(void);
void ILI9341_PMP_VERTICAL_SCROLLING_START_ADDRESS(unsigned int start_page);
void ILI9341_PMP_ALL_PICTURES_SLIDESHOW(unsigned long index);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_TEST_REGISTERS(void)
{
    unsigned int data;
    
    printf("\rRead ID4: (9341)");
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0xd3);    //Command 
    ILI9341_DCX=1;//Control pin: data  
    PIC32MZ2048EFM100_PMP_READ();  //Dummy read
    PIC32MZ2048EFM100_PMP_READ();  //Dummy read
    data=PIC32MZ2048EFM100_PMP_READ();printf("\ra=%x",data);    //0x00
    data=PIC32MZ2048EFM100_PMP_READ();printf("\ra=%x",data);    //0x93
    data=PIC32MZ2048EFM100_PMP_READ();printf("\ra=%x",data);    //0x41  
    ILI9341_chip_deSELECT;   
    printf("\rRead Display Pixel Format (befor initial '6', after initial '5':");//After initial changes to 16 bits
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x0c);    //Command 
    ILI9341_DCX=1;//Control pin: data  
    PIC32MZ2048EFM100_PMP_READ();  //Dummy read
    PIC32MZ2048EFM100_PMP_READ();  //Dummy read
    data=PIC32MZ2048EFM100_PMP_READ();printf("\ra=%x",data);
    ILI9341_chip_deSELECT;
    printf("\rRead Display Self-Diagnostic Result (befor initial '0', after initial 'c0h':");//After initial D6=D7='1' 
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x0f);    //Command   
    ILI9341_DCX=1;//Control pin: data
    PIC32MZ2048EFM100_PMP_READ();  //Dummy read
    PIC32MZ2048EFM100_PMP_READ();  //Dummy read
    data=PIC32MZ2048EFM100_PMP_READ();printf("\ra=%x",data);  
    ILI9341_chip_deSELECT;   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_SOFTWARE_RESET(void)
{
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x01); //Command
    ILI9341_chip_deSELECT; 
    
    PIC32MZ2048EFM100_delay_mSECONDS(5);                                //Delay to load the default values 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(unsigned char command,unsigned char *data,unsigned char number_of_data_bytes)
{
    unsigned char place;

    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(command);    //Command               
    ILI9341_DCX=1;//Control pin: data  
    for(place=0;place<number_of_data_bytes;place++)
	{
        PIC32MZ2048EFM100_PMP_WRITE(data[place]);
	} 
    ILI9341_chip_deSELECT;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_SET_OPERATION_MODE(unsigned char mode)
{
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;   
    PIC32MZ2048EFM100_PMP_WRITE(mode); //Command
    ILI9341_chip_deSELECT; 
    
    if(mode==ILI9341_operation_mode_ENTER_SLEEP_MODE || mode==ILI9341_operation_mode_SLEEP_OUT)
    {
        PIC32MZ2048EFM100_delay_mSECONDS(120);                              //Delay to the internal hardware
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_SET_FORM_VIEW(unsigned char form_view,unsigned char eeprom_save)
{
    /*
     * Use this function BEFOR send the picture/draw to the display.
     */
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;   
    PIC32MZ2048EFM100_PMP_WRITE(0x36);                     //Command
    ILI9341_DCX=1;                                                                          //Control pin: data  
    PIC32MZ2048EFM100_PMP_WRITE(form_view | 0x08);  //data, BGR    
    ILI9341_chip_deSELECT;
    
    if(eeprom_save==ILI9341_with_EEPROM_24FC1026_save)
    {
        EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_ILI9341_form_view_address,form_view);         
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_SPECIAL_COLOR_EFFECT(unsigned char effect,unsigned char eeprom_save)
{
    switch(effect)
    {
        case ILI9341_special_color_effect_CONVERT_BITS:
            ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_INVERSION_ON);
            ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_IDLE_MODE_OFF);            
            break;
        case ILI9341_special_color_effect_8_COLORS:
            ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_INVERSION_OFF);            
            ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_IDLE_MODE_ON);
            break; 
        case ILI9341_special_color_effect_CONVERT_BITS_and_8_COLORS:
            ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_INVERSION_ON);
            ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_IDLE_MODE_ON);            
            break; 
        case ILI9341_special_color_effect_NORMAL:
            ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_INVERSION_OFF);
            ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_IDLE_MODE_OFF); 
            break;             
    }
    
    if(eeprom_save==ILI9341_with_EEPROM_24FC1026_save)
    {
        EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_ILI9341_special_color_efect_address,effect);    
    }    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_COLUMN_ADDRESS_SET(unsigned int column_start,unsigned int column_end)
{
    /*
     * column (when MADCTL?s B5 = 0):  MIN=0 (0x0000)  MAX=239 (0x00ef) - normal
     * column (when MADCTL?s B5 = 1):  MIN=0 (0x0000)  MAX=319 (0x013f) - 90*
     */
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT; 
    PIC32MZ2048EFM100_PMP_WRITE(0x2a);         //Command
    ILI9341_DCX=1;                                                              //Control pin: data   
    PIC32MZ2048EFM100_PMP_WRITE(column_start>>8);  //Data, high byte, SC15-SC8
    PIC32MZ2048EFM100_PMP_WRITE(column_start);     //Data, low byte,  SC7-SC0
    PIC32MZ2048EFM100_PMP_WRITE(column_end>>8);    //Data, high byte, EC15-EC8
    PIC32MZ2048EFM100_PMP_WRITE(column_end);       //Data, low byte,  EC7-EC0
    ILI9341_chip_deSELECT;   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_PAGE_ADDRESS_SET(unsigned int page_start,unsigned int page_end)
{
    /*
     * page (when MADCTL?s B5 = 0):  MIN=0 (0x0000)  MAX=239 (0x013f) - normal
     * page (when MADCTL?s B5 = 1):  MIN=0 (0x0000)  MAX=319 (0x00ef) - 90*
     */
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;   
    PIC32MZ2048EFM100_PMP_WRITE(0x2b);         //Command
    ILI9341_DCX=1;                                                              //Control pin: data    
    PIC32MZ2048EFM100_PMP_WRITE(page_start>>8);  //Data, high byte, SP15-SP8
    PIC32MZ2048EFM100_PMP_WRITE(page_start);     //Data, low byte,  SP7-SP0
    PIC32MZ2048EFM100_PMP_WRITE(page_end>>8);    //Data, high byte, EP15-EP8
    PIC32MZ2048EFM100_PMP_WRITE(page_end);       //Data, low byte,  EP7-EP0
    ILI9341_chip_deSELECT;   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_ENTER_SLEEP(void)
{    
    ili9341_backlight=ILI9341_backlight_50;ILI9341_SET_BACKLIGHT();PIC32MZ2048EFM100_delay_mSECONDS(100);
    ili9341_backlight=ILI9341_backlight_40;ILI9341_SET_BACKLIGHT();PIC32MZ2048EFM100_delay_mSECONDS(100);
    ili9341_backlight=ILI9341_backlight_30;ILI9341_SET_BACKLIGHT();PIC32MZ2048EFM100_delay_mSECONDS(100);
    ili9341_backlight=ILI9341_backlight_20;ILI9341_SET_BACKLIGHT();PIC32MZ2048EFM100_delay_mSECONDS(100);
    ili9341_backlight=ILI9341_backlight_10;ILI9341_SET_BACKLIGHT();PIC32MZ2048EFM100_delay_mSECONDS(100);
    ili9341_backlight=ILI9341_backlight_0;ILI9341_SET_BACKLIGHT();PIC32MZ2048EFM100_delay_mSECONDS(100);//Backlight off      
    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_OFF);    
    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_ENTER_SLEEP_MODE);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_WAKE_UP(void)
{
    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_SLEEP_OUT); 
    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_ON); 
    ili9341_backlight=ILI9341_backlight_10;ILI9341_SET_BACKLIGHT();PIC32MZ2048EFM100_delay_mSECONDS(100);
    ili9341_backlight=ILI9341_backlight_20;ILI9341_SET_BACKLIGHT();PIC32MZ2048EFM100_delay_mSECONDS(100);
    ili9341_backlight=ILI9341_backlight_30;ILI9341_SET_BACKLIGHT();PIC32MZ2048EFM100_delay_mSECONDS(100);
    ili9341_backlight=ILI9341_backlight_40;ILI9341_SET_BACKLIGHT();PIC32MZ2048EFM100_delay_mSECONDS(100);
    ili9341_backlight=ILI9341_backlight_50;ILI9341_SET_BACKLIGHT();PIC32MZ2048EFM100_delay_mSECONDS(100);
    
    ili9341_backlight=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_ILI9341_backlight_address);
    ILI9341_SET_BACKLIGHT();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_READ_SETTING_FROM_EEPROM_24FC1026(void)
{
    unsigned char byte;
   
    printf("\rILI9341 setting uploading from EEPROM 24FC1026:");
    ili9341_backlight=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_ILI9341_backlight_address);
    ili9341_backlight=ili9341_backlight * 10;
    printf("\rBacklight = %d",ili9341_backlight);
    ILI9341_SET_BACKLIGHT();
    byte=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_ILI9341_form_view_address);
    printf("\rForm view = %x",byte);    
    ILI9341_PMP_SET_FORM_VIEW(byte,ILI9341_with_EEPROM_24FC1026_dont_save);
    byte=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_ILI9341_special_color_efect_address);
    printf("\rSpecial color efect = %d",byte); 
    ILI9341_PMP_SPECIAL_COLOR_EFFECT(byte,ILI9341_with_EEPROM_24FC1026_dont_save);
    
    //Last picture on slidshow    
    EEPROM_24FC1026_READ_TEXT(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_ILI9341_last_picture_slidshow_start_address,4); 
    
    ILI9341_picture_INDEX_on_SLIDSHOW=0;   //Reset
    for(byte=0;byte<4;byte++)
    {
        ILI9341_picture_INDEX_on_SLIDSHOW=ILI9341_picture_INDEX_on_SLIDSHOW<<8;        
        ILI9341_picture_INDEX_on_SLIDSHOW=ILI9341_picture_INDEX_on_SLIDSHOW + eeprom_24fc1026_data[byte]; //From high byte to low byte
    }
    
    if(ILI9341_picture_INDEX_on_SLIDSHOW==0)   //Index of '0' is wrong because the first index should be '1'!
    {
        ILI9341_picture_INDEX_on_SLIDSHOW=1;
    }
    
    printf("\rILI9341 picture INDEX on SLIDSHOW = %d",ILI9341_picture_INDEX_on_SLIDSHOW);     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_DRAW_WHOLE_DISPLAY(unsigned int color)
{
    unsigned long pixel;

    ILI9341_PMP_PAGE_ADDRESS_SET(0,319);    //Fill all pages
    ILI9341_PMP_COLUMN_ADDRESS_SET(0,239);  //Fill all columns
    
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;   
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    ILI9341_DCX=1;                                                              //Control pin: data  
    for(pixel=0;pixel<76800;pixel++)    //320*240=76,800 pixels
    {
        PIC32MZ2048EFM100_PMP_WRITE(color);   //data 
    }
    ILI9341_chip_deSELECT;  
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_DRAW_LINE(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int width)
{
    unsigned long count,land;
                                                      
    ILI9341_PMP_PAGE_ADDRESS_SET(page_start,(page_start+width));    
    ILI9341_PMP_COLUMN_ADDRESS_SET(column_start,(column_start+length));  
    
    land=(length * width) + width;
    
    ILI9341_DCX=0;                                                              //Control pin: command        
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    ILI9341_DCX=1;  //Control pin: data
    for(count=0;count<land;count++)    
    {
        PIC32MZ2048EFM100_PMP_WRITE(color);   //data  
    }
    ILI9341_chip_deSELECT; 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_DRAW_SQUARE_EXTERNAL(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height,unsigned int width_lines)
{
    ILI9341_PMP_DRAW_LINE(color,page_start,column_start,length,width_lines);  //Up line 
    ILI9341_PMP_DRAW_LINE(color,(page_start+height),column_start,length,width_lines); //Down line  
    ILI9341_PMP_DRAW_LINE(color,page_start,column_start,width_lines,height);   //Left line
    ILI9341_PMP_DRAW_LINE(color,page_start,(column_start+length),width_lines,(height+width_lines));   //Right line 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_DRAW_SQUARE_INTERNAL(unsigned int color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height)
{
    ILI9341_PMP_DRAW_LINE(color,page_start,column_start,length,height);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_DRAW_SQUARE_AND_FILL(unsigned int external_color,unsigned int internal_color,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height,unsigned int width_lines)
{
    unsigned int internal_page,internal_column,internal_length,internal_height;
    
    ILI9341_PMP_DRAW_SQUARE_EXTERNAL(external_color,page_start,column_start,length,height,width_lines);
    
    //Calculate the internal start position (page,column)
    internal_page   =page_start + width_lines;
    internal_column =column_start + width_lines;
    
    //Decrease the 4 external lines
    internal_length =length - width_lines;
    internal_height =height - width_lines;  

    ILI9341_PMP_DRAW_SQUARE_INTERNAL(internal_color,internal_page,internal_column,internal_length,internal_height);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(unsigned char *pixel)
{
    unsigned long position;
    unsigned int data_16bit;

    ILI9341_PMP_PAGE_ADDRESS_SET(0,319);    //Start pixel
    ILI9341_PMP_COLUMN_ADDRESS_SET(0,239);  //Start pixel
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;  
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    ILI9341_DCX=1;                                                              //Control pin: data
    /*
     * '70'-every BMP file has at the start 70 info (header) bytes, after this 70 bytes, the data starts
     * '153670'-number of bytes per BMP file (320*240= 76,800 *2(16 bits per one pixel)  =153,600 +70 bytes (header)
     */  
    for(position=70;position<153670;)
    {
        data_16bit=pixel[position];
        position++;
        data_16bit=(pixel[position]<<8) | data_16bit;
        position++;
        PIC32MZ2048EFM100_PMP_WRITE(data_16bit);   //Data-slow
        //PLIB_PMP_MasterSend(PMP_ID_0,data_16bit);   //Data-fast
    }
    ILI9341_chip_deSELECT;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(unsigned char *pixel,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height)
{
    unsigned long position=70,count,land; //'70'-every BMP file has at the start 70 info (header) bytes, after this 70 bytes, the data starts
    unsigned int data_16bit;

    ILI9341_PMP_PAGE_ADDRESS_SET(page_start,(page_start+height-1));    
    ILI9341_PMP_COLUMN_ADDRESS_SET(column_start,(column_start+length-1));  
    
    land=length * height; 
    
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    ILI9341_DCX=1;  //Control pin: data
    for(count=0;count<land;count++)
    {
        data_16bit=pixel[position];
        position++;
        data_16bit=(pixel[position]<<8) | data_16bit;
        position++;
        PIC32MZ2048EFM100_PMP_WRITE(data_16bit);   //Data-slow
        //PLIB_PMP_MasterSend(PMP_ID_0,data_16bit);   //Data-fast      
    }
    ILI9341_chip_deSELECT;           
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(unsigned long index,unsigned char ili9341_slidshow)
{
    ILI9341_PMP_PAGE_ADDRESS_SET(0,319);    //Start pixel
    ILI9341_PMP_COLUMN_ADDRESS_SET(0,239);  //Start pixel

    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    ILI9341_DCX=1;  //Control pin: data
   
    ili9341_picture_from_microsd_kind=ILI9341_PICTURE_FULL_SCREEN;
    ili9341_file_flag=microSD_FAT32_file_action_READ_FILE(microSD_MODE_index,index,0,microSD_with_ILI9341,0,ili9341_slidshow);

    ILI9341_chip_deSELECT; 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(unsigned long index,unsigned int page_start,unsigned int column_start,unsigned int length,unsigned int height)
{
    ILI9341_PMP_PAGE_ADDRESS_SET(page_start,(page_start+height-1));    
    ILI9341_PMP_COLUMN_ADDRESS_SET(column_start,(column_start+length-1));  
    
    ili9341_pixel_limit=length * height; 

    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    ILI9341_DCX=1;  //Control pin: data
    
    ili9341_picture_from_microsd_kind=ILI9341_PICTURE_NOT_FULL_SCREEN;
    microSD_FAT32_file_action_READ_FILE(microSD_MODE_index,index,0,microSD_with_ILI9341,0,0);

    ILI9341_chip_deSELECT;     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD READ BLOCK AND SEND TO VS1003B***  ////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_READ_BLOCK_AND_SEND_TO_ILI9341_PMP_FULL_SCREEN(unsigned long address,unsigned long block_len)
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
            if(ili9341_pixel_counter==0)//For the first sector on the first cluster only (contain the BMP HEADER)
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

                ili9341_pixel_counter=ili9341_pixel_counter+2;

                if(ili9341_pixel_counter<ILI9341_NUMBER_OF_PIXELS+2)
                {
                    data_16bit=((high_byte<<8) | low_byte);
                    PIC32MZ2048EFM100_PMP_WRITE(data_16bit);   //Data-slow
                    //PLIB_PMP_MasterSend(PMP_ID_0,data_16bit);   //Data-fast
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
unsigned char microSD_READ_BLOCK_AND_SEND_TO_ILI9341_PMP_NOT_FULL_SCREEN(unsigned long address,unsigned long block_len)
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
            if(ili9341_pixel_counter==0)//For the first sector on the first cluster only (contain the BMP HEADER)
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

                if(ili9341_pixel_counter<ili9341_pixel_limit) 
                {
                    data_16bit=((high_byte<<8) | low_byte);
                    PIC32MZ2048EFM100_PMP_WRITE(data_16bit);   //Data-slow
                    //PLIB_PMP_MasterSend(PMP_ID_0,data_16bit);   //Data-fast
                    
                    ili9341_pixel_counter++;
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
void ILI9341_PMP_PICTURE_SLIDESHOW(unsigned char device,unsigned char *pixel,unsigned long index,unsigned char direction,unsigned long delay_in_msec)
{
    /*Using VERTICAL SCROLLING mode*/
    unsigned int top_fixed_area=0,vertical_scroll_area=320,botton_fixed_area=0,place;   //Setting the whole scerrn to slideshow
    
    //Vertical scrolling definition
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x33);         //Command
    ILI9341_DCX=1;                                                              //Control pin: data
    PIC32MZ2048EFM100_PMP_WRITE(top_fixed_area>>8);   //data 
    PIC32MZ2048EFM100_PMP_WRITE(top_fixed_area);   //data 
    PIC32MZ2048EFM100_PMP_WRITE(vertical_scroll_area>>8);   //data 
    PIC32MZ2048EFM100_PMP_WRITE(vertical_scroll_area);   //data   
    PIC32MZ2048EFM100_PMP_WRITE(botton_fixed_area>>8);   //data 
    PIC32MZ2048EFM100_PMP_WRITE(botton_fixed_area);   //data       
    ILI9341_chip_deSELECT;
   
    //Print the picture
    switch(device)
    {
        case ILI9341_picture_from_internal_flash:
            ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pixel);
            ili9341_file_flag=1;
            break;
        case ILI9341_picture_from_microSD:
            TFT_slideshow_full_screen_bytes=153670;
            ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(index,1);
            break;
    }
    
    if(ili9341_file_flag==1 || ili9341_file_flag==2)
    {
        switch(direction)
        {
            case ILI9341_slideshow_direction_up:
                for(place=0;place<320;place++)
                {
                    ILI9341_PMP_VERTICAL_SCROLLING_START_ADDRESS(place);
                
                    PIC32MZ2048EFM100_delay_mSECONDS(delay_in_msec);
                            
                    if(ILI9341_slidshow_exit==1)
                    {
                        ili9341_slidshow_exit_flag=1;   //Sign that 'stop' botton pressed   
                    }
                }
            break;
            case ILI9341_slideshow_direction_down:
                for(place=320;place>0;place--)
                {
                    ILI9341_PMP_VERTICAL_SCROLLING_START_ADDRESS(place);
                
                    PIC32MZ2048EFM100_delay_mSECONDS(delay_in_msec);
                    
                    if(ILI9341_slidshow_exit==1)
                    {
                        ili9341_slidshow_exit_flag=1;   //Sign that 'stop' botton pressed   
                    }                     
                }            
                break;            
        }
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_EXIT_PICTURES_SLIDESHOW(void)
{
    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_OFF);
    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_NORMAL_DISPLAY_MODE_ON);
    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_ON);    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_VERTICAL_SCROLLING_START_ADDRESS(unsigned int start_page)
{
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x37);         //Command
    ILI9341_DCX=1;                                                              //Control pin: data
    PIC32MZ2048EFM100_PMP_WRITE(start_page>>8);   //data 
    PIC32MZ2048EFM100_PMP_WRITE(start_page);   //data      
    ILI9341_chip_deSELECT;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_ALL_PICTURES_SLIDESHOW(unsigned long index)
{
    /*
     * There are 2 options for 'PLAY ALL':
     * 1) Start the slidshow from the number of file inserted to the function ('index' > 0).
     * 2) Continue the slidshow from the last index saved in the EEPROM ('index' = 0).
     */
    unsigned char byte;
    unsigned long save_index;
    
    ili9341_slidshow_exit_flag=0;   //Reset flag
    
    if(index>0)
    {
        ILI9341_picture_INDEX_on_SLIDSHOW=index;   //Start from the index inserted to the function    
    }
        
    if(index>microSD_FAT32_number_of_FILES) //If the index is bigger than number of files
    {
        ILI9341_picture_INDEX_on_SLIDSHOW=1;   //Go to the first file
    }
        
    for(;ILI9341_picture_INDEX_on_SLIDSHOW<(microSD_FAT32_number_of_FILES+1);ILI9341_picture_INDEX_on_SLIDSHOW++)    //Search on all files on microSD for BMP files for 153,670 bytes size
    {        
        printf("\rILI9341_picture_INDEX_on_SLIDSHOW=%lu",ILI9341_picture_INDEX_on_SLIDSHOW);
        ILI9341_PMP_PICTURE_SLIDESHOW(ILI9341_picture_from_microSD,0,ILI9341_picture_INDEX_on_SLIDSHOW,ILI9341_slideshow_direction_up,50); 
        
        if(ILI9341_picture_INDEX_on_SLIDSHOW==microSD_FAT32_number_of_FILES)
        {
            ILI9341_picture_INDEX_on_SLIDSHOW=0;    //We came to the last song, so go to the first file ('1') on the next round
        }
        
        ////////////////////////////////////////////////////////////////////////////
        byte=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);  //Change this to sw
        if(byte=='y')
        {
            ILI9341_PMP_EXIT_PICTURES_SLIDESHOW();
            printf("\rEXIT ALL PICTURE SLIDSHOW");
            save_index=ILI9341_picture_INDEX_on_SLIDSHOW;  //Save for later
            ILI9341_picture_INDEX_on_SLIDSHOW=microSD_FAT32_number_of_FILES+1;    
        }
        ////////////////////////////////////////////////////////////////////////////  
        //if(ili9341_slidshow_exit_flag==1)
        //{
        //    ILI9341_PMP_EXIT_PICTURES_SLIDESHOW();
        //    printf("\rEXIT ALL PICTURE SLIDSHOW");
        //    save_index=ILI9341_picture_INDEX_on_SLIDSHOW;  //Save for later
        //    ILI9341_picture_INDEX_on_SLIDSHOW=microSD_FAT32_number_of_FILES+1;    
        //} 
    }
    
    ILI9341_picture_INDEX_on_SLIDSHOW=save_index;  //Return the true index
    
    //Save on the EEPROM 24FC1026
    for(byte=4;byte>0;byte--)
    {
        EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_ILI9341_last_picture_slidshow_start_address+byte-1,save_index); //From low byte to high byte
        save_index=save_index>>8; 
    }
}

