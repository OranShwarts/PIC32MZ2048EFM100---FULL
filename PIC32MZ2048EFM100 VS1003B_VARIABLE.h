//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                       PIC32MZ2048EFM100 - VS1003B DRIVER - VARIABLES                                     //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*MAIN FLAG:*/
#define VS1003B_READY                       1       //After initial complete without errors
#define VS1003B_ERROR                       2       //Error
unsigned char VS1003B_flag                  =0;     //The defualt

/*MP3/WAV FLAG*/
unsigned char vs1003b_kind_of_song;                 //Sign every song as MP3 or WAV (from the file's name), '1'-MP3, '2'-WAV, '0'-won't play

/*VS1003B REGISTER'S ADDRESSES*/
#define VS1003B_reg_MODE_address            0x00
#define VS1003B_reg_STATUS_address          0x01
#define VS1003B_reg_BASS_address            0x02
#define VS1003B_reg_CLOCKF_address          0x03
#define VS1003B_reg_DECODE_TIME_address     0x04
#define VS1003B_reg_AUDATA_address          0x05
#define VS1003B_reg_HDAT0_address           0x08
#define VS1003B_reg_HDAT1_address           0x09
#define VS1003B_reg_VOL_address             0x0b
#define VS1003B_reg_AICTRL0_address         0x0c
#define VS1003B_reg_AICTRL1_address         0x0d

/*VOLUME*/
/*
 * '0xfefe' -> 0x fe fe -> 'fe' - left channel, 'fe' - right channel
 */
unsigned char vs1003b_volume;                       //Keep the volume setting
#define VS1003B_VOL_0                       0xfefe
#define VS1003B_VOL_10                      0x6c6c
#define VS1003B_VOL_20                      0x6060
#define VS1003B_VOL_30                      0x5454
#define VS1003B_VOL_40                      0x4848
#define VS1003B_VOL_50                      0x3c3c
#define VS1003B_VOL_60                      0x3030
#define VS1003B_VOL_70                      0x2424
#define VS1003B_VOL_80                      0x1818
#define VS1003B_VOL_90                      0x0c0c
#define VS1003B_VOL_100                     0x0000

/*BASS*/
unsigned char vs1003b_bass;                         //Keep the bass setting
#define VS1003B_BASS_0                      0x0000
#define VS1003B_BASS_10                     0x0022
#define VS1003B_BASS_20                     0x0042
#define VS1003B_BASS_30                     0x0062
#define VS1003B_BASS_40                     0x0082
#define VS1003B_BASS_50                     0x00a2
#define VS1003B_BASS_60                     0x00b2
#define VS1003B_BASS_70                     0x00c2
#define VS1003B_BASS_80                     0x00d2
#define VS1003B_BASS_90                     0x00e2
#define VS1003B_BASS_100                    0x00f2

/*'PLAY ALL' function*/
unsigned long VS1003B_song_INDEX            =1;     //Index for songs in microSD, for 'VS1003B_PLAY_ALL' function
unsigned char VS1003B_cancel_playing        =0;     //Flag for 'VS1003B_PLAY_ALL' function

/*PLAY MUSIC MODES*/
#define VS1003B_PLAY_and_SHOW_INFO          1       //When play music showes percent and time and user can control the music by keys
#define VS1003B_PLAY_without_SHOW_INFO      2       //No any data shown and user can't control by keys - USE FOR SYSTEM SOUNDS

/*COUNT THE NUMBER OF SECTORS WE WROTE TO WHILE RECORDING*/
unsigned long vs1003b_recording_wav_block_counts=0;

/*RECORDING MODES - RECORD SOURCE*/
#define VS1003B_RECORDING_SOURCE_MIC        1
#define VS1003B_RECORDING_SOURCE_LINE_IN    2
/*RECORDING MODES - ECHO*/
#define VS1003B_RECORDING_ECHO              1
#define VS1003B_RECORDING_NO_ECHO           2

/*PUBLIC ADDRESS SYSTEM SOURCE*/
#define VS1003B_PA_SYSTEM_SOURCE_MIC        1
#define VS1003B_PA_SYSTEM_SOURCE_LINE_IN    2

unsigned long recording_sample_rate=0;      //The default is 8000Hz
#define VS1003B_REC_SAMPLE_RATE_8000Hz      0
#define VS1003B_REC_SAMPLE_RATE_9600Hz      1
#define VS1003B_REC_SAMPLE_RATE_12000Hz     2
#define VS1003B_REC_SAMPLE_RATE_12800Hz     3
#define VS1003B_REC_SAMPLE_RATE_16000Hz     4
#define VS1003B_REC_SAMPLE_RATE_19200Hz     5
#define VS1003B_REC_SAMPLE_RATE_24000Hz     6
#define VS1003B_REC_SAMPLE_RATE_32000Hz     7
#define VS1003B_REC_SAMPLE_RATE_38400Hz     8
#define VS1003B_REC_SAMPLE_RATE_48000Hz     9

/*WAV (RIFF) HEADER FOR RECORDING*/
const unsigned char vs1003b_wav_header_1[] = {
  'R', 'I', 'F', 'F',
  0xFF, 0xFF, 0xFF, 0xFF,
  'W', 'A', 'V', 'E',
  'f', 'm', 't', ' ',
  0x14, 0, 0, 0,          /* 20 */
  0x11, 0,                /* IMA ADPCM */
  0x1, 0,                 /* chan */
  0x80, 0x3e, 0x0, 0x0,     /* sampleRate *///16000
  0xd7, 0x0f, 0x0, 0x0,     /* byteRate *///4055 (as for 8000)
  0, 1,                   /* blockAlign */
  4, 0,                   /* bitsPerSample */
  2, 0,                   /* byteExtraData */
  0xf9, 0x1,              /* samplesPerBlock = 505 */
  'f', 'a', 'c', 't',     /* subChunk2Id */
  0xc8, 0x01, 0, 0,           /* subChunk2Size */
  0xFF, 0xFF, 0xFF, 0xFF, /* numOfSamples */
};
const unsigned char vs1003b_wav_header_2[] = {
  'd', 'a', 't', 'a',
  0xFF, 0xFF, 0xFF, 0xFF
};