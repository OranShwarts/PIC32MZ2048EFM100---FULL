//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                       PIC32MZ2048EFM100   -   INFRARED COMMUNICATION                                     //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * IR RECEIVER:     TSOP4838
 * IR PROTOCOLS:    NEC, SAMSUNG, SIRC, SHARP, JAPANESE, RCA, JVC.           
*/
#include <string.h>
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define IR_RECEIVER_read_PIN            P_RB11   //Choose here the pin used to read the data from the IR receiver 
////////////////////////////////////////////////
/*
 * Protocols: NEC
 * For 24FC1026 EEPROM - addresses to save the keys:
 * 
 * key:            address in the EEPROM 24FC1026:            
 * key_0           0
 * key_1           1
 * key_2           2
 * key_3           3
 * key_4           4
 * key_5           5
 * key_6           6
 * key_7           7
 * key_8           8
 * key_9           9
 * key_asterisk    10  //*
 * key_hash_mark   11  //#
 * key_up          12
 * key_down        13
 * key_right       14
 * key_left        15
 * key_ok          16
 * key_volume_up   17
 * key_volume_down 18
 * key_mute        19
 * key_play/pause  20
 * key_stop        21
 * key_next        22
 * key_previous    23
 * key_bass_up     24
 * key_bass_down   25
 * key_manu        26
 * key_return      27
 */
////////////////////////////////////////////////
unsigned char ir_receiver_protocol_SAMSUMG_keys[28]={
//key:                      output from 'IR_RECEIVER_READ_KEY()':     
0xee,   //key_0             -0                          
0xfb,   //key_1             -1          
0xfa,   //key_2             -2
0xf9,   //key_3             -3
0xf7,   //key_4             -4
0xf6,   //key_5             -5
0xf5,   //key_6             -6
0xf3,   //key_7             -7
0xf2,   //key_8             -8
0xf1,   //key_9             -9
0x9f,   //key_up            -10
0x9e,   //key_down          -11
0x9d,   //key_right         -12
0x9a,   //key_left          -13
0x97,   //key_ok            -14
0xf8,   //key_volume_up     -15
0xf4,   //key_volume_down   -16
0xf0,   //key_mute          -17
0xb8,   //key_play          -18
0xb5,   //key_pause         -19
0xb9,   //key_stop          -20
0xb7,   //key_next          -21
0xba,   //key_previous      -22
0xed,   //key_channel_up    -23    
0xef,   //key_channel_down  -24  
0xe5,   //key_manu          -25
0xd2,   //key_return        -26
'\0'};
////////////////////////////////////////////////
unsigned char ir_receiver_protocol_SIRC_keys[28]={
//key:                      output from 'IR_RECEIVER_READ_KEY()':     
0x09,   //key_0             -0                          
0x00,   //key_1             -1          
0x01,   //key_2             -2
0x02,   //key_3             -3
0x03,   //key_4             -4
0x04,   //key_5             -5
0x05,   //key_6             -6
0x06,   //key_7             -7
0x07,   //key_8             -8
0x08,   //key_9             -9
0x74,   //key_up            -10
0x75,   //key_down          -11
0x33,   //key_right         -12
0x34,   //key_left          -13
0x65,   //key_ok            -14
0x12,   //key_volume_up     -15
0x13,   //key_volume_down   -16
0x14,   //key_mute          -17
0x1a,   //key_play          -18
0x19,   //key_pause         -19
0x18,   //key_stop          -20
0x15,   //key_next          -21
0x3c,   //key_previous      -22
0x10,   //key_channel_up    -23    
0x11,   //key_channel_down  -24  
0x60,   //key_manu          -25
0x63,   //key_return        -26
'\0'};
////////////////////////////////////////////////
unsigned char ir_receiver_protocol_SHARP_keys[23]={
//key:                      output from 'IR_RECEIVER_READ_KEY()':     
0x0a,   //key_0             -0                          
0x01,   //key_1             -1          
0x02,   //key_2             -2
0x03,   //key_3             -3
0x04,   //key_4             -4
0x05,   //key_5             -5
0x06,   //key_6             -6
0x07,   //key_7             -7
0x08,   //key_8             -8
0x09,   //key_9             -9
0x57,   //key_up            -10
0x20,   //key_down          -11
0xd8,   //key_right         -12
0xd7,   //key_left          -13
0x52,   //key_ok            -14
0x14,   //key_volume_up     -15
0x15,   //key_volume_down   -16
0x17,   //key_mute          -17
0x11,   //key_channel_up    -18    
0x12,   //key_channel_down  -19  
0xc6,   //key_manu          -20
0xf5,   //key_return        -21
'\0'};
////////////////////////////////////////////////
unsigned char ir_receiver_protocol_JAPANESE_keys[26]={
//key:                      output from 'IR_RECEIVER_READ_KEY()':     
0x19,   //key_0             -0                          
0x10,   //key_1             -1          
0x11,   //key_2             -2
0x12,   //key_3             -3
0x13,   //key_4             -4
0x14,   //key_5             -5
0x15,   //key_6             -6
0x16,   //key_7             -7
0x17,   //key_8             -8
0x18,   //key_9             -9
0x4a,   //key_up            -10
0x4b,   //key_down          -11
0x4f,   //key_right         -12
0x4e,   //key_left          -13
0x49,   //key_ok            -14
0x20,   //key_volume_up     -15
0x21,   //key_volume_down   -16
0x32,   //key_mute          -17
0x0a,   //key_play          -18
0x06,   //key_pause         -19
0x00,   //key_stop          -20
0x34,   //key_channel_up    -21    
0x35,   //key_channel_down  -22  
0x52,   //key_manu          -23
0xd3,   //key_return        -24
'\0'};
////////////////////////////////////////////////
unsigned char ir_receiver_protocol_RCA_keys[27]={
//key:                      output from 'IR_RECEIVER_READ_KEY()':     
0x30,   //key_0             -0                          
0x31,   //key_1             -1          
0x32,   //key_2             -2
0x33,   //key_3             -3
0x34,   //key_4             -4
0x35,   //key_5             -5
0x36,   //key_6             -6
0x37,   //key_7             -7
0x38,   //key_8             -8
0x39,   //key_9             -9
0x59,   //key_up            -10
0x58,   //key_down          -11
0x57,   //key_right         -12
0x56,   //key_left          -13
0xf4,   //key_ok            -14
0x2f,   //key_volume_up     -15
0x2e,   //key_volume_down   -16
0x3f,   //key_mute          -17
0x15,   //key_play/pause    -18
0x1f,   //key_stop          -19
0x53,   //key_next          -20
0xba,   //key_previous      -21
0x2d,   //key_channel_up    -22    
0x2c,   //key_channel_down  -23  
0x08,   //key_manu          -24
0x06,   //key_return        -25
'\0'};
////////////////////////////////////////////////
unsigned char ir_receiver_protocol_JVC_keys[27]={
//key:                      output from 'IR_RECEIVER_READ_KEY()':     
0x20,   //key_0             -0                          
0x21,   //key_1             -1          
0x22,   //key_2             -2
0x23,   //key_3             -3
0x24,   //key_4             -4
0x25,   //key_5             -5
0x26,   //key_6             -6
0x27,   //key_7             -7
0x28,   //key_8             -8
0x29,   //key_9             -9
0x7c,   //key_up            -10
0x7b,   //key_down          -11
0x5a,   //key_right         -12
0x5b,   //key_left          -13
0x0a,   //key_ok            -14
0x1e,   //key_volume_up     -15
0x1f,   //key_volume_down   -16
0x1c,   //key_mute          -17
0x8c,   //key_play          -18
0x8d,   //key_pause         -19
0x8b,   //key_stop          -20
0x48,   //key_next          -21
0x9a,   //key_previous      -22
0x19,   //key_channel_up    -23    
0x18,   //key_channel_down  -24  
0x7a,   //key_manu          -25
'\0'};
////////////////////////////////////////////////
//When receive the key from the function 'IR_RECEIVER_READ_KEY()', compare the value to this:
#define IR_RECEIVER_key_0               0
#define IR_RECEIVER_key_1               1
#define IR_RECEIVER_key_2               2
#define IR_RECEIVER_key_3               3
#define IR_RECEIVER_key_4               4
#define IR_RECEIVER_key_5               5
#define IR_RECEIVER_key_6               6
#define IR_RECEIVER_key_7               7
#define IR_RECEIVER_key_8               8
#define IR_RECEIVER_key_9               9
#define IR_RECEIVER_key_up              10
#define IR_RECEIVER_key_down            11
#define IR_RECEIVER_key_right           12
#define IR_RECEIVER_key_left            13
#define IR_RECEIVER_key_ok              14
#define IR_RECEIVER_key_volume_up       15
#define IR_RECEIVER_key_volume_down     16
#define IR_RECEIVER_key_mute            17
#define IR_RECEIVER_key_play            18
#define IR_RECEIVER_key_pause           19
#define IR_RECEIVER_key_stop            20
#define IR_RECEIVER_key_next            21
#define IR_RECEIVER_key_previous        22
#define IR_RECEIVER_key_channel_up      23
#define IR_RECEIVER_key_channel_down    24
#define IR_RECEIVER_key_manu            25
#define IR_RECEIVER_key_return          26
////////////////////////////////////////////////
//When using the UNIVERSAL REMOTE CONTROL 'EZ-95LC1009', press 'S'+key  toghether, 
//untill the led is turn on, to select the protocol:
#define IR_RECEIVER_unknown_protocol        0
#define IR_RECEIVER_protocol_NEC            1   //Key: 5,7,8,9
#define IR_RECEIVER_protocol_SAMSUNG        2   //Key: 1
#define IR_RECEIVER_protocol_SIRC           3   //Key: 3
#define IR_RECEIVER_protocol_SHARP          4   //Key: 4
#define IR_RECEIVER_protocol_JAPANESE       5   //Key: 6
#define IR_RECEIVER_protocol_RCA            6   //Key: 0
#define IR_RECEIVER_protocol_JVC            7   //Key: two arrows (other)
////////////////////////////////////////////////
#define IR_RECEIVER_mode_READ_KEY           1
#define IR_RECEIVER_mode_SAVE_KEY           2
////////////////////////////////////////////////
unsigned char ir_receiver_protocol_kind=IR_RECEIVER_unknown_protocol;   //The default value
unsigned char ir_receiver_key=0;    //The command, not the key itself
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void IR_RECEIVER_FIND_PROTOCOL_KIND(void); 
void IR_RECEIVER_UPLOAD_PROTOCOL_KIND_to_PIC32(void); 
unsigned char IR_RECEIVER_READ_KEY(unsigned char mode);   
void IR_RECEIVER_SAVE_KEYS_IN_EEPROM(void); 
unsigned char IR_RECEIVER_SEARCH_KEY_IN_EEPROM(void);
/////////////////////////
unsigned int IR_RECEIVER_TIME_OF_PULSE(unsigned char voltage_now,unsigned int time_limit_in_usec);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void IR_RECEIVER_FIND_PROTOCOL_KIND(void)
{
    unsigned int start_time,pause_time;
    
    printf("\rPress any key on the remote control"); 
    /*
     * protocol:    start pulse time (usec)     pause time (usec)     
     * NEC          9000                        4500 
     * SAMSUNG      4500                        4500      
     * SIRC         2400                        600         
     * SHARP        no start pulse (320)        no pause (680 '0' / 1680 '1')      
     * JAPANESE     3380                        1690
     * RCA          4000                        4000      
     * JVC          8400                        4200       
     */
    while(IR_RECEIVER_read_PIN==1); //Wait for the start of Start pulse
    start_time=IR_RECEIVER_TIME_OF_PULSE(0,10000);  //Measure the length of the start pulse
    pause_time=IR_RECEIVER_TIME_OF_PULSE(1,10000);  //Measure the length of the pause after the start pulse    
    printf("\rstart_time=%d   pause_time=%d",start_time,pause_time);

    /*SHARP PROTOCOL*/
    if(start_time<500)  //There isn't any start pulse, it's the first bit of the address
    {
        ir_receiver_protocol_kind=IR_RECEIVER_protocol_SHARP;
        printf("\rThe remote control uses SHARP protocol");
    }
    else
    {
        /*SIRC PROTOCOL*/
        if(start_time>2000 && start_time<2800)
        {
            ir_receiver_protocol_kind=IR_RECEIVER_protocol_SIRC;
            printf("\rThe remote control uses SIRC protocol");        
        } 
        else
        {
            /*JAPANESE PROTOCOL*/
            if(start_time>3000 && start_time<3700)
            {
                ir_receiver_protocol_kind=IR_RECEIVER_protocol_JAPANESE;
                printf("\rThe remote control uses JAPANESE protocol");        
            }
            else
            {
                /*RCA PROTOCOL*/
                if(start_time>3800 && start_time<4200)
                {
                    ir_receiver_protocol_kind=IR_RECEIVER_protocol_RCA;
                    printf("\rThe remote control uses RCA protocol");        
                }
                else
                {
                    /*SAMSUNG PROTOCOL*/
                    if(start_time>4300 && start_time<5000)
                    {
                        ir_receiver_protocol_kind=IR_RECEIVER_protocol_SAMSUNG;
                        printf("\rThe remote control uses SAMSUNG protocol");        
                    } 
                    else
                    {
                        /*JVC PROTOCOL*/
                        if(start_time>8000 && start_time<8700)
                        {
                            ir_receiver_protocol_kind=IR_RECEIVER_protocol_JVC;
                            printf("\rThe remote control uses JVC protocol");        
                        } 
                        else
                        {
                            /*NEC PROTOCOL*/
                            if(start_time>8800 && start_time<9300)
                            {
                                ir_receiver_protocol_kind=IR_RECEIVER_protocol_NEC;
                                printf("\rThe remote control uses NEC protocol");        
                            }
                            else
                            {
                                /*UNKNOWN PROTOCOL - sign, and doesn't react to keys untill call this function again!!!*/
                                ir_receiver_protocol_kind=IR_RECEIVER_unknown_protocol;
                                printf("\rThe remote control uses unknown_protocol");                                       
                            }
                        }
                    }
                }
            }
        }
    }
    
    /*Save the kind on the EEPROM 24FC1026*/
    EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_IR_RECEIVER_protocol_kind,ir_receiver_protocol_kind); 
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void IR_RECEIVER_UPLOAD_PROTOCOL_KIND_to_PIC32(void)
{
    ir_receiver_protocol_kind=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,EEPROM_24FC1026_with_IR_RECEIVER_protocol_kind);

    switch(ir_receiver_protocol_kind)
    {
        case IR_RECEIVER_unknown_protocol:  printf("\rThe remote control uses unknown protocol");   break;    
        case IR_RECEIVER_protocol_NEC:      printf("\rThe remote control uses NEC protocol");       break;
        case IR_RECEIVER_protocol_SAMSUNG:  printf("\rThe remote control uses SAMSUNG protocol");   break;    
        case IR_RECEIVER_protocol_SIRC:     printf("\rThe remote control uses SIRC protocol");      break;
        case IR_RECEIVER_protocol_SHARP:    printf("\rThe remote control uses SHARP protocol");     break; 
        case IR_RECEIVER_protocol_JAPANESE: printf("\rThe remote control uses JAPANESE protocol");  break;      
        case IR_RECEIVER_protocol_RCA:      printf("\rThe remote control uses RCA protocol");       break;
        case IR_RECEIVER_protocol_JVC:      printf("\rThe remote control uses JVC protocol");       break;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char IR_RECEIVER_READ_KEY(unsigned char mode)
{
    unsigned char place,key=0xff;
    unsigned int start_time,pause_time,ir_receiver_data[50];

    ir_receiver_key=0;  //Reset
    
    switch(ir_receiver_protocol_kind)
    {
        case IR_RECEIVER_protocol_NEC:
            /*Read the command (key)*/
            start_time=IR_RECEIVER_TIME_OF_PULSE(1,100);
            if(start_time<100)
            {
                start_time=IR_RECEIVER_TIME_OF_PULSE(0,10000);  //Start pulse - 9ms
                pause_time=IR_RECEIVER_TIME_OF_PULSE(1,5000);  //Pause between Start pulse and data - 4.5ms
                if(start_time<10000 && pause_time>3000) //Not repeated code
                {
                    for(place=0;place<32;place++)   //Read the 32 bits
                    {
                        while(IR_RECEIVER_read_PIN==0);
                        ir_receiver_data[place]=IR_RECEIVER_TIME_OF_PULSE(1,1800);  //'0'=560usec, '1'=1670usec
                    }
              
                    for(place=23;place>15;place--)  //Convert the 8 bytes to one byte command      
                    {
                        ir_receiver_key=ir_receiver_key << 1;
                        if(ir_receiver_data[place]>1500 && ir_receiver_data[place]<1800)    //'1'
                        {
                            ir_receiver_key++;
                        }
                    }

                    /*Find the key pressed with the 24FC1026 EEPROM*/
                    if(mode==IR_RECEIVER_mode_READ_KEY)
                    {   
                        key=IR_RECEIVER_SEARCH_KEY_IN_EEPROM();
                    }

                    //printf("\rir_receiver_key=%x   key=%d",ir_receiver_key,key);
                    
                    PIC32MZ2048EFM100_delay_mSECONDS(100);
                }
            }
            break;
            ////////////////////////////////////////////////////////////////
        case IR_RECEIVER_protocol_SAMSUNG:
            /*Read the command (key)*/
            start_time=IR_RECEIVER_TIME_OF_PULSE(1,100);
            if(start_time<100)
            {
                start_time=IR_RECEIVER_TIME_OF_PULSE(0,5000);  //Start pulse - 4.5ms
                pause_time=IR_RECEIVER_TIME_OF_PULSE(1,5000);  //Pause between Start pulse and data - 4.5ms
                if(start_time<5000 && pause_time<5000) 
                {
                    for(place=0;place<32;place++)   //Read the 32 bits
                    {
                        while(IR_RECEIVER_read_PIN==0);
                        ir_receiver_data[place]=IR_RECEIVER_TIME_OF_PULSE(1,1800);  //'0'=560usec, '1'=1690usec
                    }
              
                    for(place=31;place>23;place--)  //Convert the 8 bytes to one byte command      
                    {
                        ir_receiver_key=ir_receiver_key << 1;
                        if(ir_receiver_data[place]>1500 && ir_receiver_data[place]<1800)    //'1'
                        {
                            ir_receiver_key++;
                        }
                    }

                    /*Find the key pressed*/  
                    key=memchr(ir_receiver_protocol_SAMSUMG_keys,ir_receiver_key,27);
                    key=key-104;    //The value 104 change if the key list change (find with 'key 0')
                    //printf("\rir_receiver_key=%x   key=%d",ir_receiver_key,key);
                }                
            }            
            break;
            ////////////////////////////////////////////////////////////////                
        case IR_RECEIVER_protocol_SIRC:
            ir_receiver_data[0]=0x00;
            /*Read the command (key)*/
            start_time=IR_RECEIVER_TIME_OF_PULSE(1,100);
            if(start_time<100)
            {
                start_time=IR_RECEIVER_TIME_OF_PULSE(0,3000);  //Start pulse - 2.4ms
                pause_time=IR_RECEIVER_TIME_OF_PULSE(1,1000);  //Pause between Start pulse and data - 0.6ms
                if(start_time<3000 && pause_time<1000) 
                {
                    for(place=1;place<13;place++)   //Read the first 7 bits (for SIRC 12bits/15bits/20bits)
                    {
                        ir_receiver_data[place]=IR_RECEIVER_TIME_OF_PULSE(0,1500);  //'0'=600usec, '1'=1200usec                        
                        while(IR_RECEIVER_read_PIN==1);    
                    }

                    for(place=7;place>0;place--)  //Convert the 7 bytes to one byte command      
                    {
                        //printf("\r%d",ir_receiver_data[place]);
                        ir_receiver_key=ir_receiver_key << 1;
                        if(ir_receiver_data[place]>1000 && ir_receiver_data[place]<1500)    //'1'
                        {
                            ir_receiver_key++;
                        }
                    }

                    /*Find the key pressed*/  
                    key=memchr(ir_receiver_protocol_SIRC_keys,ir_receiver_key,27);
                    key=key-132;    //The value 132 change if the key list change (find with 'key 0')                   
                    //printf("\rir_receiver_key=%x   key=%d",ir_receiver_key,key);
                    
                    PIC32MZ2048EFM100_delay_mSECONDS(200);                    
                }                
            }
            break;
            ////////////////////////////////////////////////////////////////                
        case IR_RECEIVER_protocol_SHARP:
            /*Read the command (key)*/
            start_time=IR_RECEIVER_TIME_OF_PULSE(1,100);
            if(start_time<100)
            {
                for(place=0;place<16;place++)   //Read all the bits of the frame
                {
                    while(IR_RECEIVER_read_PIN==0);
                    ir_receiver_data[place]=IR_RECEIVER_TIME_OF_PULSE(1,2000);  //'0'=680usec, '1'=1680usec
                }
              
                for(place=12;place>4;place--)  //Convert the 8 bytes to one byte command      
                {
                    //printf("\r%d",ir_receiver_data[place]);
                    ir_receiver_key=ir_receiver_key << 1;
                    if(ir_receiver_data[place]>1500 && ir_receiver_data[place]<2000)    //'1'
                    {
                        ir_receiver_key++;
                    }
                }

                /*Find the key pressed*/  
                key=memchr(ir_receiver_protocol_SHARP_keys,ir_receiver_key,22);
                key=key-160;    //The value 160 change if the key list change (find with 'key 0')
                //printf("\rir_receiver_key=%x   key=%d",ir_receiver_key,key); 
                
                PIC32MZ2048EFM100_delay_mSECONDS(100); 
            }            
            break;
            ////////////////////////////////////////////////////////////////                
        case IR_RECEIVER_protocol_JAPANESE:
            /*Read the command (key)*/
            start_time=IR_RECEIVER_TIME_OF_PULSE(1,100);
            if(start_time<100)
            {
                start_time=IR_RECEIVER_TIME_OF_PULSE(0,4000);  //Start pulse - 3.38ms
                pause_time=IR_RECEIVER_TIME_OF_PULSE(1,1800);  //Pause between Start pulse and data - 1.69ms
                if(start_time<4000 && pause_time<1800) 
                {
                    for(place=0;place<48;place++)   //Read the 48 bits
                    {
                        while(IR_RECEIVER_read_PIN==0);
                        ir_receiver_data[place]=IR_RECEIVER_TIME_OF_PULSE(1,1500);  //'0'=420usec, '1'=1270usec
                    }
              
                    for(place=39;place>31;place--)  //Convert the 8 bytes to one byte command      
                    {
                        //printf("\r%d",ir_receiver_data[place]);
                        ir_receiver_key=ir_receiver_key << 1;
                        if(ir_receiver_data[place]>1000 && ir_receiver_data[place]<1500)    //'1'
                        {
                            ir_receiver_key++;
                        }
                    }

                    /*Find the key pressed*/  
                    key=memchr(ir_receiver_protocol_JAPANESE_keys,ir_receiver_key,25);
                    key=key-184;    //The value 184 change if the key list change (find with 'key 0')
                    //printf("\rir_receiver_key=%x   key=%d",ir_receiver_key,key);  
                }
            }            
            break;
            ////////////////////////////////////////////////////////////////                
        case IR_RECEIVER_protocol_RCA:
            /*Read the command (key)*/
            start_time=IR_RECEIVER_TIME_OF_PULSE(1,100);
            if(start_time<100)
            {
                start_time=IR_RECEIVER_TIME_OF_PULSE(0,4300);  //Start pulse - 4ms
                pause_time=IR_RECEIVER_TIME_OF_PULSE(1,4300);  //Pause between Start pulse and data - 4ms
                if(start_time<4300 && pause_time<4300) 
                {
                    for(place=0;place<24;place++)   //Read the 24 bits
                    {
                        while(IR_RECEIVER_read_PIN==0);
                        ir_receiver_data[place]=IR_RECEIVER_TIME_OF_PULSE(1,2300);  //'0'=1000usec, '1'=2000sec
                    }
              
                    for(place=4;place<12;place++)  //Convert the 8 bytes to one byte command      
                    {
                        //printf("\r%d",ir_receiver_data[place]);
                        ir_receiver_key=ir_receiver_key << 1;
                        if(ir_receiver_data[place]>1800 && ir_receiver_data[place]<2300)    //'1'
                        {
                            ir_receiver_key++;
                        }
                    }

                    /*Find the key pressed*/  
                    key=memchr(ir_receiver_protocol_RCA_keys,ir_receiver_key,26);
                    key=key-212;    //The value 184 change if the key list change (find with 'key 0')
                    //printf("\rir_receiver_key=%x   key=%d",ir_receiver_key,key); 
                    
                    PIC32MZ2048EFM100_delay_mSECONDS(100); 
                }                
            }            
            break;
            ////////////////////////////////////////////////////////////////               
        case IR_RECEIVER_protocol_JVC:
            /*Read the command (key)*/
            start_time=IR_RECEIVER_TIME_OF_PULSE(1,100);
            if(start_time<100)
            {
                start_time=IR_RECEIVER_TIME_OF_PULSE(0,8700);  //Start pulse - 8.4ms
                pause_time=IR_RECEIVER_TIME_OF_PULSE(1,4500);  //Pause between Start pulse and data - 4.2ms
                if(start_time>8100 && pause_time>700)  //Not repeated code
                {
                    for(place=0;place<16;place++)   //Read the 16 bits
                    {
                        while(IR_RECEIVER_read_PIN==0);
                        ir_receiver_data[place]=IR_RECEIVER_TIME_OF_PULSE(1,1800);  //'0'=524usec, '1'=1574sec
                    }
              
                    for(place=15;place>7;place--)  //Convert the 8 bytes to one byte command      
                    {
                        //printf("\r%d",ir_receiver_data[place]);
                        ir_receiver_key=ir_receiver_key << 1;
                        if(ir_receiver_data[place]>1200 && ir_receiver_data[place]<1800)    //'1'
                        {
                            ir_receiver_key++;
                        }
                    }

                    /*Find the key pressed*/  
                    key=memchr(ir_receiver_protocol_JVC_keys,ir_receiver_key,26);
                    key=key-240;    //The value 184 change if the key list change (find with 'key 0')
                    //printf("\rir_receiver_key=%x   key=%d",ir_receiver_key,key); 
                }                  
            }            
            break;               
    }
    
    return key; //'key' = address in EEPROM or in the strings (upstairs), '0xff'-hasn't found!
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void IR_RECEIVER_SAVE_KEYS_IN_EEPROM(void)
{
    unsigned char place,key;
    
    /*Reaet the memory in the eeprom*/
    for(place=EEPROM_24FC1026_with_IR_RECEIVER_start_address;place<=EEPROM_24FC1026_with_IR_RECEIVER_last_address;place++)
    {
        EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,place,0xff);    
    }
    
    /*Read the NEW keys and save in the 25LC1024 EEPROM*/
    printf("\rPress the key to present...");     
    for(place=EEPROM_24FC1026_with_IR_RECEIVER_start_address;place<=EEPROM_24FC1026_with_IR_RECEIVER_last_address;place++)
    {       
        switch(place)   //For printing
        {
            case 0:     printf("\r0: ");            break;       
            case 1:     printf("\r1: ");            break;
            case 2:     printf("\r2: ");            break;  
            case 3:     printf("\r3: ");            break;     
            case 4:     printf("\r4: ");            break;   
            case 5:     printf("\r5: ");            break;  
            case 6:     printf("\r6: ");            break;        
            case 7:     printf("\r7: ");            break; 
            case 8:     printf("\r8: ");            break;      
            case 9:     printf("\r9: ");            break;   
            case 10:    printf("\r*: ");            break;       
            case 11:    printf("\r#: ");            break;   
            case 12:    printf("\rup: ");           break;          
            case 13:    printf("\rdown: ");         break;
            case 14:    printf("\rright: ");        break;         
            case 15:    printf("\rleft: ");         break;        
            case 16:    printf("\rok: ");           break;     
            case 17:    printf("\rvolume up: ");    break;  
            case 18:    printf("\rvolume down: ");  break;        
            case 19:    printf("\rmute: ");         break; 
            case 20:    printf("\rplay/pause: ");   break;         
            case 21:    printf("\rstop: ");         break; 
            case 22:    printf("\rnext: ");         break;      
            case 23:    printf("\rprevious: ");     break;
            case 24:    printf("\rbass up: ");      break;
            case 25:    printf("\rbass down: ");    break; 
            case 26:    printf("\rmanu: ");         break;
            case 27:    printf("\rreturn: ");       break;
        }
        
        ir_receiver_key=0xff;
        do
        {
            IR_RECEIVER_READ_KEY(IR_RECEIVER_mode_SAVE_KEY);
        }
        while(ir_receiver_key==0xff);   //'0xff' - none key pressed
        
        EEPROM_24FC1026_WRITE_BYTE(EEPROM_24FC1026_BLOCK_1,place,ir_receiver_key); 
        printf("%x",ir_receiver_key);
        
        printf("\rCancel(C)/continue?(A)"); 
        do
        {
            key=PIC32MZ2048EFM100_UART_READ_BYTE(USART_ID_2);
        }
        while(key!='C' && key!='A');
        
        if(key=='C')
        {
            place=28;   //Stop
        }
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char IR_RECEIVER_SEARCH_KEY_IN_EEPROM(void)
{
    unsigned char place,key;    
            
    for(place=EEPROM_24FC1026_with_IR_RECEIVER_start_address;place<=EEPROM_24FC1026_with_IR_RECEIVER_last_address;place++)
    {
        key=EEPROM_24FC1026_READ_BYTE(EEPROM_24FC1026_BLOCK_1,place);
        if(key==ir_receiver_key)
        {
            key=place;  //Keep the meaning of the key, the address from the EEPROM            
            place=EEPROM_24FC1026_with_IR_RECEIVER_last_address+2;   //Stop to search (sign)
        }
    }
            
    if(place==(EEPROM_24FC1026_with_IR_RECEIVER_last_address+1))   //If the key hasn't found
    {
        key=0xff;
    }

    return key;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int IR_RECEIVER_TIME_OF_PULSE(unsigned char voltage_now,unsigned int time_limit_in_usec)
{
    unsigned int time=0;
    
    /*Count the time in microseconds of the pulse, untill a voltage change or the limit time*/
    do
    {
        DELAY_10usec;      
        time=time + 10;
    }
    while(IR_RECEIVER_read_PIN==voltage_now && time<=time_limit_in_usec);    //Check for 5 seconds max, if not idle-AM2302 has an error 

    return time;
}