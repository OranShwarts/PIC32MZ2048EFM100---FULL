//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                          PIC32MZ2048EFM100   -   MAIN APPLICATON                                         //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------------------------------------------***FROM WHAT FILE IT CALLES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//'Source Files' [folder] -> 'app' [folder] -> 'app.c' [file] -> 'void APP_Tasks ( void )' [function]
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <string.h> 
#include <math.h> 
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_MAIN_APPLICATON(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***CONFIGURATING THE PIC***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_MAIN_APPLICATON(void)
{
    unsigned char a,b,c,temp,data[10]="0",check,high_byte,low_byte;
    int i,j;
    float d,h,fx,fy,mRes,MX,MY,MZ,heading,pitch,roll,yf,xf,azimuth,altitude;
    signed int f1,f2,f3,f4,f5,f6,f7,f8,f9,f10,buffer[25];
    signed long s;
    unsigned int tt,aa,page,block;
    signed char adad;
    unsigned long big,xb,yb,zb,pixel;
    signed int mpu,x,y,z;
    /*988 characters (we set 'eeprom_25lc1024_data' byte number to 1000)*/
    unsigned char arr[]="abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
    
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz" 
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz" 
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
    
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz" 
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
    
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz" 
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"
                        "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz"; 
    
    /******************LCD1602 TEST******************************/ 
    /*
    LCD1602_CLEAR();
    LCD1602_SET_CURSOR(1,0);
    LCD1602_WRITE_STRING(" LCD 1602 TEST  ");
    LCD1602_SET_CURSOR(2,0);
    LCD1602_WRITE_STRING("abcdefghijklmnop");

    LCD1602_CLEAR();
    LCD1602_SET_CURSOR(1,0);
    LCD1602_WRITE_16_BIT_NUMBER(65536); //Write the number 65,536
    LCD1602_SET_CURSOR(1,15);
    LCD1602_WRITE_CUSTOM_CHARACTER(POWER_SOURCE);
    */
    /******************25LC1024 TEST******************************/
    //printf("\rTEST(1) - WREN");
    //printf("\rstart to check...");
    //i=EEPROM25LC1024_WRITE_ENABLE();
    //if  (   i==0x02){printf("GOOD (%d)",i); }
    //else{   printf("ERROR (%d)",i);         }
//PIC32MZ2048EFM100_delay_SECONDS(1); 
    //printf("\rTEST(2) - WRDI");
    //printf("\rstart to check...");
    //i=EEPROM25LC1024_WRITE_DISABLE();
    //if  (   i==0x00){printf("GOOD (%d)",i); }
    //else{   printf("ERROR (%d)",i);         }
//PIC32MZ2048EFM100_delay_SECONDS(1);     
    //printf("\rTEST(3) - WAIT TO NO OPERATION");
    //printf("\rstart to check...");
    //i=EEPROM25LC1024_WAIT_TO_NO_OPERATION();
    //if  (   i==0x00){printf("GOOD (%d)",i); }
    //else{   printf("ERROR (%d)",i);         } 
//PIC32MZ2048EFM100_delay_SECONDS(1);     
    //printf("\rTEST(4) - INITIAL");
    //printf("\rstart to check...");
    //EEPROM25LC1024_INITIAL();
    //printf("GOOD");
//PIC32MZ2048EFM100_delay_SECONDS(1); 
    //printf("\rTEST(5) - WRITE BYTE + READ BYTE");
    //printf("\rstart to check...");
    //EEPROM25LC1024_WRITE_BYTE(0,'a');
    //EEPROM25LC1024_WRITE_BYTE(1,'b');
    //EEPROM25LC1024_WRITE_BYTE(2,'c');    
    //i=EEPROM25LC1024_READ_BYTE(0);
    //if  (   i=='a'){printf("GOOD (%c)",i);  }
    //else{   printf("ERROR (%c)",i);         }
    //i=EEPROM25LC1024_READ_BYTE(1);
    //if  (   i=='b'){printf("GOOD (%c)",i);  }
    //else{   printf("ERROR (%c)",i);         }
    //i=EEPROM25LC1024_READ_BYTE(2);
    //if  (   i=='c'){printf("GOOD (%c)",i);  }
    //else{   printf("ERROR (%c)",i);         }    
//PIC32MZ2048EFM100_delay_SECONDS(1);
    //printf("\rTEST(6) - WRITE TEXT + READ TEXT");
    //printf("\rstart to check...");
    //EEPROM25LC1024_WRITE_TEXT(0,arr);
    //EEPROM25LC1024_READ_TEXT(0,988);
    //i=strcmp(arr,eeprom_25lc1024_data);
    //if  (   i==0){printf("GOOD (%s)",eeprom_25lc1024_data);    }
    //else{   printf("ERROR (%s)",eeprom_25lc1024_data);         }
//PIC32MZ2048EFM100_delay_SECONDS(1);    
    //printf("\rTEST(7) - PAGE ERASE");
    //printf("\rstart to check...");
    //EEPROM25LC1024_WRITE_TEXT(0,arr);
    //EEPROM25LC1024_PAGE_ERASE(0);       //Erase page 0
    //EEPROM25LC1024_READ_TEXT(0,256);    //Read page 0
    //for(i=0;i<255;i++)
    //{printf("\r%d",i);
    //    if(eeprom_25lc1024_data[i]==0xff)
    //    {
    //        a=1;
    //    }
    //    else
    //    {
    //       a=0;
    //        i=255;  //Stop
    //    }
    //}
    //if  (   a==1){printf("GOOD (%s)",eeprom_25lc1024_data);    }
    //else{   printf("ERROR (%s)",eeprom_25lc1024_data);         }
//PIC32MZ2048EFM100_delay_SECONDS(1);
    //printf("\rTEST(8) - SECTOR ERASE");
    //printf("\rstart to check...");
    //EEPROM25LC1024_WRITE_TEXT(0,arr);                   
    //EEPROM25LC1024_SECTOR_ERASE(0);     //Erase sector 0        
    //EEPROM25LC1024_READ_TEXT(0,256);    //Read sector 0, page 0
    //for(i=0;i<255;i++)
    //{
    //    if(eeprom_25lc1024_data[i]==0xff)
    //    {
    //       a=1;
    //    }
    //    else
    //   {
    //        a=0;
    //        i=255;  //Stop
    //    }
    //}
    //if  (   a==1){printf("GOOD (%s)",eeprom_25lc1024_data);    }
    //else{   printf("ERROR (%s)",eeprom_25lc1024_data);         }  
//PIC32MZ2048EFM100_delay_SECONDS(1);
    //printf("\rTEST(9) - CHIP ERASE");
    //printf("\rstart to check...");
    //EEPROM25LC1024_WRITE_TEXT(0,arr);
    //EEPROM25LC1024_CHIP_ERASE();printf("\reeprom_25lc1024_protection_flag=%d",eeprom_25lc1024_protection_flag);
    //EEPROM25LC1024_READ_TEXT(0,256);    //Read page 0
    //for(i=0;i<255;i++)
    //{
    //    if(eeprom_25lc1024_data[i]==0xff)
    //    {
    //        a=1;
    //    }
    //    else
    //    {
    //        a=0;
    //        i=255;  //Stop
    //    }
    //}
    //if  (   a==1){printf("GOOD (%s)",eeprom_25lc1024_data);    }
    //else{   printf("ERROR (%s)",eeprom_25lc1024_data);         } 
//PIC32MZ2048EFM100_delay_SECONDS(1);
    //printf("\rTEST(10) - PROTECTING");
    //do
    //{
    //    do
    //    {
    //        i=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
    //   }
    //    while(i=='\0');
    //
    //    switch(i)
    //    {
    //        case 'a':EEPROM25LC1024_ENTER_PROTECTING();printf("\rENTER_PROTECTION...");break;
    //        case 'b':EEPROM25LC1024_END_PROTECTING();printf("\rEXIT_PROTECTION...");break;
    //        case 'c':EEPROM25LC1024_WRITE_TEXT(0,arr);break;
    //        case 'd':EEPROM25LC1024_READ_TEXT(0,256);    //Read page 0
    //                printf("%s",eeprom_25lc1024_data);    
    //                break;
    //    }
    //}
    //while(i!='e');    
        
    /******************microSD TEST******************************/        
    //microSD_CHECK_IF_INSERTED();
        
    //microSD_FAT32_file_action_FILES_BROWSER();
        
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_index,4,0);    
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_index,5,0);
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_index,6,0);
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_index,8,0);
    
    //microSD_FAT32_file_action_CHANGE_FILE_NAME(microSD_MODE_index,4,0);
    
    //microSD_FOR_TEST_ONLY_PRINT_ROOT_SECTOR(0);
    //microSD_FOR_TEST_ONLY_PRINT_ROOT_SECTOR(8);    
    
    //for(i=16;i<112;i++)
    //{
    //    microSD_data[i+96]=microSD_data[i];
    //}
    //microSD_data[16]=0xe5;    microSD_data[17]=0xe5;    microSD_data[18]=0xe5;
    //microSD_data[48]=0xe5;    microSD_data[49]=0xe5;    microSD_data[50]=0xe5;
    //microSD_data[80]=0xe5;    microSD_data[81]=0xe5;    microSD_data[82]=0xe5;
    //microSD_CMD_24_WRITE_BLOCK(microSD_temp_address_in_SECTORS,512);    
    //PIC32MZ2048EFM100_delay_SECONDS(10);
    
    //microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_name,0,"F_BIG_TSTXT");
    //microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_index,31,0);
    //microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_index,3,0);
    //microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_index,1,0);
    //microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_index,2,0);
    
    //do
    //{
    //    microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_index,1,0);
    //}
    //while(microSD_FAT32_number_of_FILES>0);
    
    //microSD_FAT32_file_action_FILES_DELETED_BROWSER();
    
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_index,7,0);
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_name,0,"YYYYYY~1TXT");
    
    //microSD_FAT32_file_action_READ_FILE(microSD_MODE_index,2,0,microSD_with_PC,0);
    //microSD_FAT32_file_action_READ_FILE(microSD_MODE_name,0,"YOU_CHECK_AAAAAAAAAAA_LFN.txt",microSD_with_PC,0);
    
    //LFN_ROOT_count=4;
    //a=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_search_space_for_LFN,0,0,0,0);
//printf("\rmicroSD_FAT32_new_FILE_cluster=%lu",microSD_FAT32_new_FILE_cluster);
//printf("\rmicroSD_FAT32_new_FILE_address_sector=%lu",microSD_FAT32_new_FILE_address_sector);
//printf("\rmicroSD_FAT32_new_FILE_place=%d",microSD_FAT32_new_FILE_place);    
    //a=microSD_FAT32_COUNT_DELETE_FOREVER_LFN_ROOT();
    //if(a==0)
    //{
    //    printf("\r NO DELETE FOREVER ROOTS");   
    //}
    //else
    //{
    //    printf("\r DELETE FOREVER ROOTS=%d",a); 
    //}

//microSD_flag=microSD_CARD_NOT_ERROR;   
//    microSD_FAT32_file_action_RECOVER_FILE(1);

    //microSD_FAT32_CALCULATE_CHECKSUM_LFN("THIS_IS_A_TEST_FOR_LFN.txt");

    //a=microSD_FAT32_file_action_CREATE_NEW_FILE();
    //printf("\ranswer: %d",a);
    
    //a=microSD_FAT32_file_action_CHANGE_FILE_NAME(microSD_MODE_index,5,"xgrdxhdrdrderd.txt");
    //printf("\ranswer: %d",a);
    
    //microSD_FAT32_file_action_DELETE_FILE_FOREVER_for_CHANGE_FILE_NAME("ddddddddd.txt");
    //microSD_FAT32_file_action_DELETE_FILE_FOREVER_for_CHANGE_FILE_NAME("ftfktfkyftftfttdtdjtttyyy.txt");
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_name,0,"ftfktfkyftftfttdtdjtttyyy.txt");
    //printf("\r");
    //microSD_FAT32_file_action_WRITE_TO_FILE(microSD_MODE_index,30,0);
    //microSD_FAT32_file_action_WRITE_TO_FILE(microSD_MODE_name,0,"2_TEST_2TXT");
    //microSD_FAT32_file_action_WRITE_TO_FILE(microSD_MODE_index,400,0);
    //microSD_FAT32_file_action_WRITE_TO_FILE(microSD_MODE_name,0,"11111111111");
    //printf("\r\rTOTAL FILES ON microSD: %lu",microSD_FAT32_number_of_FILES);
    //printf("\rTOTAL deleted FILES ON microSD: %lu",microSD_FAT32_number_of_DELETED_FILES);    
    //printf("\rmicroSD CAPACITY: %llu / %llu (bytes)",microSD_capacity_used,microSD_capacity);
    
    /********************microSD TEST to test all the functions*************************/
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_index,1,0,microSD_show_DETAILS);
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_name,0,"0_TEST_0TXT",microSD_show_DETAILS);   //8.3 name, NOT small 'abc...' and NOT point ('.') befor 'TXT'    
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_name,0,"THIS_IS_TEST_2_LFN.txt",microSD_show_DETAILS);   //LFN name, write ALL characters
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_index,100,0,microSD_show_DETAILS);   /*FOR ERROR*/
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_name,0,"2_TEST_7TXT",microSD_show_DETAILS);  /*FOR ERROR*/    
    //microSD_FAT32_file_action_FILE_PROPERTIES(microSD_MODE_name,0,"xgrdxXFRRH.txt",microSD_show_DETAILS);   /*FOR ERROR*/
    
    //microSD_FAT32_file_action_FILES_BROWSER();
    
    //a=microSD_FAT32_file_action_CREATE_NEW_FILE();  //Do for 8.3 and LFN name
    //printf("\ranswer: %d",a);   //'0' bad, '1' good
    
    //microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_index,1,0);    
    //microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_name,0,"ACACACACTXT");   //8.3 name, NOT small 'abc...' and NOT point ('.') befor 'TXT'    
    //microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_name,0,"drrrrrrrrrrrrrrhdhtftfjtfkyfk.txt");   //LFN name, write ALL characters
    //microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_index,100,0);   /*FOR ERROR*/
    //microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_name,0,"2_TEST_7TXT");  /*FOR ERROR*/    
    //microSD_FAT32_file_action_DELETE_FILE(microSD_MODE_name,0,"xgrdxXFRRH.txt");   /*FOR ERROR*/
    
    //microSD_FAT32_file_action_FILES_DELETED_BROWSER();  //Do 'delete forever' and 'recover file'
    
    //a=microSD_FAT32_file_action_CHANGE_FILE_NAME(microSD_MODE_index,1,0);
    //a=microSD_FAT32_file_action_CHANGE_FILE_NAME(microSD_MODE_name,0,"TYTYTYTYTXT");   //8.3 name, NOT small 'abc...' and NOT point ('.') befor 'TXT'    
    //a=microSD_FAT32_file_action_CHANGE_FILE_NAME(microSD_MODE_name,0,"YOU_CHECK_FOR_LFN10.txt"); //LFN name, write ALL characters
    //a=microSD_FAT32_file_action_CHANGE_FILE_NAME(microSD_MODE_index,100,0);   /*FOR ERROR*/
    //a=microSD_FAT32_file_action_CHANGE_FILE_NAME(microSD_MODE_name,0,"2_TEST_7TXT");  /*FOR ERROR*/    
    //a=microSD_FAT32_file_action_CHANGE_FILE_NAME(microSD_MODE_name,0,"xgrdxXFRRH.txt");   /*FOR ERROR*/    
    //printf("\ranswer: %d",a);   //'1'(8.3 name) or '2'(LFN name) mean the action is done, '0' mean NOT done

    //microSD_FAT32_file_action_READ_FILE(microSD_MODE_index,3,0,microSD_with_PC,0);
    //microSD_FAT32_file_action_READ_FILE(microSD_MODE_name,0,"1_TEST_1TXT",microSD_with_PC,0);   //8.3 name, NOT small 'abc...' and NOT point ('.') befor 'TXT'
    //microSD_FAT32_file_action_READ_FILE(microSD_MODE_name,0,"yuyuyyuyuyuyuyuy.txt",microSD_with_PC,0);    //LFN name, write ALL characters
    //microSD_FAT32_file_action_READ_FILE(microSD_MODE_index,100,0,microSD_with_PC,0);   /*FOR ERROR*/
    //microSD_FAT32_file_action_READ_FILE(microSD_MODE_name,0,"2_TEST_7TXT",microSD_with_PC,0);  /*FOR ERROR*/    
    //microSD_FAT32_file_action_READ_FILE(microSD_MODE_name,0,"xgrdxXFRRH.txt",microSD_with_PC,0);   /*FOR ERROR*/ 
    
    //microSD_FAT32_file_action_WRITE_TO_FILE(microSD_MODE_index,1,0);
    //microSD_FAT32_file_action_WRITE_TO_FILE(microSD_MODE_name,0,"1_TEST_1TXT");   //8.3 name, NOT small 'abc...' and NOT point ('.') befor 'TXT'    
    //microSD_FAT32_file_action_WRITE_TO_FILE(microSD_MODE_name,0,"uuuuuuuuuuuuuuuuuuuu.txt"); //LFN name, write ALL characters  
    //microSD_FAT32_file_action_WRITE_TO_FILE(microSD_MODE_index,100,0);   /*FOR ERROR*/
    //microSD_FAT32_file_action_WRITE_TO_FILE(microSD_MODE_name,0,"2_TEST_7TXT");  /*FOR ERROR*/    
    //microSD_FAT32_file_action_WRITE_TO_FILE(microSD_MODE_name,0,"xgrdxXFRRH.txt");   /*FOR ERROR*/ 
    
    //printf("\r\rTOTAL FILES ON microSD: %lu",microSD_FAT32_number_of_FILES);
    //printf("\rTOTAL deleted FILES ON microSD: %lu",microSD_FAT32_number_of_DELETED_FILES);    
    //printf("\rmicroSD CAPACITY: %llu / %llu (bytes)",microSD_capacity_used,microSD_capacity);
    
    /********************RTCC MCP7940N*************************/
    /*
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_MINUTES,0x00);PIC32MZ2048EFM100_delay_mSECONDS(100);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_MINUTES);printf("\r%x",temp);PIC32MZ2048EFM100_delay_mSECONDS(100);
    
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_HOURS,0x00);PIC32MZ2048EFM100_delay_mSECONDS(100);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_HOURS);printf("\r%x",temp);PIC32MZ2048EFM100_delay_mSECONDS(100);
    
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_WEEKDAY,0x09);PIC32MZ2048EFM100_delay_mSECONDS(100);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_WEEKDAY);printf("\r%x",temp);PIC32MZ2048EFM100_delay_mSECONDS(100);
    
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_DAY,0x01);PIC32MZ2048EFM100_delay_mSECONDS(100);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_DAY);printf("\r%x",temp);PIC32MZ2048EFM100_delay_mSECONDS(100);
    
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_MONTH,0x01);PIC32MZ2048EFM100_delay_mSECONDS(100);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_MONTH);printf("\r%x",temp);PIC32MZ2048EFM100_delay_mSECONDS(100);
    
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_YEAR,0x00);PIC32MZ2048EFM100_delay_mSECONDS(100);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_YEAR);printf("\r%x",temp);PIC32MZ2048EFM100_delay_mSECONDS(100);    

    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_CONTROL,0x40);PIC32MZ2048EFM100_delay_mSECONDS(100);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_CONTROL);printf("\r%x",temp);PIC32MZ2048EFM100_delay_mSECONDS(100);
    
    RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_OSCTRIM,0x00);PIC32MZ2048EFM100_delay_mSECONDS(100);
    temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_OSCTRIM);printf("\r%x",temp);PIC32MZ2048EFM100_delay_mSECONDS(100);    
    */    
    //RTCCMCP7940N_WRITE_BYTE(RTCC_MCP7940N_address_WATCH_SECONDS,0x80);PIC32MZ2048EFM100_delay_mSECONDS(100);
    //temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_SECONDS);printf("\r%x",temp);PIC32MZ2048EFM100_delay_mSECONDS(100);

    
    //RTCCMCP7940N_UPDATE_TIME_and_DATE_from_PIC32();
    //RTCCMCP7940N_UPDATE_TIME_and_DATE_from_PIC32();
        
    RTCCMCP7940N_READ_TIME_STAMP(RTCC_MCP7940N_time_stamp_POWER_DOWN);
    RTCCMCP7940N_READ_TIME_STAMP(RTCC_MCP7940N_time_stamp_POWER_UP);
    //RTCCMCP7940N_RESET_TIME_STAMP();        
    
printf("\rdone");


    /********************EEPROM 24LC512*************************/
    //EEPROM24LC512_WRITE_BYTE(0b10100000,0,'A');   
    //EEPROM24LC512_READ_BYTE(0b10100000,0);         
    //printf("\reeprom24lc512_data[0]=%c",eeprom24lc512_data[0]); 
    //if(eeprom24lc512_data[0]=='A')
    //{
    //    printf("\rdGOOD");
    //}
    //else
    //{
    //    printf("\rBAD");
    //}
///////////////////////////////////////////////////Check write+read text:
//EEPROM24LC512_WRITE_TEXT(0b10100000,30,"ABCDEFGHIJKLMNOP");
//EEPROM24LC512_READ_TEXT(0b10100000,30,16);
//printf("\reeprom24lc512_data=%s",eeprom24lc512_data);
//    if(     eeprom24lc512_data[0]=='A' &&
//            eeprom24lc512_data[1]=='B' &&
//            eeprom24lc512_data[2]=='C' &&
//            eeprom24lc512_data[3]=='D' &&
//            eeprom24lc512_data[4]=='E' &&
//            eeprom24lc512_data[5]=='F' &&
//            eeprom24lc512_data[6]=='G' &&
//            eeprom24lc512_data[7]=='H' &&
//            eeprom24lc512_data[8]=='I' &&
//            eeprom24lc512_data[9]=='J' &&
//            eeprom24lc512_data[10]=='K' &&
//            eeprom24lc512_data[11]=='L' &&
//            eeprom24lc512_data[12]=='M' &&
//            eeprom24lc512_data[13]=='N' &&
//            eeprom24lc512_data[14]=='O' &&
//            eeprom24lc512_data[15]=='P'    )
//    {
//        printf("\rdGOOD");
//    }
//    else
//    {
//        printf("\rBAD");
//    }    
    

//GP2Y0A02YK0F_SENSOR;
//GP2Y0A02YK0F_CONFIGURATION(DISTANCE_SENSOR_read_in_cm);

    /********************AM2302 and DS18B20*************************/
    //PIC32MZ2048EFM100_delay_SECONDS(2);
    //AM2302_SENSOR;
    //AM2302_READ_SENSOR();
        
    //DS18B20_SENSOR;
    //PIC32MZ2048EFM100_delay_mSECONDS(10);
    //DS18B20_TEST_COMMUNICATION();                   PIC32MZ2048EFM100_delay_SECONDS(3); 
    //DS18B20_KIND_OF_POWER_SUPLY();                  PIC32MZ2048EFM100_delay_SECONDS(3);
    //DS18B20_SET_HIGH_LIMIT_and_LOW_LIMIT_ALARMS();  PIC32MZ2048EFM100_delay_SECONDS(3);
    //DS18B20_READ_DATA_IN_EEPROM_and_SCRATCHPAD();   //PIC32MZ2048EFM100_delay_SECONDS(3);
    //DS18B20_READ_SENSOR();                          //PIC32MZ2048EFM100_delay_SECONDS(3);
    //DS18B20_CHECK_IF_ALARM_ACTIVATED();

    
//tt=0xffd0;
//tt=((~tt) & 0x0000ffff) + 1;
//printf("\rd= %d",tt);
//d=tt * 0.0625;
//printf("\rd= %4.4f",d);
/*
#define DS18B20_action_TEST_COMMUNICATION                   
#define DS18B20_action_KIND_OF_POWER_SUPLY                     
#define DS18B20_action_SET_HIGH_LIMIT_and_LOW_LIMIT_ALARMS  
#define DS18B20_action_READ_ALARMS_IN_EEPROM                
#define DS18B20_action_READ_TEMPRATURE                      
#define DS18B20_action_CHECK_IF_ALARM_ACTIVATED             
#define DS18B20_action_NUMBER_OF_SENSORS_and_READ_ROM_DATA  
*/
    
        /********************IR RECEIVER*************************/
        //IR_RECEIVER_SAVE_KEYS_IN_EEPROM();
        //IR_RECEIVER_FIND_PROTOCOL_KIND();

        /********************MPU9250*************************/
//MPU9250_CALIBRATION_ACCELEROMETER();
//AK8963_CALIBRATION_MAGNETOMETER();
//MPU9250_CALIBRATION_GYROSCOPE();


/********************VS1003B*************************/
/*PLAY MUSIC:*/
//VS1003B_INITIAL();
//PIC32MZ2048EFM100_delay_SECONDS(1);
//a=VS1003B_PLAY_SONG(microSD_MODE_index,14,0,VS1003B_PLAY_without_SHOW_INFO);
//printf("\ra=%d",a);
//a=VS1003B_PLAY_SONG(microSD_MODE_index,35,0,VS1003B_PLAY_and_SHOW_INFO);
//printf("\ra=%d",a);
//VS1003B_song_INDEX=1;
//VS1003B_WRITE_SETTING_TO_EEPROM_24FC1026();
//VS1003B_PLAY_ALL(3);
//printf("\rcanceled playing");
/*PUBLIC ADDRESS SYSTEM:*/
//VS1003B_PUBLIC_ADDRESS_SYSTEM(VS1003B_PA_SYSTEM_SOURCE_LINE_IN);
//VS1003B_PUBLIC_ADDRESS_SYSTEM(VS1003B_PA_SYSTEM_SOURCE_MIC);
/*RECORDING:*/
//VS1003B_RECORDING(VS1003B_RECORDING_SOURCE_LINE_IN,VS1003B_RECORDING_ECHO,VS1003B_REC_SAMPLE_RATE_8000Hz);//wrong echo/no_echo
//VS1003B_RECORDING(VS1003B_RECORDING_SOURCE_MIC,VS1003B_RECORDING_ECHO,VS1003B_REC_SAMPLE_RATE_16000Hz);
//printf("\rdone");
/*
8000Hz      
9600Hz      
12000Hz     
12800Hz     
16000Hz     
19200Hz     
24000Hz-v   
32000Hz     
38400Hz     
48000Hz     
*/

        /********************TFT ILI9341*************************/
//ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
//ILI9341_DRAW_LINE(ILI9341_YELLOW,10,10,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);
/*
ILI9341_SET_FORM_VIEW(ILI9341_form_view_NORMAL);PIC32MZ2048EFM100_delay_SECONDS(1);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
ILI9341_DRAW_LINE_HORIZONTAL(ILI9341_YELLOW,10,10,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_DRAW_LINE_VERTICAL(ILI9341_YELLOW,10,101,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_DRAW_LINE_HORIZONTAL(ILI9341_YELLOW,101,101,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_DRAW_LINE_VERTICAL(ILI9341_YELLOW,101,10,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);

ILI9341_SET_FORM_VIEW(ILI9341_form_view_Y_MIRROR);PIC32MZ2048EFM100_delay_SECONDS(1);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
ILI9341_DRAW_LINE(ILI9341_YELLOW,10,10,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_MIRROR);PIC32MZ2048EFM100_delay_SECONDS(1);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
ILI9341_DRAW_LINE(ILI9341_YELLOW,10,10,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_Y_MIRROR);PIC32MZ2048EFM100_delay_SECONDS(1);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
ILI9341_DRAW_LINE(ILI9341_YELLOW,10,10,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE);PIC32MZ2048EFM100_delay_SECONDS(1);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
ILI9341_DRAW_LINE(ILI9341_YELLOW,10,10,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE_Y_MIRROR);PIC32MZ2048EFM100_delay_SECONDS(1);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
ILI9341_DRAW_LINE(ILI9341_YELLOW,10,10,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE_X_MIRROR);PIC32MZ2048EFM100_delay_SECONDS(1);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
ILI9341_DRAW_LINE(ILI9341_YELLOW,10,10,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE_X_Y_MIRROR);PIC32MZ2048EFM100_delay_SECONDS(1);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
ILI9341_DRAW_LINE(ILI9341_YELLOW,10,10,100,7);PIC32MZ2048EFM100_delay_SECONDS(3);
printf("\rdone");
*/
//ILI9341_SET_FORM_VIEW(ILI9341_form_view_NORMAL);
//ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
//ILI9341_DRAW_SQUARE_EXTERNAL(ILI9341_YELLOW,10,10,100,100,7);
//ILI9341_DRAW_SQUARE_INTERNAL(ILI9341_YELLOW,10,100,100,100);
//ILI9341_DRAW_SQUARE_AND_FILL(ILI9341_YELLOW,ILI9341_RED,10,130,100,100,7);

//ILI9341_SET_FORM_VIEW(ILI9341_form_view_NORMAL);
//ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_tractor);
//ILI9341_SPI_HIGH_SPEED;
//ILI9341_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(yellow_box,30,30,100,100);
//ILI9341_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(yellow_box,200,30,100,100);

//ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE);
//ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(56);
//ILI9341_SPI_HIGH_SPEED;
//ILI9341_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(57,30,30,100,100);
//ILI9341_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(57,200,30,100,100);        
//ILI9341_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(58,100,70,10,20);         
      
//ILI9341_PICTURES_SLIDESHOW(ILI9341_picture_from_internal_flash,pic_tractor,0,0,100);        
        
        


//ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_tractor);
//ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(59);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//ILI9341_SET_OPERATION_MODE(ILI9341_operation_mode_DISPLAY_INVERSION_ON); 


/*
ILI9341_SPI_HIGH_SPEED;
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_RED);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_GREEN);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_BLUE);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_YELLOW);
PIC32MZ2048EFM100_delay_SECONDS(3);
*/

//ILI9341_ENTER_SLEEP();
//PIC32MZ2048EFM100_delay_SECONDS(3);
//ILI9341_WAKE_UP();   

/*
tt=ILI9341_YELLOW;
    ILI9341_PAGE_ADDRESS_SET(0,100);    //Start pixel
    ILI9341_COLUMN_ADDRESS_SET(0,100);  //Start pixel
    
    ILI9341_chip_SELECT;
    ILI9341_DCX=0;                                                              //Control pin: command
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(ILI9341_use_SPI_module,0x2c);         //Command
    ILI9341_DCX=1;                                                              //Control pin: data
    for(pixel=0;pixel<10000;pixel++)    //320*240=76,800 pixels
    {
        ILI9341_SPI_FAST_WRITE(tt>>8);   //data, high byte 
        ILI9341_SPI_FAST_WRITE(tt);   //data, low byte   
    }
    ILI9341_chip_deSELECT;   
*/

/*
//FULL TEST
ILI9341_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
ILI9341_DRAW_LINE(ILI9341_YELLOW,50,50,100,10); //horizontal line
ILI9341_DRAW_LINE(ILI9341_PINK,70,150,20,150);  //vertical line
ILI9341_DRAW_SQUARE_EXTERNAL(ILI9341_BLUE,10,10,30,60,5);
ILI9341_DRAW_SQUARE_INTERNAL(ILI9341_CYAN,70,200,20,40);
ILI9341_DRAW_SQUARE_AND_FILL(ILI9341_RED,ILI9341_GREENYELLOW,170,120,100,100,10);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_BLUE);
ILI9341_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(yellow_box,30,30,100,100);
ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(57,100,30,100,100);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_tractor);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE,ILI9341_with_EEPROM_24FC1026_save);
ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(56);



ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_CYAN);
//ILI9341_DRAW_CIRCLE(ILI9341_YELLOW,50,50,10,10);
*/
//ILI9341_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_NORMAL,ILI9341_with_EEPROM_24FC1026_save); 

//ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_CYAN);
//ILI9341_BACKLIGHT_SETTING();


//ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE_X_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
//ILI9341_ALL_PICTURES_SLIDESHOW(0);

        /********************XPT2046 TEST*************************/  
//ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE_X_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);    //2.4"
//ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE,ILI9341_with_EEPROM_24FC1026_dont_save);      //2.8"
//XPT2046_DISPLAY_TOUCH_CALIBRATION(XPT2046_mode_8BITS);
//XPT2046_TEST_TOUCH_BEFORE_CALIBRATION(XPT2046_mode_12BITS);

//ILI9341_SET_FORM_VIEW(ILI9341_form_view_X_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
//ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
//ILI9341_DRAW_SQUARE_EXTERNAL(ILI9341_BLUE,10,10,30,60,5);
//ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(12,0);

       /********************ILI9341 PMP TEST*************************/
/*
ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_PMP_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_NORMAL,ILI9341_with_EEPROM_24FC1026_save);
i=100;
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_BLACK);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_NAVY); PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_DARKGREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);        
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_DARKCYAN);PIC32MZ2048EFM100_delay_mSECONDS(i);         
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_MAROON);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_OLIVE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_LIGHTGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);        
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_DARKGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);         
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_BLUE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_GREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_CYAN); PIC32MZ2048EFM100_delay_mSECONDS(i);             
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_RED); PIC32MZ2048EFM100_delay_mSECONDS(i);             
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_MAGENTA);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_YELLOW);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_WHITE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_ORANGE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_GREENYELLOW); PIC32MZ2048EFM100_delay_mSECONDS(i);     
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_PINK); PIC32MZ2048EFM100_delay_mSECONDS(i);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_5);
ILI9341_BACKLIGHT_SETTING();
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_Y_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_X_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_X_Y_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE_Y_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE_X_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE_X_Y_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_save);
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
ILI9341_PMP_DRAW_LINE(ILI9341_YELLOW,50,50,100,10); //horizontal line
ILI9341_PMP_DRAW_LINE(ILI9341_PINK,70,150,20,150);  //vertical line
ILI9341_PMP_DRAW_SQUARE_EXTERNAL(ILI9341_BLUE,10,10,30,60,5);
ILI9341_PMP_DRAW_SQUARE_INTERNAL(ILI9341_CYAN,70,200,20,40);
ILI9341_PMP_DRAW_SQUARE_AND_FILL(ILI9341_RED,ILI9341_GREENYELLOW,170,120,100,100,10);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_1,30,30,100,100);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
ILI9341_PMP_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_CONVERT_BITS,ILI9341_with_EEPROM_24FC1026_save);
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_PMP_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_8_COLORS,ILI9341_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_PMP_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_CONVERT_BITS_and_8_COLORS,ILI9341_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_PMP_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PICTURE_SLIDESHOW(ILI9341_picture_from_internal_flash,pic_2,0,ILI9341_slideshow_direction_up,10);
ILI9341_PMP_PICTURE_SLIDESHOW(ILI9341_picture_from_internal_flash,pic_2,0,ILI9341_slideshow_direction_down,10);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_ENTER_SLEEP();
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_WAKE_UP();
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(28,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(29,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(30,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(31,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(32,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(33,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(34,10,30,100,100);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(35,100,30,20,70);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(36,200,30,90,50);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PMP_ALL_PICTURES_SLIDESHOW(1);
*/

       /********************ILI9341 SPI TEST*************************/
/*
PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_4,SPI_mode_0,SPI_baud_rate_10Mhz);
ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_SPI_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_NORMAL,ILI9341_with_EEPROM_24FC1026_save);
i=100;
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_BLACK);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_NAVY); PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_DARKGREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);        
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_DARKCYAN);PIC32MZ2048EFM100_delay_mSECONDS(i);         
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_MAROON);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_OLIVE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_LIGHTGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);        
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_DARKGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);         
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_BLUE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_GREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_CYAN); PIC32MZ2048EFM100_delay_mSECONDS(i);             
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_RED); PIC32MZ2048EFM100_delay_mSECONDS(i);             
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_MAGENTA);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_YELLOW);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_WHITE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_ORANGE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_GREENYELLOW); PIC32MZ2048EFM100_delay_mSECONDS(i);     
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_PINK); PIC32MZ2048EFM100_delay_mSECONDS(i);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_5);
ILI9341_BACKLIGHT_SETTING();
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_Y_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_X_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_X_Y_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE_Y_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE_X_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE_X_Y_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_save);
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
ILI9341_SPI_DRAW_LINE(ILI9341_YELLOW,50,50,100,10); //horizontal line
ILI9341_SPI_DRAW_LINE(ILI9341_PINK,70,150,20,150);  //vertical line
ILI9341_SPI_DRAW_SQUARE_EXTERNAL(ILI9341_BLUE,10,10,30,60,5);
ILI9341_SPI_DRAW_SQUARE_INTERNAL(ILI9341_CYAN,70,200,20,40);
ILI9341_SPI_DRAW_SQUARE_AND_FILL(ILI9341_RED,ILI9341_GREENYELLOW,170,120,100,100,10);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_1,30,30,100,100);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
ILI9341_SPI_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_CONVERT_BITS,ILI9341_with_EEPROM_24FC1026_save);
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_SPI_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_8_COLORS,ILI9341_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_SPI_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_CONVERT_BITS_and_8_COLORS,ILI9341_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_SPI_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PICTURE_SLIDESHOW(ILI9341_picture_from_internal_flash,pic_2,0,ILI9341_slideshow_direction_up,10);
ILI9341_SPI_PICTURE_SLIDESHOW(ILI9341_picture_from_internal_flash,pic_2,0,ILI9341_slideshow_direction_down,10);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_ENTER_SLEEP();
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_WAKE_UP();
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(28,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(29,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(30,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(31,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(32,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(33,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(34,10,30,100,100);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(35,100,30,20,70);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(36,200,30,90,50);
PIC32MZ2048EFM100_delay_SECONDS(3);
*/
//ILI9341_SPI_ALL_PICTURES_SLIDESHOW(1);
////////////////////////////////////////////////////////// 

//PIC32MZ2048EFM100_delay_SECONDS(1);    
//ILI9341_PMP_SET_FORM_VIEW(ILI9341_form_view_X_MIRROR,ILI9341_with_EEPROM_24FC1026_dont_save);
//ILI9341_PMP_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
//ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
//PIC32MZ2048EFM100_delay_SECONDS(1); 
//ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
//PIC32MZ2048EFM100_delay_SECONDS(1); 
//ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
 
/*
PIC32MZ2048EFM100_delay_SECONDS(3);    
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);  
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);  
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);  
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_5);  
*/
//XPT2046_TEST_TOUCH_BEFORE_CALIBRATION(XPT2046_mode_8BITS);
       
/********************MT29F2G16ABAEAWP TEST*************************/  

/*
    ILI9341_PMP_PAGE_ADDRESS_SET(100,129);         //ILI9341 page start + end   
    ILI9341_PMP_COLUMN_ADDRESS_SET(100,129);
         
    ILI9341_DCX=0;                                                              //Control pin: command    
    ILI9341_chip_SELECT;
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    ILI9341_DCX=1;  //Control pin: data
    ILI9341_chip_deSELECT;
    
MT29F2G16ABAEAWP_DELETE_DATA(0,1);  //Erase BLOCK 0 

MT29F2G16ABAEAWP_WP=1;  //Unprotected
PIC32MZ2048EFM100_delay_mSECONDS(1);

MT29F2G16ABAEAWP_CE=0;  //Enable

page=20;block=0;
//a=MT29F2G16ABAEAWP_ERASE_BLOCK(block);printf("\ra=%d",a);

mt29f2g16abaeawp_data[0]=ILI9341_OLIVE;
a=MT29F2G16ABAEAWP_PROGRAM_PAGE(page,block);printf("\ra=%d",a);

PIC32MZ2048EFM100_delay_mSECONDS(1);
MT29F2G16ABAEAWP_WP=0;  //Protected
PIC32MZ2048EFM100_delay_mSECONDS(1);

mt29f2g16abaeawp_pixel_counter=0;
mt29f2g16abaeawp_pixel_limit=989;
MT29F2G16ABAEAWP_READ_PAGE(MT29F2G16ABAEAWP_READ_MODE_one_page,35,page,block);
MT29F2G16ABAEAWP_CE=1;  //Disable
            ILI9341_chip_SELECT;
            for(tt=0;tt<900;tt++)
            {
                PIC32MZ2048EFM100_PMP_WRITE(mt29f2g16abaeawp_data[tt]);   //data 
            }
            ILI9341_chip_deSELECT;
printf("\r"); 
for(tt=0;tt<900;tt++)
{
    printf("%x |",mt29f2g16abaeawp_data[tt]);
    PIC32MZ2048EFM100_delay_mSECONDS(100);
}
*/

//MT29F2G16ABAEAWP_COPY_PICTURE_FROM_microSD(microSD_MODE_index,49,0,30,30);  //Less than a PAGE (900 words+35 BMP header)
//MT29F2G16ABAEAWP_COPY_PICTURE_FROM_microSD(microSD_MODE_index,48,0,40,40);  //More than a PAGE (1600 words+35 BMP header)

//ILI9341_WITH_MT29F2G16ABAEAWP_READ_PICTURE(0,0,30,30,0,0);
//ILI9341_WITH_MT29F2G16ABAEAWP_READ_PICTURE(0,0,40,40,0,0);
//ILI9341_WITH_MT29F2G16ABAEAWP_READ_PICTURE(0,0,100,100,63,0);
//ILI9341_WITH_MT29F2G16ABAEAWP_READ_PICTURE(0,0,30,30,1,0);
//ILI9341_WITH_MT29F2G16ABAEAWP_READ_PICTURE(0,0,240,320,0,0);
//ILI9341_WITH_MT29F2G16ABAEAWP_READ_PICTURE(120,120,40,40,0,0);
/*
aa=900;
ILI9341_PMP_PAGE_ADDRESS_SET(100,199);         //ILI9341 page start + end   
ILI9341_PMP_COLUMN_ADDRESS_SET(100,199);
ILI9341_DCX=0;                                                              //Control pin: command    
ILI9341_chip_SELECT;
PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
ILI9341_DCX=1;  //Control pin: data
ILI9341_chip_deSELECT;

mt29f2g16abaeawp_data_place=0;
MT29F2G16ABAEAWP_CE=0;  //Enable
MT29F2G16ABAEAWP_READ(35,0,0,aa);
MT29F2G16ABAEAWP_READ_2(989);
MT29F2G16ABAEAWP_READ_2(1024);
MT29F2G16ABAEAWP_READ_2(1024);
MT29F2G16ABAEAWP_READ_2(1024);
MT29F2G16ABAEAWP_READ_2(1024);
MT29F2G16ABAEAWP_READ_2(1024);
MT29F2G16ABAEAWP_READ_2(1024);
MT29F2G16ABAEAWP_READ_2(1024);
MT29F2G16ABAEAWP_READ_2(1024);
MT29F2G16ABAEAWP_READ_3();
//mt29f2g16abaeawp_pixel_counter=0;mt29f2g16abaeawp_pixel_limit=1024;MT29F2G16ABAEAWP_READ_PAGE(1,35,0,0);
MT29F2G16ABAEAWP_CE=1;  //Disable
ILI9341_chip_SELECT;
for(tt=0;tt<mt29f2g16abaeawp_data_place;tt++)
{
    PIC32MZ2048EFM100_PMP_WRITE(mt29f2g16abaeawp_data[tt]);   //data 
}
ILI9341_chip_deSELECT; 


printf("\rREAD ALL");
*/

/********************SSD1963 TEST*************************/  
//SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_GREEN);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_1);
//PIC32MZ2048EFM100_delay_SECONDS(2);
//        LCD_Write_COM(0x36);		//rotation
//		LCD_Write_DATA(0x20);

//SSD1963_SET_FORM_VIEW(SSD1963_form_view_NORMAL,SSD1963_with_EEPROM_24FC1026_dont_save);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
//SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(yellow_box,30,30,100,100);
//SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_1,30,130,240,320);
//SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_BLUE);
/*
i=100;
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_BLACK);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_NAVY); PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_DARKGREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);        
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_DARKCYAN);PIC32MZ2048EFM100_delay_mSECONDS(i);         
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_MAROON);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_OLIVE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_LIGHTGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);        
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_DARKGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);         
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_BLUE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_GREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_CYAN); PIC32MZ2048EFM100_delay_mSECONDS(i);             
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_RED); PIC32MZ2048EFM100_delay_mSECONDS(i);             
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_MAGENTA);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_YELLOW);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_WHITE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_ORANGE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_GREENYELLOW); PIC32MZ2048EFM100_delay_mSECONDS(i);     
SSD1963_DRAW_WHOLE_DISPLAY(ILI9341_PINK); PIC32MZ2048EFM100_delay_mSECONDS(i);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_DRAW_LINE(ILI9341_YELLOW,50,50,100,10); //horizontal line
SSD1963_DRAW_LINE(ILI9341_PINK,70,150,20,150);  //vertical line
SSD1963_DRAW_SQUARE_EXTERNAL(ILI9341_BLUE,10,10,30,60,5);
SSD1963_DRAW_SQUARE_INTERNAL(ILI9341_CYAN,70,200,20,40);
SSD1963_DRAW_SQUARE_AND_FILL(ILI9341_RED,ILI9341_GREENYELLOW,170,120,100,100,10);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(yellow_box,30,30,100,100);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_1,30,130,320,240);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(56,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(57,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(58,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(59,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(60,0);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_GREEN);
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(82,30,130,320,240);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(83,30,130,320,240);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(84,30,130,320,240);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_PICTURE_SLIDESHOW(SSD1963_picture_from_internal_flash,pic_2,0,SSD1963_slideshow_direction_up,10);
SSD1963_PICTURE_SLIDESHOW(SSD1963_picture_from_internal_flash,pic_2,0,SSD1963_slideshow_direction_down,10);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_enter);
PIC32MZ2048EFM100_delay_SECONDS(5);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_exit);
PIC32MZ2048EFM100_delay_SECONDS(5);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_and_SSD1963_enter);
PIC32MZ2048EFM100_delay_SECONDS(5);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_and_SSD1963_exit);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_CONVERT_BITS,SSD1963_with_EEPROM_24FC1026_dont_save);    
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_8_COLORS,SSD1963_with_EEPROM_24FC1026_dont_save);    
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_CONVERT_BITS_and_8_COLORS,SSD1963_with_EEPROM_24FC1026_dont_save);    
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_NORMAL,SSD1963_with_EEPROM_24FC1026_dont_save);    
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_ALL_PICTURES_SLIDESHOW(1);
*/



//PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(50);



/////////////////////////////////////////////////////////////////
//PWM:
//OCxR: read-only slave duty cycle
//OCxRS: to update the PWM duty cycle
//On every timer to period register match event (end of PWM period), the duty cycle register, OCxR, is loaded with the contents of OCxRS
/*
T2CONbits.ON=0;
OC1CONbits.ON=0;
OC1CONbits.SIDL=0; 
OC1CONbits.OC32=0;
OC1CONbits.OCFLT=0;
OC1CONbits.OCTSEL=0;
OC1CONbits.OCM=6;  
T2CONbits.SIDL=0;
T2CONbits.TGATE=0;
T2CONbits.TCKPS=1;
T2CONbits.T32=0;      
T2CONbits.TCS=0;
TMR2= 0;
        //A write to PRy configures the PWM frequency
        PR2 = ( 100000000 / (32000 * 1) ) - 1;//F=16000   actualyF=8000   PR2=6249
        //A write to OCxRS configures the duty cycle
        OC1RS = (PR2 + 1) * ((float)100 / 100);
T2CONbits.ON=1;

OC1CONbits.ON=1;
*/
/*
    OC1CON = 0x0000; // Turn off the OC1 when performing the setup
    OC1R = 0x0064; // Initialize primary Compare register
    OC1RS = 0x0128; // Initialize secondary Compare register
    OC1CON = 0x0006; // Configure for PWM mode without Fault pin enabled
    PR2 = 0x00C7; // Set period
    IFS0CLR = 0x00000100; // Clear the T2 interrupt flag
    IEC0CLR = 0x00000100; // disable T2 interrupt
    T2CONSET = 0x8000; // Enable Timer2
    OC1CONSET = 0x8000; // Enable OC1
/////////////////////////////////////////////////////////////////
/*
PR2=0xffff;

T2CONbits.ON=1;
T2CONbits.SIDL=0;
T2CONbits.TGATE=0;
T2CONbits.TCKPS=4;
T2CONbits.T32=0;      
T2CONbits.TCS=0;

OC1CONbits.ON;
OC1CONbits.SIDL=0; 
OC1CONbits.OC32=0;
OC1CONbits.OCFLT=0;
OC1CONbits.OCTSEL=0;
OC1CONbits.OCM=6;         
*/
/********************SSD1963 TEST 800*480*************************/ 
/*
SSD1963_SET_FORM_VIEW(SSD1963_form_view_NORMAL,SSD1963_with_EEPROM_24FC1026_dont_save);
i=200;
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_BLACK);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_NAVY); PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_DARKGREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);        
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_DARKCYAN);PIC32MZ2048EFM100_delay_mSECONDS(i);         
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_MAROON);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_PURPLE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_OLIVE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_LIGHTGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);        
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_DARKGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);         
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_BLUE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_GREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_CYAN); PIC32MZ2048EFM100_delay_mSECONDS(i);             
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_RED); PIC32MZ2048EFM100_delay_mSECONDS(i);             
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_MAGENTA);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_YELLOW);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_WHITE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_ORANGE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_GREENYELLOW); PIC32MZ2048EFM100_delay_mSECONDS(i);     
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_PINK); PIC32MZ2048EFM100_delay_mSECONDS(i);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE_X_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE_X_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_NORMAL,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
SSD1963_TFT_SETTING();
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_enter);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_exit);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_and_SSD1963_enter);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_and_SSD1963_exit);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_CONVERT_BITS,SSD1963_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_8_COLORS,SSD1963_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_CONVERT_BITS_and_8_COLORS,SSD1963_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_NORMAL,SSD1963_with_EEPROM_24FC1026_save);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_DRAW_LINE(SSD1963_YELLOW,50,50,100,10); //horizontal line
SSD1963_DRAW_LINE(SSD1963_PINK,70,150,20,150);  //vertical line
SSD1963_DRAW_SQUARE_EXTERNAL(SSD1963_BLUE,10,10,30,30,5);
SSD1963_DRAW_SQUARE_INTERNAL(SSD1963_CYAN,70,200,20,40);
SSD1963_DRAW_SQUARE_AND_FILL(SSD1963_RED,ILI9341_GREENYELLOW,170,120,100,100,10);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_1,100,100,100,100);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(1,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(2,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(3,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(4,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(5,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(6,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(7,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(8,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(9,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(10,0);
PIC32MZ2048EFM100_delay_SECONDS(7); 
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(11,10,0,660,371);
PIC32MZ2048EFM100_delay_SECONDS(7); 
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(12,30,130,400,400);
PIC32MZ2048EFM100_delay_SECONDS(7); 
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(13,30,50,500,333);
PIC32MZ2048EFM100_delay_SECONDS(7); 
SSD1963_PICTURE_SLIDESHOW(SSD1963_picture_from_internal_flash,pic_2,0,ILI9341_slideshow_direction_up,10);
SSD1963_PICTURE_SLIDESHOW(SSD1963_picture_from_internal_flash,pic_2,0,ILI9341_slideshow_direction_down,10);
PIC32MZ2048EFM100_delay_SECONDS(3);
//SSD1963_ALL_PICTURES_SLIDESHOW(7);  //Way #1: from the index inserted
SSD1963_ALL_PICTURES_SLIDESHOW(0);  //Way #2: from EEPROM
*/
/********************SSD1963 TEST 480*272*************************/
/*
SSD1963_SET_FORM_VIEW(SSD1963_form_view_NORMAL,SSD1963_with_EEPROM_24FC1026_dont_save);
i=200;
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_BLACK);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_NAVY); PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_DARKGREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);        
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_DARKCYAN);PIC32MZ2048EFM100_delay_mSECONDS(i);         
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_MAROON);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_PURPLE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_OLIVE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_LIGHTGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);        
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_DARKGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);         
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_BLUE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_GREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_CYAN); PIC32MZ2048EFM100_delay_mSECONDS(i);             
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_RED); PIC32MZ2048EFM100_delay_mSECONDS(i);             
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_MAGENTA);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_YELLOW);PIC32MZ2048EFM100_delay_mSECONDS(i);           
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_WHITE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_ORANGE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_GREENYELLOW); PIC32MZ2048EFM100_delay_mSECONDS(i);     
SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_PINK); PIC32MZ2048EFM100_delay_mSECONDS(i);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE_X_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE_X_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
SSD1963_SET_FORM_VIEW(SSD1963_form_view_NORMAL,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
SSD1963_TFT_SETTING();
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_enter);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_exit);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_and_SSD1963_enter);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_and_SSD1963_exit);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_CONVERT_BITS,SSD1963_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_8_COLORS,SSD1963_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_CONVERT_BITS_and_8_COLORS,SSD1963_with_EEPROM_24FC1026_dont_save);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_NORMAL,SSD1963_with_EEPROM_24FC1026_save);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_DRAW_LINE(SSD1963_YELLOW,50,50,100,10); //horizontal line
SSD1963_DRAW_LINE(SSD1963_PINK,70,150,20,150);  //vertical line
SSD1963_DRAW_SQUARE_EXTERNAL(SSD1963_BLUE,10,10,30,30,5);
SSD1963_DRAW_SQUARE_INTERNAL(SSD1963_CYAN,70,200,20,40);
SSD1963_DRAW_SQUARE_AND_FILL(SSD1963_RED,ILI9341_GREENYELLOW,170,120,100,100,10);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_1,100,100,100,100);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(15,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(16,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(17,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(18,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(19,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(20,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(21,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(22,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(23,0);
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(24,0);
PIC32MZ2048EFM100_delay_SECONDS(7); 
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(25,10,0,167,167);
PIC32MZ2048EFM100_delay_SECONDS(7); 
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(26,30,130,160,160);
PIC32MZ2048EFM100_delay_SECONDS(7); 
SSD1963_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_microSD(27,30,10,200,200);
PIC32MZ2048EFM100_delay_SECONDS(7); 
SSD1963_PICTURE_SLIDESHOW(SSD1963_picture_from_internal_flash,pic_4,0,ILI9341_slideshow_direction_up,10);
SSD1963_PICTURE_SLIDESHOW(SSD1963_picture_from_internal_flash,pic_4,0,ILI9341_slideshow_direction_down,10);
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_ALL_PICTURES_SLIDESHOW(15);  //Way #1: from the index inserted
//SSD1963_ALL_PICTURES_SLIDESHOW(0);  //Way #2: from EEPROM
*/
//SSD1963_SET_FORM_VIEW(SSD1963_form_view_NORMAL,SSD1963_with_EEPROM_24FC1026_dont_save);

//PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_4,SPI_mode_0,SPI_baud_rate_25Mhz);
//ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
//ILI9341_SPI_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_NORMAL,ILI9341_with_EEPROM_24FC1026_save);
//ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);  

/********************MT29F2G16ABAEAWP TEST*************************/ 
/*
T29F2G16ABAEAWP_DELETE_DATA(0,1);  //Erase BLOCK 0
MT29F2G16ABAEAWP_DELETE_DATA(0,2048);  //Erase all device (2048 blocks)
MT29F2G16ABAEAWP_WP=1;
PIC32MZ2048EFM100_delay_mSECONDS(1); 
MT29F2G16ABAEAWP_CE=0;  //Enable
a=MT29F2G16ABAEAWP_PROGRAM_PAGE(30,0);
printf("\ra=%d",a);
PIC32MZ2048EFM100_delay_mSECONDS(1); 
MT29F2G16ABAEAWP_WP=0;
PIC32MZ2048EFM100_delay_mSECONDS(1);
MT29F2G16ABAEAWP_READ_PAGE(0,30,0);
printf("\r");
for(i=0;i<1024;i++)
{
    printf("%d |",mt29f2g16abaeawp_data[i]);
    PIC32MZ2048EFM100_delay_mSECONDS(100); 
}
MT29F2G16ABAEAWP_CE=1;
*/
/////////////////////////////


/*
 * Delete the place for the picture (as full screen): 
 * 320*240  = 76835 words   / 65536(1 block) = 2 blocks
 * 480*272  = 130595 words  / 65536(1 block) = 2 blocks
 * 800*480  = 384035 words  / 65536(1 block) = 6 blocks
 * 1024*600 = 614435 words  / 65536(1 block) = 10 blocks
 */
//#define MT29F2G16ABAEAWP_screen_resolution (number of blocks)     2
//#define MT29F2G16ABAEAWP_PICTURE_1    0 * MT29F2G16ABAEAWP_screen_resolution 
//#define MT29F2G16ABAEAWP_PICTURE_2    1 * MT29F2G16ABAEAWP_screen_resolution
//#define MT29F2G16ABAEAWP_PICTURE_3    2 * MT29F2G16ABAEAWP_screen_resolution 
//Set the name for the pictures:
//#define PICTURE_MAIN_MANU              MT29F2G16ABAEAWP_PICTURE_1
//#define PICTURE_PROGRAM_1              MT29F2G16ABAEAWP_PICTURE_1
/*
mt29f2g16abaeawp_page_index=0;
mt29f2g16abaeawp_block_index=0; //When enter to writing, set the block start!!! where the picture starts
MT29F2G16ABAEAWP_DELETE_PICTURE(MT29F2G16ABAEAWP_picture_1);  //Erase BLOCK 0,1
    MT29F2G16ABAEAWP_WP=1;  
    PIC32MZ2048EFM100_delay_mSECONDS(1);
    
    MT29F2G16ABAEAWP_CE=0; 
*/
/*Read from the microSD 4 sectors = 2048 bytes = 1024 words)*/
    /*
for(a=0;a<75;a++)
{    
    mt29f2g16abaeawp_words_to_write=0;
    for(aa=1;aa<257;)
    {
        low_byte=ILI9341_PURPLE;
        high_byte=ILI9341_PURPLE>>8;
        mt29f2g16abaeawp_data[aa]=((high_byte<<8) | low_byte);
        aa++;
        mt29f2g16abaeawp_words_to_write++;
        low_byte=ILI9341_YELLOW;
        high_byte=ILI9341_YELLOW>>8;
        mt29f2g16abaeawp_data[aa]=((high_byte<<8) | low_byte);
        aa++;
        mt29f2g16abaeawp_words_to_write++;        
    }
    for(aa=257;aa<513;)
    {
        low_byte=ILI9341_PURPLE;
        high_byte=ILI9341_PURPLE>>8;
        mt29f2g16abaeawp_data[aa]=((high_byte<<8) | low_byte);
        aa++;
        mt29f2g16abaeawp_words_to_write++;
        low_byte=ILI9341_YELLOW;
        high_byte=ILI9341_YELLOW>>8;
        mt29f2g16abaeawp_data[aa]=((high_byte<<8) | low_byte);
        aa++;
        mt29f2g16abaeawp_words_to_write++; 
    }
    for(aa=513;aa<769;)
    {
        low_byte=ILI9341_PURPLE;
        high_byte=ILI9341_PURPLE>>8;
        mt29f2g16abaeawp_data[aa]=((high_byte<<8) | low_byte);
        aa++;
        mt29f2g16abaeawp_words_to_write++;
        low_byte=ILI9341_YELLOW;
        high_byte=ILI9341_YELLOW>>8;
        mt29f2g16abaeawp_data[aa]=((high_byte<<8) | low_byte);
        aa++;
        mt29f2g16abaeawp_words_to_write++;  
    }
    for(aa=769;aa<1025;)
    {
        low_byte=ILI9341_PURPLE;
        high_byte=ILI9341_PURPLE>>8;
        mt29f2g16abaeawp_data[aa]=((high_byte<<8) | low_byte);
        aa++;
        mt29f2g16abaeawp_words_to_write++;
        low_byte=ILI9341_YELLOW;
        high_byte=ILI9341_YELLOW>>8;
        mt29f2g16abaeawp_data[aa]=((high_byte<<8) | low_byte);
        aa++;
        mt29f2g16abaeawp_words_to_write++;    
    }

    MT29F2G16ABAEAWP_WRITE_DATA();  //One page
    PIC32MZ2048EFM100_delay_mSECONDS(100);
}

    MT29F2G16ABAEAWP_CE=1;  
    
    PIC32MZ2048EFM100_delay_mSECONDS(1);    
    MT29F2G16ABAEAWP_WP=0;  
    PIC32MZ2048EFM100_delay_mSECONDS(1); 
    
    printf("\rWrite done"); 
*/


ILI9341_SPI_SET_FORM_VIEW(ILI9341_form_view_X_Y_EXCHANGE,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_SPI_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_NORMAL,ILI9341_with_EEPROM_24FC1026_dont_save);
ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_BLUE);
/********************W25Q128FV TEST*************************/ 
//W25Q128FV_ERASE_DATA(W25Q128FV_BLOCK_ERASE_64KB_command,0);
//W25Q128FV_ERASE_DATA(W25Q128FV_BLOCK_ERASE_64KB_command,65536);
//W25Q128FV_ERASE_DATA(W25Q128FV_BLOCK_ERASE_64KB_command,131072);
//printf("\rAction done");
//for(i=0;i<10;i++)
//{
//    w25q128fv_data[i]=0xaa;
//}
//W25Q128FV_WRITE_PAGE(65525,10);
//printf("\rAction done");
//W25Q128FV_READ_DATA(65525,12);
//printf("\rAction done");
//W25Q128FV_SAVE_PICTURE(pic_1);
//W25Q128FV_SAVE_PICTURE_FROM_microSD(34,0);
//W25Q128FV_SAVE_PICTURE_FROM_microSD(33,0);
//printf("\rAction done");        
//W25Q128FV_PRINT_TO_TFT(0,0,0,240,320);
//PIC32MZ2048EFM100_SPI_INITIAL(SPI_ID_5,SPI_mode_0,SPI_baud_rate_50MhzMAX);
//W25Q128FV_PRINT_TO_TFT(0,50,50,100,100);
//printf("\rAction done");

//W25Q128FV_SAVE_PICTURE_FROM_microSD(34,0);
//W25Q128FV_SAVE_PICTURE_FROM_microSD(38,65536);
//W25Q128FV_SAVE_PICTURE_FROM_microSD(39,131072);
//W25Q128FV_BOOT_MEMORY();


//W25Q128FV_POWER_DOWN();
//w25q128fv_page_start=50;    w25q128fv_column_start=50;      W25Q128FV_PICTURE_1;    PIC32MZ2048EFM100_delay_SECONDS(3); 
//W25Q128FV_POWER_UP();
//w25q128fv_page_start=100;   w25q128fv_column_start=100;     W25Q128FV_PICTURE_2;    PIC32MZ2048EFM100_delay_SECONDS(3); 



while(1)
{
 
    
w25q128fv_page_start=50;    w25q128fv_column_start=50;      W25Q128FV_PICTURE_1;    PIC32MZ2048EFM100_delay_SECONDS(3);        
w25q128fv_page_start=100;   w25q128fv_column_start=100;     W25Q128FV_PICTURE_2;    PIC32MZ2048EFM100_delay_SECONDS(3);    
w25q128fv_page_start=75;    w25q128fv_column_start=75;      W25Q128FV_PICTURE_3;    PIC32MZ2048EFM100_delay_SECONDS(3);

w25q128fv_page_start=0;     w25q128fv_column_start=0;       W25Q128FV_PICTURE_4;    PIC32MZ2048EFM100_delay_SECONDS(3);
w25q128fv_page_start=0;     w25q128fv_column_start=0;       W25Q128FV_PICTURE_5;    PIC32MZ2048EFM100_delay_SECONDS(3);
w25q128fv_page_start=0;     w25q128fv_column_start=0;       W25Q128FV_PICTURE_6;    PIC32MZ2048EFM100_delay_SECONDS(3);
w25q128fv_page_start=0;     w25q128fv_column_start=0;       W25Q128FV_PICTURE_7;    PIC32MZ2048EFM100_delay_SECONDS(3);
w25q128fv_page_start=0;     w25q128fv_column_start=0;       W25Q128FV_PICTURE_8;    PIC32MZ2048EFM100_delay_SECONDS(3);
w25q128fv_page_start=0;     w25q128fv_column_start=0;       W25Q128FV_PICTURE_9;    PIC32MZ2048EFM100_delay_SECONDS(3);
  

    
    
    /*
PIC32MZ2048EFM100_delay_SECONDS(3);   
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
W25Q128FV_PRINT_TO_TFT();
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
W25Q128FV_PRINT_TO_TFT();
PIC32MZ2048EFM100_delay_SECONDS(3);
     * */   
    
/*    
    ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_BLUE); 
    MT29F2G16ABAEAWP_READ_PICTURE(MT29F2G16ABAEAWP_picture_1,70,90,10,10);
    PIC32MZ2048EFM100_delay_mSECONDS(300);
    MT29F2G16ABAEAWP_READ_PICTURE(MT29F2G16ABAEAWP_picture_1,70,90,32,32);
    PIC32MZ2048EFM100_delay_mSECONDS(300);
    MT29F2G16ABAEAWP_READ_PICTURE(MT29F2G16ABAEAWP_picture_1,70,90,40,40);
    PIC32MZ2048EFM100_delay_mSECONDS(300);
    MT29F2G16ABAEAWP_READ_PICTURE(MT29F2G16ABAEAWP_picture_1,70,90,50,50);
    PIC32MZ2048EFM100_delay_mSECONDS(300);
    MT29F2G16ABAEAWP_READ_PICTURE(MT29F2G16ABAEAWP_picture_1,70,90,100,100);
    PIC32MZ2048EFM100_delay_mSECONDS(300);
    ILI9341_SPI_DRAW_WHOLE_DISPLAY(ILI9341_BLUE); 
    ILI9341_SPI_PRINT_PICTURE_NOT_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_1,100,100,100,100);
    PIC32MZ2048EFM100_delay_SECONDS(3);
*/



    
    
//PIC32MZ2048EFM100_delay_SECONDS(3);
//ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//ILI9341_SPI_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_5);



    //PIC32MZ2048EFM100_delay_SECONDS(3);    
    //SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);
    //PIC32MZ2048EFM100_delay_SECONDS(3);    
    //SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);




    
/********************VIBERATION_MOTOR TEST*************************/ 
//VIBERATION_MOTOR(PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_3);PIC32MZ2048EFM100_delay_SECONDS(1);
//VIBERATION_MOTOR(PIC_VIBERATION_MOTOR_VIBERATION_VOLUME_10);PIC32MZ2048EFM100_delay_SECONDS(1); 
  
    /*
OC1RS = (PR2 + 1) * ((float)0 / 100);PIC32MZ2048EFM100_delay_SECONDS(3); printf("\r0");
OC1RS = (PR2 + 1) * ((float)10 / 100);PIC32MZ2048EFM100_delay_SECONDS(3); printf("\r10");
OC1RS = (PR2 + 1) * ((float)20 / 100);PIC32MZ2048EFM100_delay_SECONDS(3); printf("\r20");
OC1RS = (PR2 + 1) * ((float)30 / 100);PIC32MZ2048EFM100_delay_SECONDS(3); printf("\r30");
OC1RS = (PR2 + 1) * ((float)40 / 100);PIC32MZ2048EFM100_delay_SECONDS(3); printf("\r40");
OC1RS = (PR2 + 1) * ((float)50 / 100);PIC32MZ2048EFM100_delay_SECONDS(3); printf("\r50");
OC1RS = (PR2 + 1) * ((float)60 / 100);PIC32MZ2048EFM100_delay_SECONDS(3); printf("\r60");
OC1RS = (PR2 + 1) * ((float)70 / 100);PIC32MZ2048EFM100_delay_SECONDS(3); printf("\r70");
OC1RS = (PR2 + 1) * ((float)80 / 100);PIC32MZ2048EFM100_delay_SECONDS(3); printf("\r80");
OC1RS = (PR2 + 1) * ((float)90 / 100);PIC32MZ2048EFM100_delay_SECONDS(3); printf("\r90");  
OC1RS = (PR2 + 1) * ((float)100 / 100);PIC32MZ2048EFM100_delay_SECONDS(3);printf("\r100"); 
     */ 
/********************SSD1963 TEST*************************/

//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_1);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(1,0);    
//PIC32MZ2048EFM100_delay_SECONDS(3);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(2,0);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(3,0);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(4,0);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(5,0);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(6,0);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(7,0);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(8,0);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(9,0);
//PIC32MZ2048EFM100_delay_SECONDS(3);
//SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(10,0);
//PIC32MZ2048EFM100_delay_SECONDS(3);

  /*    
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_enter);
PIC32MZ2048EFM100_delay_SECONDS(5);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_exit);
PIC32MZ2048EFM100_delay_SECONDS(5);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_and_SSD1963_enter);
PIC32MZ2048EFM100_delay_SECONDS(5);
SSD1963_POWER_SAVING_MODE(SSD1963_power_saving_DISPLAY_and_SSD1963_exit);
PIC32MZ2048EFM100_delay_SECONDS(5);

SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_CONVERT_BITS,SSD1963_with_EEPROM_24FC1026_dont_save);    
PIC32MZ2048EFM100_delay_SECONDS(3);
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_8_COLORS,SSD1963_with_EEPROM_24FC1026_dont_save);    
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_CONVERT_BITS_and_8_COLORS,SSD1963_with_EEPROM_24FC1026_dont_save);    
PIC32MZ2048EFM100_delay_SECONDS(3); 
SSD1963_SPECIAL_COLOR_EFFECT(SSD1963_special_color_effect_NORMAL,SSD1963_with_EEPROM_24FC1026_dont_save);    
PIC32MZ2048EFM100_delay_SECONDS(3); 
   
SSD1963_SET_FORM_VIEW(SSD1963_form_view_NORMAL,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);

SSD1963_SET_FORM_VIEW(SSD1963_form_view_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);                                                                   

SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);

SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);

SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);

SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);

SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE_X_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);

SSD1963_SET_FORM_VIEW(SSD1963_form_view_X_Y_EXCHANGE_X_Y_MIRROR,SSD1963_with_EEPROM_24FC1026_dont_save);
SSD1963_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);
PIC32MZ2048EFM100_delay_SECONDS(3);
*/
    
    
 /*
    for(aa=0;aa<480;aa++)
    {
    SSD1963_PAGE_ADDRESS_SET(100,102);    //Start pixel
    SSD1963_COLUMN_ADDRESS_SET(aa,aa+2);  //Start pixel
    SSD1963_DCX=0;                                                              //Control pin: command    
    SSD1963_chip_SELECT;  
    PIC32MZ2048EFM100_PMP_WRITE(0x2c);         //Command
    SSD1963_DCX=1;                                                              //Control pin: data 
    PIC32MZ2048EFM100_PMP_WRITE(SSD1963_RED );   //data
    PIC32MZ2048EFM100_PMP_WRITE(SSD1963_RED );   //data
    PIC32MZ2048EFM100_PMP_WRITE(SSD1963_RED );   //data
    PIC32MZ2048EFM100_PMP_WRITE(SSD1963_RED );   //data
    PIC32MZ2048EFM100_PMP_WRITE(SSD1963_RED );   //data
    PIC32MZ2048EFM100_PMP_WRITE(SSD1963_RED );   //data
    PIC32MZ2048EFM100_PMP_WRITE(SSD1963_RED );   //data
    PIC32MZ2048EFM100_PMP_WRITE(SSD1963_RED );   //data
    PIC32MZ2048EFM100_PMP_WRITE(SSD1963_RED );   //data    
    SSD1963_chip_deSELECT;
    
    PIC32MZ2048EFM100_delay_mSECONDS(100);
    printf("\r%d",aa);
    }
    SSD1963_DRAW_WHOLE_DISPLAY(SSD1963_GREEN);
 */   
    
    
    
       /********************ILI9341 PMP TEST*************************/     
/*
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_BLACK);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_NAVY); PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_DARKGREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);        
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_DARKCYAN);PIC32MZ2048EFM100_delay_mSECONDS(i);         
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_MAROON);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_OLIVE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_LIGHTGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);        
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_DARKGREY);PIC32MZ2048EFM100_delay_mSECONDS(i);         
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_BLUE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_GREEN);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_CYAN); PIC32MZ2048EFM100_delay_mSECONDS(i);             
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_RED); PIC32MZ2048EFM100_delay_mSECONDS(i);             
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_MAGENTA);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_YELLOW);PIC32MZ2048EFM100_delay_mSECONDS(i);           
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_WHITE);PIC32MZ2048EFM100_delay_mSECONDS(i);            
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_ORANGE); PIC32MZ2048EFM100_delay_mSECONDS(i);          
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_GREENYELLOW); PIC32MZ2048EFM100_delay_mSECONDS(i);     
ILI9341_PMP_DRAW_WHOLE_DISPLAY(ILI9341_PINK); PIC32MZ2048EFM100_delay_mSECONDS(i);
*/
/*
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_1);  
PIC32MZ2048EFM100_delay_SECONDS(3);    
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_2);  
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_3);  
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_4);  
PIC32MZ2048EFM100_delay_SECONDS(3); 
ILI9341_PMP_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_5);  
PIC32MZ2048EFM100_delay_SECONDS(3); 
*/








    
        /********************XPT2046 TEST*************************/ 
/*
XPT2046_sw_big_1;   if(xpt2046_touch_flag==1){printf("\r1");}   PIC32MZ2048EFM100_delay_mSECONDS(10);                  
XPT2046_sw_big_2;   if(xpt2046_touch_flag==1){printf("\r2");}   PIC32MZ2048EFM100_delay_mSECONDS(10);                
XPT2046_sw_big_3;   if(xpt2046_touch_flag==1){printf("\r3");}   PIC32MZ2048EFM100_delay_mSECONDS(10);              
XPT2046_sw_big_4;   if(xpt2046_touch_flag==1){printf("\r4");}   PIC32MZ2048EFM100_delay_mSECONDS(10);                  
XPT2046_sw_big_5;   if(xpt2046_touch_flag==1){printf("\r5");}   PIC32MZ2048EFM100_delay_mSECONDS(10);                    
XPT2046_sw_lit_1;   if(xpt2046_touch_flag==1){printf("\r6");}   PIC32MZ2048EFM100_delay_mSECONDS(10);                   
XPT2046_sw_lit_2;   if(xpt2046_touch_flag==1){printf("\r7");}   PIC32MZ2048EFM100_delay_mSECONDS(10);                 
XPT2046_sw_lit_3;   if(xpt2046_touch_flag==1){printf("\r8");}   PIC32MZ2048EFM100_delay_mSECONDS(10);                   
XPT2046_sw_lit_4;   if(xpt2046_touch_flag==1){printf("\r9");}   PIC32MZ2048EFM100_delay_mSECONDS(10);  
*/
//XPT2046_READ_POSITION_12bits();     
//printf("\rX= %d   Y=%d",xpt2046_x_data,xpt2046_y_data);
//XPT2046_CONVERT_POSITION_TO_PIXEL_12bits();
//printf("   | pixels: X= %d   Y=%d",xpt2046_x_data,xpt2046_y_data);
//PIC32MZ2048EFM100_delay_mSECONDS(100);

//a=XPT2046_DEFINE_TOUCH_AREA_8bits(10,10,30,60);  
//printf("\ra=%d",a);
//PIC32MZ2048EFM100_delay_mSECONDS(100);
/*    
XPT2046_AREA_whole_tft;
if(xpt2046_touch_flag==1)
{
    printf("\r1");    
}
PIC32MZ2048EFM100_delay_mSECONDS(10);
XPT2046_AREA_sw_1;
if(xpt2046_touch_flag==1)
{
    printf("\r2");    
}
PIC32MZ2048EFM100_delay_mSECONDS(10);
XPT2046_AREA_sw_2;
if(xpt2046_touch_flag==1)
{
    printf("\r3");    
}
PIC32MZ2048EFM100_delay_mSECONDS(10);
XPT2046_AREA_sw_3;
if(xpt2046_touch_flag==1)
{
    printf("\r4");    
}
PIC32MZ2048EFM100_delay_mSECONDS(10);
*/
    
    
    
    
   



 
//P_RF5=!P_RF5;blue
//P_RF4=!P_RF4; green  
//P_RF13=!P_RF13;yellow
//P_RA0=!P_RA0;white
//PIC32MZ2048EFM100_delay_SECONDS(1);



/*   
ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(60);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(61);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(62);
PIC32MZ2048EFM100_delay_SECONDS(3);
ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_INTERNAL_FLASH(pic_tractor);
PIC32MZ2048EFM100_delay_SECONDS(3);
*/    
    
/*    
ILI9341_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_CONVERT_BITS);
PIC32MZ2048EFM100_delay_SECONDS(1);
ILI9341_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_8_COLORS);
PIC32MZ2048EFM100_delay_SECONDS(1);
ILI9341_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_CONVERT_BITS_and_8_COLORS);
PIC32MZ2048EFM100_delay_SECONDS(1);
ILI9341_SPECIAL_COLOR_EFFECT(ILI9341_special_color_effect_NORMAL);
PIC32MZ2048EFM100_delay_SECONDS(1);      
*/    





//ILI9341_PICTURES_SLIDESHOW(ILI9341_picture_from_internal_flash,pic_tractor,0 ,ILI9341_slideshow_direction_up,50);     
//ILI9341_PICTURES_SLIDESHOW(ILI9341_picture_from_microSD       ,0          ,56,ILI9341_slideshow_direction_up,50);     
//ILI9341_PICTURES_SLIDESHOW(ILI9341_picture_from_internal_flash,pic_tractor,0 ,ILI9341_slideshow_direction_down,50);     
//ILI9341_PICTURES_SLIDESHOW(ILI9341_picture_from_microSD       ,0          ,56,ILI9341_slideshow_direction_down,50);     
//PIC32MZ2048EFM100_delay_SECONDS(3); 
//ILI9341_EXIT_PICTURES_SLIDESHOW();
//ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);    
//PIC32MZ2048EFM100_delay_SECONDS(3);

//ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_PURPLE);
//ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_RED);
//ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_GREEN);
//ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_BLUE);
//ILI9341_DRAW_WHOLE_DISPLAY(ILI9341_YELLOW);

//tt=ILI9341_CONVERT_RGB_888_TO_565(0xff0000);
//ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(tt); 
//PIC32MZ2048EFM100_delay_SECONDS(1);
//tt=ILI9341_CONVERT_RGB_888_TO_565(0x00aa00);
//ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(tt); 
//PIC32MZ2048EFM100_delay_SECONDS(1);

    //ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_PURPLE);PIC32MZ2048EFM100_delay_SECONDS(1);
    //ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_PINK);PIC32MZ2048EFM100_delay_SECONDS(1);       
    
    
        /********************DELAYS 32bit TIMERS*************************/
    //PIC32MZ2048EFM100_delay_mSECONDS(100);
    //CPU_error_red_LED=1;
    //PIC32MZ2048EFM100_delay_mSECONDS(100);
    //CPU_error_red_LED=0;  
    
    //if(RTCC_SW_WATCH_SET==1)
    //{
    //    CPU_standby_green_LED=1;
    //    PIC32MZ2048EFM100_DELAY_USING_32BIT_TIMER(DELAY_TIMER32bit_TIMERS_4_5,DELAY_TIMER32bit_INT_ENABLE,DELAY_TIMER32bit_SECONDS,1);        
    //}
    //if(RTCC_SW_ALARM_SET==1)
    //{
    //    PIC32MZ2048EFM100_DELAY_USING_32BIT_TIMER(DELAY_TIMER32bit_TIMERS_6_7,DELAY_TIMER32bit_INT_ENABLE,DELAY_TIMER32bit_SECONDS,5);        
    //}
    //if(RTCC_SW_UP==1)
    //{
    //    PIC32MZ2048EFM100_DELAY_USING_32BIT_TIMER(DELAY_TIMER32bit_TIMERS_8_9,DELAY_TIMER32bit_INT_ENABLE,DELAY_TIMER32bit_SECONDS,10);        
    //}     
    
        /********************PWM 1  - TFT BACKLIGHT*************************/
/*
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(0);printf("\r0");
    PIC32MZ2048EFM100_delay_SECONDS(1);
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(10);printf("\r10");
    PIC32MZ2048EFM100_delay_SECONDS(1);
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(20);printf("\r20");
    PIC32MZ2048EFM100_delay_SECONDS(1);
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(30);printf("\r30");
    PIC32MZ2048EFM100_delay_SECONDS(1);
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(40);printf("\r40");
    PIC32MZ2048EFM100_delay_SECONDS(1);
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(50);printf("\r50");
    PIC32MZ2048EFM100_delay_SECONDS(1);
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(60);printf("\r60");
    PIC32MZ2048EFM100_delay_SECONDS(1);
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(70);printf("\r70");
    PIC32MZ2048EFM100_delay_SECONDS(1); 
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(80);printf("\r80");
    PIC32MZ2048EFM100_delay_SECONDS(1);
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(90);printf("\r90");
    PIC32MZ2048EFM100_delay_SECONDS(1);
    PIC32MZ2048EFM100_PWM_1_SET_DUTY_CYCLE(100);printf("\r100");
    PIC32MZ2048EFM100_delay_SECONDS(1);
*/
        
        /********************MPU9250*************************/        
        //MPU9250_SENSOR_READ_TEMPRATURE();
        //printf("\rmpu9250_temprature= %4.2f",mpu9250_temprature);
        //MPU9250_SENSOR_READ_9_AXIS();
        //MPU9250_SENSOR_READ_GYROSCOPE_MOVEMENTS(MPU9250_GYROSCOPE_MODE_high_sensitivity);
            
        //PIC32MZ2048EFM100_delay_mSECONDS(100);
     
        /********************YX5300 MP3 MODULE*************************/        
        //YX5300_MP3_MODULE_ACTIONS();
        
        
        /********************IR RECEIVER*************************/
        //a=IR_RECEIVER_READ_KEY(IR_RECEIVER_mode_READ_KEY);   
        //a=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
        //IR_RECEIVER_FIND_PROTOCOL_KIND();
        /*
        switch(a)
        {
            case 0:printf("0");break; 
            case 1:printf("1");break;
            case 2:printf("2");break; 
            case 3:printf("3");break;
            case 4:printf("4");break; 
            case 5:printf("5");break;        
            case 6:printf("6");break; 
            case 7:printf("7");break;
            case 8:printf("8");break; 
            case 9:printf("9");break;
        }
        */
        
        //PIC32MZ2048EFM100_delay_SECONDS(1);
        //DS18B20_READ_SENSOR();                          //PIC32MZ2048EFM100_delay_SECONDS(3);
        //DS18B20_CHECK_IF_ALARM_ACTIVATED();
    
    
    
        //TEMPRATURE_SENSOR_direction_output_PIN;
        //TEMPRATURE_SENSOR_read_PIN=0;
        //PIC32MZ2048EFM100_delay_uSECONDS(6);
        //TEMPRATURE_SENSOR_read_PIN=1;
        //PIC32MZ2048EFM100_delay_uSECONDS(4);
        
        /***************************AM2302 TEST********************************/        
        //AM2302_SENSOR;
        //PIC32MZ2048EFM100_delay_SECONDS(2);
        //AM2302_READ_SENSOR();
        
        /***************************DS18B20 TEST********************************/        
        //DS18B20_SENSOR;
        //PIC32MZ2048EFM100_delay_mSECONDS(10);
        //DS18B20_READ_SENSOR();        
        //a=DS18B20_CHECK_IF_ALARM_ACTIVATED();
        //printf("\ra=%d",a);
        
        /***************************GP2Y0A02YK0F + RPR220 TEST********************************/         
        //GP2Y0A02YK0F_SENSOR;
        //GP2Y0A02YK0F_READ_SENSOR(GP2Y0A02YK0F_read_in_cm);
        //PIC32MZ2048EFM100_delay_mSECONDS(100);
        
        //RPR220_SENSOR;
        //i=RPR220_READ_SENSOR();
        //printf("\ri=%d",i);
        //PIC32MZ2048EFM100_delay_mSECONDS(100);
        
        /***************************5V RELAY TEST********************************/
        //GP2Y0A02YK0F_SENSOR;
        //PIC32MZ2048EFM100_delay_SECONDS(1);
        //RPR220_SENSOR;
        //PIC32MZ2048EFM100_delay_SECONDS(1);
        
        //AM2302_SENSOR;
        //PIC32MZ2048EFM100_delay_SECONDS(1);
        //DS18B20_SENSOR;
        //PIC32MZ2048EFM100_delay_SECONDS(1);        
        
        
        
        //PIC32MZ2048EFM100_RTCC_PRINT_DATA();
        //RTCCMCP7940N_CHECK_IF_RUNNING();
    /*
        PIC32MZ2048EFM100_delay_mSECONDS(100);
        temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_HOURS);
        temp=temp & 0b00110000;
        temp=temp>>4;
        temp=temp + 0x30;//'+30h' to convert from BCD to ascii
        printf("\rTIME=%c",temp);
        PIC32MZ2048EFM100_delay_mSECONDS(100);
        temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_HOURS);
        temp=temp & 0b00001111;
        temp=temp + 0x30;//'+30h' to convert from BCD to ascii
        printf("%c :",temp);
        PIC32MZ2048EFM100_delay_mSECONDS(100);
        temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_MINUTES);
        temp=temp & 0b01110000;
        temp=temp>>4;
        temp=temp + 0x30;//'+30h' to convert from BCD to ascii
        printf(" %c",temp);
        PIC32MZ2048EFM100_delay_mSECONDS(100);
        temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_MINUTES);
        temp=temp & 0b00001111;
        temp=temp + 0x30;//'+30h' to convert from BCD to ascii
        printf("%c :",temp);
        PIC32MZ2048EFM100_delay_mSECONDS(100);
        temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_SECONDS);
        temp=temp & 0b01110000;
        temp=temp>>4;
        temp=temp + 0x30;//'+30h' to convert from BCD to ascii
        printf("% c",temp);
        PIC32MZ2048EFM100_delay_mSECONDS(100);
        temp=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_SECONDS);
        temp=temp & 0b00001111;
        temp=temp + 0x30;//'+30h' to convert from BCD to ascii
        printf("%c",temp);
    */    
        //a=RTCCMCP7940N_READ_BYTE(RTCC_MCP7940N_address_WATCH_SECONDS);
        //printf("\rSECONDS: %x",a);
        //PIC32MZ2048EFM100_delay_mSECONDS(100);
        
        /*microSD update*/
        //microSD_CHECK_IF_INSERTED();
        //PIC32MZ2048EFM100_delay_mSECONDS(100);
        /***************************RTCC TEST********************************/        
        //PIC32MZ2048EFM100_RTCC_PRINT_DATA();
        //PIC32MZ2048EFM100_RTCC_SETTING();//Set the watch/alarm
        //PIC32MZ2048EFM100_delay_mSECONDS(200);
        /******************COUNTER UP + COUNTER DOWN TEST******************************/
        //if(RTCC_SW_UP==1)
        //{
        //    PIC32MZ2048EFM100_COUNTER_APPLICATION(COUNTER_USER_SETS,COUNTER_MODE_UP,0,0,0);           
        //}
        //if(RTCC_SW_DOWN==1)
        //{
        //    PIC32MZ2048EFM100_COUNTER_APPLICATION(COUNTER_USER_SETS,COUNTER_MODE_DOWN,0,0,0);
        //    //PIC32MZ2048EFM100_COUNTER_APPLICATION(COUNTER_SOFTWARE_SETS,COUNTER_MODE_DOWN,0,1,0);             
        //}
        /***************************POWER MODES TEST********************************/         
        //if(P_RC4==1)
        //{
        //    PIC32MZ2048EFM100_POWER_MODE_SET(POWER_MODE_IDLE);
        //}
        /*****************74922 KEYBOARD 4_4 TEST********************/        
        //LCD1602_CLEAR();
        //LCD1602_SET_CURSOR(1,0);
        //i=PIC32MZ2048EFM100_KEYBOARD_74922_GET_KEY();
        //LCD1602_WRITE_16_BIT_NUMBER(i);
        //PIC32MZ2048EFM100_delay_SECONDS(3);
        /***************************ADC TEST********************************/ 
        //normal (AN2)
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN2,adc_dont_check,adc_dont_check);
        //LCD1602_SET_CURSOR(1,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC
        //PIC32MZ2048EFM100_delay_mSECONDS(300);
        
        //digital filter (AN2)
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN2,ADCHS_DIGITAL_FILTER_1,adc_dont_check);
        //LCD1602_SET_CURSOR(1,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC
        //PIC32MZ2048EFM100_delay_mSECONDS(300);

        //digital comparator (AN2)
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN2,adc_dont_check,ADCHS_DIGITAL_COMPARATOR_1);
        //LCD1602_SET_CURSOR(1,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC
        //LCD1602_SET_CURSOR(2,0);
        //LCD1602_WRITE_16_BIT_NUMBER(adc_value); //Write the number from ADC        
        //PIC32MZ2048EFM100_delay_mSECONDS(300);
        
        //digital filter + digital comparator (AN2)
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN2,ADCHS_DIGITAL_FILTER_1,ADCHS_DIGITAL_COMPARATOR_1);
        //LCD1602_SET_CURSOR(1,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC
        //LCD1602_SET_CURSOR(2,0);
        //LCD1602_WRITE_16_BIT_NUMBER(adc_value); //Write the number from ADC        
        //PIC32MZ2048EFM100_delay_mSECONDS(300); 
        
        //turbo mode (AN2 master AN3 slave))
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN2,adc_dont_check,adc_dont_check);
        //LCD1602_SET_CURSOR(1,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC    
        //PIC32MZ2048EFM100_delay_mSECONDS(300);        
        
        //////////////////////////////////////////////////////
        
        //normal (AN46)
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN1,adc_dont_check,adc_dont_check);
        //LCD1602_SET_CURSOR(1,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC
        //PIC32MZ2048EFM100_delay_mSECONDS(300);
        
        //////////////////////////////////////////////////////
                
        //normal (AN6+AN29)
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN6,adc_dont_check,adc_dont_check);
        //LCD1602_SET_CURSOR(1,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN29,adc_dont_check,adc_dont_check);
        //LCD1602_SET_CURSOR(2,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC
        //PIC32MZ2048EFM100_delay_mSECONDS(300);

        //digital filter (AN6+AN29)
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN6,ADCHS_DIGITAL_FILTER_1,adc_dont_check);
        //LCD1602_SET_CURSOR(1,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN29,adc_dont_check,adc_dont_check);
        //LCD1602_SET_CURSOR(2,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC
        //PIC32MZ2048EFM100_delay_mSECONDS(300);

        //digital comparator (AN6+AN29)
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN6,adc_dont_check,ADCHS_DIGITAL_COMPARATOR_1);
        //LCD1602_SET_CURSOR(1,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC
        //LCD1602_SET_CURSOR(1,7);        
        //LCD1602_WRITE_16_BIT_NUMBER(adc_value);
        //i=PIC32MZ2048EFM100_ADC_READ_VALUE(ADCHS_AN29,adc_dont_check,ADCHS_DIGITAL_COMPARATOR_2);
        //LCD1602_SET_CURSOR(2,0);
        //LCD1602_WRITE_16_BIT_NUMBER(i); //Write the number from ADC
        //LCD1602_SET_CURSOR(2,7);        
        //LCD1602_WRITE_16_BIT_NUMBER(adc_value);        
        //PIC32MZ2048EFM100_delay_mSECONDS(300);
        
        //digital filter + digital comparator (AN6+AN29)-not working!
        
        //cvd mode (AN6,AN29,AN30))
        //i=PIC32MZ2048EFM100_ADC_check_CVD_pins();
        //switch(i)
        //{
        //    case 6:
        //        LCD1602_SET_CURSOR(1,0);
        //        LCD1602_WRITE_STRING("LEFT pressed");
        //        i=PLIB_ADCHS_CVDResultGet(ADCHS_ID_0);
        //        LCD1602_SET_CURSOR(2,0);                
        //        LCD1602_WRITE_16_BIT_NUMBER(i);            
        //        break;
        //    case 29:                
        //        LCD1602_SET_CURSOR(1,0);
        //        LCD1602_WRITE_STRING("MIDDLE pressed");            
        //        i=PLIB_ADCHS_CVDResultGet(ADCHS_ID_0);
        //        LCD1602_SET_CURSOR(2,0);
        //        LCD1602_WRITE_16_BIT_NUMBER(i);
        //        break;
        //   case 30:                
        //        LCD1602_SET_CURSOR(1,0);
        //        LCD1602_WRITE_STRING("RIGHT pressed");            
        //        i=PLIB_ADCHS_CVDResultGet(ADCHS_ID_0);
        //        LCD1602_SET_CURSOR(2,0);            
        //        LCD1602_WRITE_16_BIT_NUMBER(i);            
        //        break;
        //   default:LCD1602_CLEAR();
        //}
        /******************UART TEST******************************/
        //PIC32MZ2048EFM100_UART_WRITE_BYTE(USART_ID_2,'A');PIC32MZ2048EFM100_delay_SECONDS(1);
        
        //PIC32MZ2048EFM100_UART_WRITE_TEXT(USART_ID_2,"\rInsert char");        
        //a=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
        //printf("\ryou wrote: %c",a);

        //PIC32MZ2048EFM100_UART_READ_TEXT(USART_ID_2,20);
        //printf("\rComplete!");
        //printf("\rINSERTED: %s",uart_data);
        /******************MCP23S17 TEST******************************/
        //MCP23S17_WRITE_PORT_A_LOW_BITS(MCP23S17_PORT_no_1,0x01);
        //PIC32MZ2048EFM100_delay_mSECONDS(100); 
        //MCP23S17_WRITE_PORT_A_LOW_BITS(MCP23S17_PORT_no_1,0x02);        
        //PIC32MZ2048EFM100_delay_mSECONDS(100);
        //MCP23S17_WRITE_PORT_A_LOW_BITS(MCP23S17_PORT_no_1,0x04);
        //PIC32MZ2048EFM100_delay_mSECONDS(100); 
        //MCP23S17_WRITE_PORT_A_LOW_BITS(MCP23S17_PORT_no_1,0x08);        
        //PIC32MZ2048EFM100_delay_mSECONDS(100); 
        //i=MCP23S17_READ_PORT_B_FULL(MCP23S17_PORT_no_1);
        //printf("\rPUSHED: %d",i);
        /******************MCP4922 TEST******************************/
        //for(i=0;i<4096;i++)
        //{         
        //   MCP4922_WRITE_VALUE(MCP4922_DAC_A,i);
        //   PIC32MZ2048EFM100_delay_mSECONDS(1);
        //}
        
    }
}

