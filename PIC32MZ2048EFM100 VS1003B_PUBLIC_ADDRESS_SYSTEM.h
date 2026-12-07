//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                              PIC32MZ2048EFM100 - VS1003B DRIVER - PUBLIC ADDRESS SYSTEM                                  //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * 'PUBLIC ADDRESS SYSTEM' file:
 * The function in this file is used to read audio/voice and play it on earphones/LM386 speakers/external amplifier.
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_PUBLIC_ADDRESS_SYSTEM(unsigned char read_source);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B RECORDING***  /////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_PUBLIC_ADDRESS_SYSTEM(unsigned char read_source)
{
    if(VS1003B_flag==VS1003B_READY)
    {        
        printf("\rINITIAL VS1003B: PUBLIC ADDRESS MODE");
        //CPU_STATUS_LEDS(SYSTEM_OPERATING);

        VS1003B_WRITE_SETTING_TO_EEPROM_24FC1026(); //Save in the EEPROM the volume and bass

        /*Initial VS1003B for PUBLIC_ADDRESS_SYSTEM*/
        vs1003b_bass=0;   
        VS1003B_BASS_SCALE();   //Disable bass
        VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,0x1414);  //Don't change this volume setting!

        printf("\rRECORD MODE: START PA SYSTEM... (PUSH 'STOP' BOTTON TO STOP)");
        switch(read_source)
        {
            case VS1003B_PA_SYSTEM_SOURCE_MIC: 
                VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,4);  //49,152,000/(256*4)=48Khz -> 192kbps (best quality) -change here the sample rate
                PIC32MZ2048EFM100_delay_mSECONDS(100);
                VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL1_address,512);//Gain=0.5
                PIC32MZ2048EFM100_delay_mSECONDS(100);                
                VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,0x1804);
                break;
            case VS1003B_PA_SYSTEM_SOURCE_LINE_IN:  
                VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,10);  //49,152,000/(256*10)=19.2Khz -> 76.8kbps -change here the sample rate
                PIC32MZ2048EFM100_delay_mSECONDS(100);                
                VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL1_address,0);//Auto gain
                PIC32MZ2048EFM100_delay_mSECONDS(100);                  
                VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,0x5804);
                break;
        }
        PIC32MZ2048EFM100_delay_SECONDS(1);
        printf(" - ON");
        /*PUBLIC_ADDRESS_SYSTEM is ON*/
        
        while(VS1003B_STOP_PA_SYSTEM==0);   //This mode is ON untill the key is pressed
        printf(" - OFF");       
        
        while(VS1003B_DREQ==0);                                     //Wait until DREQ is high
        PIC32MZ2048EFM100_delay_SECONDS(3);
            
        /*RESET VS1003B and return to PLAY mode*/
        VS1003B_SOFTEARE_RESET();
        VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,0x0800); //Return to normal operation
        VS1003B_READ_SETTING_FROM_EEPROM_24FC1026();  
        VS1003B_VOLUME_SCALE(); //Set the volume (from 0 to 10, when 0 is mute) 
        VS1003B_BASS_SCALE();   //Set the bass (from 0 to 10, when 0 is mute)
            
        printf("\rINITIAL VS1003B: MUSIC MODE");           
        printf("\rVOLUME=%d",vs1003b_volume*10);
        printf("\rBASS=%d",vs1003b_bass*10);
        printf("\rLAST SONG PLAYED=%lu",VS1003B_song_INDEX);
        
        //CPU_STATUS_LEDS(SYSTEM_READY);              
    }
}









