//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         PIC32MZ2048EFM100 - ILI9341 PMP - INITIAL                                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_INITIAL(void); //Works with 2.4', 3.2' 
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PMP_INITIAL(void)
{
    unsigned char data[17]="0";
    
    /*Turn the backlight off*/
    ili9341_backlight=ILI9341_backlight_0;
    ILI9341_SET_BACKLIGHT();
    
    /*Reset ILI9341*/
    ILI9341_chip_SELECT;   
    ILI9341_RESX=1;
    PIC32MZ2048EFM100_delay_mSECONDS(1);
    ILI9341_RESX=0;
    PIC32MZ2048EFM100_delay_mSECONDS(10);    
    ILI9341_RESX=1;
    PIC32MZ2048EFM100_delay_mSECONDS(120);    
  
    ILI9341_PMP_SOFTWARE_RESET();
    
    printf("\rTFT BEFOR INITIAL:");
    ILI9341_PMP_TEST_REGISTERS(); 
       
    /*Turn off the display + wake up from sleep*/
    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_OFF);
    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_SLEEP_OUT);
    
    /*Configure the ILI9341*/
    data[0]=0x39;data[1]=0x2c;data[2]=0x00;data[3]=0x34;data[4]=0x02;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_CONTROL_A,data,5);
    data[0]=0x00;data[1]=0x81;data[2]=0x30;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_CONTROL_B,data,3);  
    data[0]=0x85;data[1]=0x01;data[2]=0x79;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_DRIVER_TIMING_CONTROL_A,data,3);     
    data[0]=0x00;data[1]=0x00;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_DRIVER_TIMING_CONTROL_B,data,2);    
    data[0]=0x64;data[1]=0x03;data[2]=0x12;data[3]=0x81;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_ON_SWQUENCE_CONTROL,data,4);    
    data[0]=0x20;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_PUMP_RATIO_CONTROL,data,1);    
    data[0]=0x26;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_CONTROL_1,data,1);     
    data[0]=0x11;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POWER_CONTROL_2,data,1); 
    data[0]=0x35;data[1]=0x3e;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_VCOM_CONTROL_1,data,2);     
    data[0]=0xbe;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_VCOM_CONTROL_2,data,1);
    ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
    data[0]=0x00;data[1]=0x10;  //Set the FRAME RATE (SPEED) of ILI9341 to 119Hz (max)
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_FRAME_RATE_CONTROL_NORMAL_MODE,data,2);  
    data[0]=0x00;data[1]=0x10;  //Set the FRAME RATE (SPEED) of ILI9341 to 119Hz (max) 
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_FRAME_RATE_CONTROL_IDLE_MODE,data,2); 
    data[0]=0x00;data[1]=0x10;  //Set the FRAME RATE (SPEED) of ILI9341 to 119Hz (max) 
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_FRAME_RATE_CONTROL_PARTIAL_MODE,data,2); 
    data[0]=0x0a;data[1]=0xa2;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_DISPLAY_FUNCTION_CONTROL,data,2); 
    data[0]=0x55;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_COLMOD_PIXEL_FORMAT_SET,data,1); 
    data[0]=0x02;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_ENABLE_3G,data,1);
    data[0]=0x01;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_GAMMA_SET,data,1);
    data[0]=0x1f;data[1]=0x1b;data[2]=0x18;data[3]=0x0b;data[4]=0x0f;data[5]=0x09;data[6]=0x46;data[7]=0xb5;   
    data[8]=0x37;data[9]=0x0a;data[10]=0x0c;data[11]=0x07;data[12]=0x07;data[13]=0x05;data[14]=0x00;    
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_POSITIVE_GAMMA_CORRECTION,data,15);    
    data[0]=0x00;data[1]=0x24;data[2]=0x27;data[3]=0x04;data[4]=0x10;data[5]=0x06;data[6]=0x39;data[7]=0x74;    
    data[8]=0x48;data[9]=0x05;data[10]=0x13;data[11]=0x38;data[12]=0x38;data[13]=0x3a;data[14]=0x1f; 
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_NEGATIVE_GAMMA_CORRECTION,data,15);    
   
    /*Set ILI9341 to NORMAL mode*/
    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_NORMAL_DISPLAY_MODE_ON);    

    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_ON);
    ILI9341_PMP_SET_OPERATION_MODE(ILI9341_operation_mode_IDLE_MODE_OFF);
    data[0]=0x07;
    ILI9341_PMP_WRITE_COMMAND_WITHOUT_RETURN(ILI9341_initial_command_DISPLAY_INVERSION_CONTROL,data,1);   

    ILI9341_PMP_READ_SETTING_FROM_EEPROM_24FC1026();
        
    /*Turn the backlight on*/
    ILI9341_SET_BACKLIGHT();

    printf("\rILI9341 TFT INITIAL COMPLETE (PMP)"); 
        
    printf("\rTFT AFTER INITIAL:");
    ILI9341_PMP_TEST_REGISTERS();  
}
