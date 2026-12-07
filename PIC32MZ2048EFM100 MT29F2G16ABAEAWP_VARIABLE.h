//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                  PIC32MZ2048EFM100 - MT29F2G16ABAEAWP DRIVER - VARIABLE                                  //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//List of commands:
#define MT29F2G16ABAEAWP_command_RESET						0x00ff
#define MT29F2G16ABAEAWP_command_READ_STATUS				0x0070
#define MT29F2G16ABAEAWP_command_READ_ID					0x0090
#define MT29F2G16ABAEAWP_command_GET_FEATURES				0x00ee
#define MT29F2G16ABAEAWP_command_SET_FEATURES				0x00ef
/////////////////
#define MT29F2G16ABAEAWP_command_READ_PAGE_start			0x0000
#define MT29F2G16ABAEAWP_command_READ_PAGE_end              0x0030
#define MT29F2G16ABAEAWP_command_READ_PAGE_CACHE_SEQUENTIAL	0x0031
#define MT29F2G16ABAEAWP_command_READ_PAGE_CACHE_LAST		0x003f
/////////////////
#define MT29F2G16ABAEAWP_command_PROGRAM_PAGE_start			0x0080
#define MT29F2G16ABAEAWP_command_PROGRAM_PAGE_end			0x0010
/////////////////
#define MT29F2G16ABAEAWP_command_ERASE_BLOCK_start			0x0060
#define MT29F2G16ABAEAWP_command_ERASE_BLOCK_end			0x00d0




#define MT29F2G16ABAEAWP_command_PROGRAM_PAGE_CACHE			0x0080


unsigned int mt29f2g16abaeawp_data[65540];   //Keep the BLOCK (1024 words per PAGE * 64 PAGEs = BLOCK)

unsigned char mt29f2g16abaeawp_couldnt_write_to_flash_flag=0;

unsigned char mt29f2g16abaeawp_page_index;
unsigned int mt29f2g16abaeawp_block_index;

unsigned long mt29f2g16abaeawp_words_to_write;
unsigned long mt29f2g16abaeawp_words_to_read;

//Modes for 'MT29F2G16ABAEAWP_READ_PAGE' function:
#define MT29F2G16ABAEAWP_READ_one_PAGE      1
#define MT29F2G16ABAEAWP_READ_PAGE_cache    2

unsigned char mt29f2g16abaeawp_first_sector_flag;
unsigned long mt29f2g16abaeawp_size_of_the_picture;