//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         PIC32MZ2048EFM100 - ILI9341 SPI - INITIAL                                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * Note: test initial 1 first. If the TFT doesn't response, use initial 2.
 */
void ILI9341_SPI_INITIAL_1(void);   //Works with 2.2', 2.8'
void ILI9341_SPI_INITIAL_2(void);   //Works with 2.4'
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_SPI_INITIAL_1(void)
{
    unsigned char data[17]="0";
    
    /*Turn the backlight off*/
    ili9341_backlight=ILI9341_backlight_0;
    ILI9341_SET_BACKLIGHT();
    
    /*Reset ILI9341*/
    ILI9341_chip_deSELECT;   //Disable
    ILI9341_RESX=1;
    PIC32MZ2048EFM100_delay_mSECONDS(1);
    ILI9341_RESX=0;
    PIC32MZ2048EFM100_delay_mSECONDS(10);    
    ILI9341_RESX=1;
    PIC32MZ2048EFM100_delay_mSECONDS(120);    
  
    ILI9341_SPI_SOFTWARE_RESET();
    
    /*Turn off the display + wake up from sleep*/
    ILI9341_SPI_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_OFF);
    ILI9341_SPI_SET_OPERATION_MODE(ILI9341_operation_mode_SLEEP_OUT);
    
    /*Configure the ILI9341*/
    data[0]=0x39;data[1]=0x2c;data[2]=0x00;data[3]=0x34;data[4]=0x02;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_CONTROL_A,data,5);
    data[0]=0x00;data[1]=0x81;data[2]=0x30;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_CONTROL_B,data,3);  
    data[0]=0x85;data[1]=0x01;data[2]=0x79;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_DRIVER_TIMING_CONTROL_A,data,3);     
    data[0]=0x00;data[1]=0x00;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_DRIVER_TIMING_CONTROL_B,data,2);    
    data[0]=0x64;data[1]=0x03;data[2]=0x12;data[3]=0x81;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_ON_SWQUENCE_CONTROL,data,4);    
    data[0]=0x20;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_PUMP_RATIO_CONTROL,data,1);    
    data[0]=0x26;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_CONTROL_1,data,1);     
    data[0]=0x11;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_CONTROL_2,data,1); 
    data[0]=0x35;data[1]=0x3e;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_VCOM_CONTROL_1,data,2);     
    data[0]=0xbe;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_VCOM_CONTROL_2,data,1);
    ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
    data[0]=0x00;data[1]=0x10;  //Set the FRAME RATE (SPEED) of ILI9341 to 119Hz (max)
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_FRAME_RATE_CONTROL_NORMAL_MODE,data,2);  
    data[0]=0x00;data[1]=0x10;  //Set the FRAME RATE (SPEED) of ILI9341 to 119Hz (max) 
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_FRAME_RATE_CONTROL_IDLE_MODE,data,2); 
    data[0]=0x00;data[1]=0x10;  //Set the FRAME RATE (SPEED) of ILI9341 to 119Hz (max) 
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_FRAME_RATE_CONTROL_PARTIAL_MODE,data,2); 
    data[0]=0x0a;data[1]=0xa2;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_DISPLAY_FUNCTION_CONTROL,data,2); 
    data[0]=0x55;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_COLMOD_PIXEL_FORMAT_SET,data,1); 
    data[0]=0x02;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_ENABLE_3G,data,1);
    data[0]=0x01;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_GAMMA_SET,data,1);
    data[0]=0x1f;data[1]=0x1b;data[2]=0x18;data[3]=0x0b;data[4]=0x0f;data[5]=0x09;data[6]=0x46;data[7]=0xb5;   
    data[8]=0x37;data[9]=0x0a;data[10]=0x0c;data[11]=0x07;data[12]=0x07;data[13]=0x05;data[14]=0x00;    
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POSITIVE_GAMMA_CORRECTION,data,15);    
    data[0]=0x00;data[1]=0x24;data[2]=0x27;data[3]=0x04;data[4]=0x10;data[5]=0x06;data[6]=0x39;data[7]=0x74;    
    data[8]=0x48;data[9]=0x05;data[10]=0x13;data[11]=0x38;data[12]=0x38;data[13]=0x3a;data[14]=0x1f; 
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_NEGATIVE_GAMMA_CORRECTION,data,15);    
   
    /*Set ILI9341 to NORMAL mode*/
    ILI9341_SPI_SET_OPERATION_MODE(ILI9341_operation_mode_NORMAL_DISPLAY_MODE_ON);    
    
    /*Check if the display is functionality*/
    ILI9341_chip_SELECT;
    ILI9341_DCX=0;                                                                          //Control pin: command
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(ILI9341_use_SPI_module,0x0f);                     //Command
    ILI9341_DCX=1;                                                                          //Control pin: data
    data[0]=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(ILI9341_use_SPI_module,0xff);  //data    
    ILI9341_chip_deSELECT;     
    printf("\rdata[0]=%x",data[0]);
    if(data[0]==0xc0)   //On power-up the data is 0x00, after initial D6=D7='1' => the data changes to 0xc0
    {
        ILI9341_SPI_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_ON);
        ILI9341_SPI_SET_OPERATION_MODE(ILI9341_operation_mode_IDLE_MODE_OFF);
        data[0]=0x07;
        ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_DISPLAY_INVERSION_CONTROL,data,1);   

        ILI9341_SPI_READ_SETTING_FROM_EEPROM_24FC1026();
        
        /*Turn the backlight on*/
        ILI9341_SET_BACKLIGHT();

        PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_4,SPI_mode_0,SPI_baud_rate_50MhzMAX);       
        
        printf("\rILI9341 TFT INITIAL COMPLETE (SPI)");      
    }
    else
    {
        printf("\rINITIAL ILI9341 TFT: ERROR (SPI)");
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_SPI_INITIAL_2(void)
{
    unsigned char data[17]="0";
    
    /*Turn the backlight off*/
    ili9341_backlight=ILI9341_backlight_0;
    ILI9341_SET_BACKLIGHT();
    
    /*Reset ILI9341*/
    ILI9341_chip_deSELECT;   //Disable
    ILI9341_RESX=1;
    PIC32MZ2048EFM100_delay_mSECONDS(1);
    ILI9341_RESX=0;
    PIC32MZ2048EFM100_delay_mSECONDS(10);    
    ILI9341_RESX=1;
    PIC32MZ2048EFM100_delay_mSECONDS(120);    
     
    /*Configure the ILI9341*/
    data[0]=0x03;data[1]=0x80;data[2]=0x02;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(0xef,data,3);
    data[0]=0x00;data[1]=0xc1;data[2]=0x30;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(0xcf,data,3);    
    data[0]=0x64;data[1]=0x03;data[2]=0x12;data[3]=0x81;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(0xed,data,4);
    data[0]=0x85;data[1]=0x00;data[2]=0x78;   
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(0xe8,data,3);
    data[0]=0x39;data[1]=0x2c;data[2]=0x00;data[3]=0x34;data[4]=0x02;   
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(0xcb,data,5);      
    data[0]=0x20;  
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(0xf7,data,1);  
    data[0]=0x00;data[1]=0x00; 
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(0xea,data,2);
    data[0]=0x23;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_CONTROL_1,data,1);     
    data[0]=0x10;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_CONTROL_2,data,1);     
    data[0]=0x3e;data[1]=0x28;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_VCOM_CONTROL_1,data,2);     
    data[0]=0x86;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_VCOM_CONTROL_2,data,1);    
    ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);    
    data[0]=0x00;data[1]=0x00;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(0x37,data,2);     
    data[0]=0x55;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_COLMOD_PIXEL_FORMAT_SET,data,1);     
    data[0]=0x00;data[1]=0x18;  //Set the FRAME RATE (SPEED) of ILI9341 to 119Hz (max) - 0x10
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_FRAME_RATE_CONTROL_NORMAL_MODE,data,2);      
    data[0]=0x08;data[1]=0x82;data[2]=0x27;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_DISPLAY_FUNCTION_CONTROL,data,3);     
    data[0]=0x00;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_ENABLE_3G,data,1);
    data[0]=0x01;
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_GAMMA_SET,data,1);
    data[0]=0x0f;data[1]=0x31;data[2]=0x2b;data[3]=0x0c;data[4]=0x0e;data[5]=0x08;data[6]=0x4e;data[7]=0xf1;   
    data[8]=0x37;data[9]=0x07;data[10]=0x10;data[11]=0x03;data[12]=0x0e;data[13]=0x09;data[14]=0x00;    
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POSITIVE_GAMMA_CORRECTION,data,15); 
    data[0]=0x00;data[1]=0x0e;data[2]=0x14;data[3]=0x03;data[4]=0x11;data[5]=0x07;data[6]=0x31;data[7]=0xc1;    
    data[8]=0x48;data[9]=0x08;data[10]=0x0f;data[11]=0x0c;data[12]=0x31;data[13]=0x36;data[14]=0x0f; 
    ILI9341_SPI_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_NEGATIVE_GAMMA_CORRECTION,data,15);   
    
    ILI9341_SPI_SET_OPERATION_MODE(ILI9341_operation_mode_SLEEP_OUT);
    PIC32MZ2048EFM100_delay_mSECONDS(120); 
    ILI9341_SPI_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_ON);
    PIC32MZ2048EFM100_delay_mSECONDS(120); 
       
    ILI9341_SPI_SET_OPERATION_MODE(ILI9341_operation_mode_NORMAL_DISPLAY_MODE_ON);  
     
    ILI9341_SPI_READ_SETTING_FROM_EEPROM_24FC1026();   
    
    /*Turn the backlight on*/
    ILI9341_SET_BACKLIGHT();

    PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_4,SPI_mode_0,SPI_baud_rate_50MhzMAX);
        
    printf("\rILI9341 TFT INITIAL COMPLETE (SPI)");
}

