//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                           PIC32MZ2048EFM100 - PORT MCP23S17 (SPI)                                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
IMPORTANT:
Max speed = 10Mhz (even 20Mhz)

!!!'HAEN' is bit no.4 on 'IOCON' register ('MCP23S17_DATA_IOCON_x')!!!

For multiply devices there are 3 options:
1) HAEN='0' - disable address pins   =>  each MCP23S17 has 'CS' from the PIC => A0+A1+A2 are unused and just connect to VSS.
2) HAEN='1' - enable address pins    =>  all devices (max 8 devices!) are connected to the same 'CS' =>  each MCP23S17
              choose by A0+A1+A2 using 'MCP23S17_PORT_no_?' - like in MCP23017 (I2C) ###USING THIS OPTION###
3) (1)+(2) => Few 'CS' and each 'CS' has 8 devices (A0+A1+A2). DOESN'T WRITE IN THIS HEADER!
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*******************************************************************************************************/
#define PORT_MCP23S17_use_SPI_module    SPI_ID_1            //Change the SPI used with this device
#define MCP23S17_chip_SELECT            SPI_CS_1            //Change the CS of SPI used with this device
#define MCP23S17_chip_deSELECT          SPI_disable_all_CS  //Dont change!
/*******************************************************************************************************/
/*
 * Choose the correct device as setting A2-A0 (addresses):
 */
#define MCP23S17_PORT_no_1  0b01000000  //THIS ADDRESS IS CORRECT FOR HAEN='0' AND HAEN='1'! THE DEFUALT ADDRESS!
#define MCP23S17_PORT_no_2  0b01000010        
#define MCP23S17_PORT_no_3  0b01000100        
#define MCP23S17_PORT_no_4  0b01000110        
#define MCP23S17_PORT_no_5  0b01001000        
#define MCP23S17_PORT_no_6  0b01001010        
#define MCP23S17_PORT_no_7  0b01001100        
#define MCP23S17_PORT_no_8  0b01001110       

/*
 * If using 'interrupt-on-change' (pushbottons):
 * (but doesn't must, because you can just use one of the 'reading' function)
 */ 
#define MCP23S17_INT_A_1    P_RA0
#define MCP23S17_INT_B_1    P_RA0
#define MCP23S17_INT_A_2    P_RA0
#define MCP23S17_INT_B_2    P_RA0
#define MCP23S17_INT_A_3    P_RA0
#define MCP23S17_INT_B_3    P_RA0
#define MCP23S17_INT_A_4    P_RA0
#define MCP23S17_INT_B_4    P_RA0
#define MCP23S17_INT_A_5    P_RA0
#define MCP23S17_INT_B_5    P_RA0
#define MCP23S17_INT_A_6    P_RA0
#define MCP23S17_INT_B_6    P_RA0
#define MCP23S17_INT_A_7    P_RA0
#define MCP23S17_INT_B_7    P_RA0
#define MCP23S17_INT_A_8    P_RA0
#define MCP23S17_INT_B_8    P_RA0
/////////////////////////////////////////////////////////////////////////////////////
//THE ADDRESSES OF REGISTERS IN MCP23S17 (BANK='1')
/////////////////////////////////////////////////////////////////////////////////////
///THE ADDRESSES ARE CORRECT FOR THE 8 MCP23S17 DEVICES!
///PORT-A
#define MCP23S17_ADDR_IODIR_A       0x00
#define MCP23S17_ADDR_IPOL_A        0x01
#define MCP23S17_ADDR_GPINTEN_A     0x02
#define MCP23S17_ADDR_DEFVAL_A      0x03
#define MCP23S17_ADDR_INTCON_A      0x04
#define MCP23S17_ADDR_IOCON_A       0x05
#define MCP23S17_ADDR_GPPUA_A       0x06
#define MCP23S17_ADDR_INTF_A        0x07   //INPUT ONLY-'READ ONLY'   -   INTERRUPTS FLUGS
#define MCP23S17_ADDR_INTCAP_A      0x08   //INPUT ONLY-'READ ONLY'   -   WHEN INTERRUPT OCCURED=>KEPPS THE DATA FROM PINS, JUST LIKE GPIO(n)
#define MCP23S17_ADDR_GPIO_A        0x09
#define MCP23S17_ADDR_OLAT_A        0x0a
///PORT-B
#define MCP23S17_ADDR_IODIR_B       0x10
#define MCP23S17_ADDR_IPOL_B        0x11
#define MCP23S17_ADDR_GPINTEN_B     0x12
#define MCP23S17_ADDR_DEFVAL_B      0x13
#define MCP23S17_ADDR_INTCON_B      0x14
#define MCP23S17_ADDR_IOCON_B       0x15
#define MCP23S17_ADDR_GPPUA_B       0x16
#define MCP23S17_ADDR_INTF_B        0x17   //INPUT ONLY-'READ ONLY'   -   INTERRUPTS FLUGS'
#define MCP23S17_ADDR_INTCAP_B      0x18   //INPUT ONLY-'READ ONLY'   -   WHEN INTERRUPT OCCURED=>KEPPS THE DATA FROM PINS, JUST LIKE GPIO(n)
#define MCP23S17_ADDR_GPIO_B        0x19
#define MCP23S17_ADDR_OLAT_B        0x1a
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//THE DATA TO SEND TO THE REGISTERS IN MCP23017 (BANK='1') => FOR INITIAL
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 FOR OUTPUT:
 1) Put '0' in 'MCP23017_DATA_IODIR_n' to configure a bit as output.
 2) To SEND the data - just write the data to 'MCP23017_ADDR_GPIO_n'.

 FOR INPUT (INCLUDING INTERRUPTS):
 1) Put '1' in 'MCP23S17_DATA_IODIR_n' to configure a bit as input.
 2) Make sure that 'MCP23S17_DATA_IPOL_n' = '0' in the input bits.
 3) Enable interrupts for each pin in 'MCP23017_DATA_GPINTEN_n'.
 4) Make sure that 'MCP23S17_DATA_DEFVAL_n' = '0' in the input bits.
 5) Put '1' in 'MCP23017_DATA_INTCON_n' in the input bit to enable interrupt-on-change.
 6) Make sure that 'MCP23S17_DATA_IOCON_n' = ' 0b10000000'.
 7) To READ the data - wait to the interrupt pin 'MCP23S17_INT_n'='0' => when it's '0' there was a interrupt.
 8) When interrupt made, check what input of the port has interrupt (what pushbotton pressed) in 'MCP23S17_ADDR_INTF_n'.
 9) To reset interrupt and 'INTF' register, read 'MCP23S17_ADDR_INTCAP_n' and the MCP23S7 resets the interrupt by himself!
 */
///PORT-A
#define MCP23S17_DATA_IODIR_A       0b00000000     //###PIN DIRECTION
#define MCP23S17_DATA_IPOL_A        0b00000000     //INPUT ONLY-HOW THE DATA ON GPIO(n) WILL BE: THE SAME AS PINS OR INVERT
#define MCP23S17_DATA_GPINTEN_A     0b00000000     //INPUT ONLY (INTERRUPTS)-ENABLE/DISABLE INTERRUPT FOR EACH PIN
#define MCP23S17_DATA_DEFVAL_A      0b00000000     //INPUT ONLY (INTERRUPTS)-COMPARE DEFVAL(n) TO GPIO(n), IF CHANGE=>INTERRUPT
#define MCP23S17_DATA_INTCON_A      0b00000000     //INPUT ONLY (INTERRUPTS)-COMPARE DEFVAL(n) TO GPIO(n), OR TO PREVIOUS PIN VALUE
#define MCP23S17_DATA_IOCON_A       0b10001000
//BANK='1'      MIRROR='0'INPUT ONLY (INTERRUPTS)       SEQOP='0' NO ADDRESS POINTER INCREMENTS     DISSLW='0'      HAEN='1'        ODR='0'INPUT ONLY (INTERRUPTS)     INTPOL='0'INPUT ONLY (INTERRUPTS)
#define MCP23S17_DATA_GPPUA_A       0b00000000     //INPUT ONLY-ENABLE/DISABLE 100Khom RESISTOR FOR EACH PIN
#define MCP23S17_DATA_GPIO_A        0b00000000     //###WRITE/READ TO/FROM THE PORT    -    RESET THE PORT WITH '0'
#define MCP23S17_DATA_OLAT_A        0b00000000     //###WRITE/READ TO/FROM THE PORT    -    RESET THE PORT WITH '0' !!!DON'T USE!!!
///PORT-B
#define MCP23S17_DATA_IODIR_B       0b10000000     //###PIN DIRECTION
#define MCP23S17_DATA_IPOL_B        0b00000000     //INPUT ONLY-HOW THE DATA ON GPIO(n) WILL BE: THE SAME AS PINS OR INVERT
#define MCP23S17_DATA_GPINTEN_B     0b10000000     //INPUT ONLY (INTERRUPTS)-ENABLE/DISABLE INTERRUPT FOR EACH PIN
#define MCP23S17_DATA_DEFVAL_B      0b00000000     //INPUT ONLY (INTERRUPTS)-COMPARE DEFVAL(n) TO GPIO(n), IF CHANGE=>INTERRUPT
#define MCP23S17_DATA_INTCON_B      0b10000000     //INPUT ONLY (INTERRUPTS)-COMPARE DEFVAL(n) TO GPIO(n), OR TO PREVIOUS PIN VALUE
#define MCP23S17_DATA_IOCON_B       0b10001000
//BANK='1'      MIRROR='0'INPUT ONLY (INTERRUPTS)       SEQOP='0' ADDRESS POINTER INCREMENTS     DISSLW='0'      HAEN='1'        ODR='0'INPUT ONLY (INTERRUPTS)     INTPOL='0'INPUT ONLY (INTERRUPTS)
#define MCP23S17_DATA_GPPUA_B       0b00000000     //INPUT ONLY-ENABLE/DISABLE 100Khom RESISTOR FOR EACH PIN
#define MCP23S17_DATA_GPIO_B        0b00000000     //###WRITE/READ TO/FROM THE PORT    -    RESET THE PORT WITH '0'
#define MCP23S17_DATA_OLAT_B        0b00000000     //###WRITE/READ TO/FROM THE PORT    -    RESET THE PORT WITH '0' !!!DON'T USE!!!

//Simboled with '###' acts as INPUT+OUTPUT
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SPI_Write_to_MCP23S17(unsigned char slave_address,unsigned char internal_address,unsigned char data);
unsigned char SPI_Read_From_MCP23S17(unsigned char slave_address,unsigned char internal_address);
//INITIAL A DEVICE:
void MCP23S17_INITIAL(unsigned char slave_address);
//WRITING FUNCTIONS:
void MCP23S17_WRITE_PORT_A_FULL(unsigned char slave_address,unsigned char data);
void MCP23S17_WRITE_PORT_B_FULL(unsigned char slave_address,unsigned char data);
void MCP23S17_WRITE_PORT_A_LOW_BITS(unsigned char slave_address,unsigned char data);
void MCP23S17_WRITE_PORT_A_HIGH_BITS(unsigned char slave_address,unsigned char data);
void MCP23S17_WRITE_PORT_B_LOW_BITS(unsigned char slave_address,unsigned char data);
void MCP23S17_WRITE_PORT_B_HIGH_BITS(unsigned char slave_address,unsigned char data);
//READING FUNCTIONS:
unsigned char MCP23S17_READ_PORT_A_FULL(unsigned char slave_address);
unsigned char MCP23S17_READ_PORT_B_FULL(unsigned char slave_address);
unsigned char MCP23S17_READ_PORT_A_LOW_BITS(unsigned char slave_address);
unsigned char MCP23S17_READ_PORT_A_HIGH_BITS(unsigned char slave_address);
unsigned char MCP23S17_READ_PORT_B_LOW_BITS(unsigned char slave_address);
unsigned char MCP23S17_READ_PORT_B_HIGH_BITS(unsigned char slave_address);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***WRITE TO MCP23S17***  /////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SPI_Write_to_MCP23S17(unsigned char slave_address,unsigned char internal_address,unsigned char data)
{  
    MCP23S17_chip_SELECT;                                                                     
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(PORT_MCP23S17_use_SPI_module,slave_address);    //Send slave address - write operation
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(PORT_MCP23S17_use_SPI_module,internal_address); //Send REGISTER address
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(PORT_MCP23S17_use_SPI_module,data);             //send using data, and get dummy data    
    MCP23S17_chip_deSELECT;							
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***READ FROM MCP23S17***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char SPI_Read_From_MCP23S17(unsigned char slave_address,unsigned char internal_address)
{
    unsigned char data;

    MCP23S17_chip_SELECT;                                                                    
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(PORT_MCP23S17_use_SPI_module,slave_address+1);  //Send slave address - read operation
    PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(PORT_MCP23S17_use_SPI_module,internal_address); //Send REGISTER address
    data=PIC32MZ2048EFM100_SPI_WRITE_READ_BYTE(PORT_MCP23S17_use_SPI_module,0xff);        //send dummy data, and get using data
    MCP23S17_chip_deSELECT;						
    
    return data;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***INITIAL FUNCTIONS FOR MCP23S17 DEVICES***  ////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MCP23S17_INITIAL(unsigned char slave_address)
{
    /*
     * Important!
     * For every device (for every MCP23S17), this is the format function (copy it but change the data in the registers).
     */
    
    //When the MCP23S17 turn on (power), the bank on IOCON ='0'. but we want bank='1', so make that:
    unsigned char IOCON_A_bank_0_address=0x0a;

    SPI_Write_to_MCP23S17(slave_address,IOCON_A_bank_0_address,MCP23S17_DATA_IOCON_A);//Change from bank0 (power on) to bank1
    //Now we are using BANK='1'!!!

    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_IODIR_A,MCP23S17_DATA_IODIR_A);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_IPOL_A,MCP23S17_DATA_IPOL_A);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPINTEN_A,MCP23S17_DATA_GPINTEN_A);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_DEFVAL_A,MCP23S17_DATA_DEFVAL_A);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_INTCON_A,MCP23S17_DATA_INTCON_A);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_IOCON_A,MCP23S17_DATA_IOCON_A);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPPUA_A,MCP23S17_DATA_GPPUA_A);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPIO_A,MCP23S17_DATA_GPIO_A);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_OLAT_A,MCP23S17_DATA_OLAT_A);
    //////////////////////////////
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_IOCON_B,MCP23S17_DATA_IOCON_B);

    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_IODIR_B,MCP23S17_DATA_IODIR_B);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_IPOL_B,MCP23S17_DATA_IPOL_B);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPINTEN_B,MCP23S17_DATA_GPINTEN_B);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_DEFVAL_B,MCP23S17_DATA_DEFVAL_B);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_INTCON_B,MCP23S17_DATA_INTCON_B);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPPUA_B,MCP23S17_DATA_GPPUA_B);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPIO_B,MCP23S17_DATA_GPIO_B);
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_OLAT_B,MCP23S17_DATA_OLAT_B);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***WRITING DATA FUNCTIONS FOR MCP23S17 DEVICES***  ///////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MCP23S17_WRITE_PORT_A_FULL(unsigned char slave_address,unsigned char data)
{
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPIO_A,data);
}
void MCP23S17_WRITE_PORT_B_FULL(unsigned char slave_address,unsigned char data)
{
    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPIO_B,data);
}
//////////////////////////////
void MCP23S17_WRITE_PORT_A_LOW_BITS(unsigned char slave_address,unsigned char data)
{
    unsigned char keep;

    keep=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_GPIO_A); //reads the correct data on port_a (register, not the pins)

    keep=keep & 0xf0;   //keeps the high bits and delete the lower bits
    data=data & 0x0f;   //keeps only the lower bits
    data=data+keep;     //make's OR

    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPIO_A,data);
}
void MCP23S17_WRITE_PORT_A_HIGH_BITS(unsigned char slave_address,unsigned char data)
{
    unsigned char keep;

    keep=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_GPIO_A); //reads the correct data on port_a (register, not the pins)

    keep=keep & 0x0f;   //keeps the lower bits and delete the high bits
    data=data & 0xf0;   //keeps only the high bits
    data=data+keep;     //make's OR

    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPIO_A,data);
}
//////////////////////////////
void MCP23S17_WRITE_PORT_B_LOW_BITS(unsigned char slave_address,unsigned char data)
{
    unsigned char keep;

    keep=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_GPIO_B); //reads the correct data on port_b (register, not the pins)

    keep=keep & 0xf0;   //keeps the high bits and delete the lower bits
    data=data & 0x0f;   //keeps only the lower bits
    data=data+keep;     //make's OR

    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPIO_B,data);
}
void MCP23S17_WRITE_PORT_B_HIGH_BITS(unsigned char slave_address,unsigned char data)
{
    unsigned char keep;

    keep=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_GPIO_B); //reads the correct data on port_b (register, not the pins)

    keep=keep & 0x0f;   //keeps the lower bits and delete the high bits
    data=data & 0xf0;   //keeps only the high bits
    data=data+keep;     //make's OR

    SPI_Write_to_MCP23S17(slave_address,MCP23S17_ADDR_GPIO_B,data);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***READING DATA FUNCTIONS FROM MCP23S17 DEVICES***  //////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char MCP23S17_READ_PORT_A_FULL(unsigned char slave_address)
{
    unsigned char data,res;

   data=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTF_A); //reads the flage if there was a interrupt
   res=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTCAP_A); //reads the correct data on port_a to reset  'INTF_A'

    return data;
}
unsigned char MCP23S17_READ_PORT_B_FULL(unsigned char slave_address)
{
    unsigned char data,res;

   data=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTF_B); //reads the flage if there was a interrupt
   res=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTCAP_B); //reads the correct data on port_b to reset  'INTF_B'

    return data;
}
//////////////////////////////
unsigned char MCP23S17_READ_PORT_A_LOW_BITS(unsigned char slave_address)
{
    unsigned char data,res;

   data=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTF_A); //reads the flage if there was a interrupt
   res=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTCAP_A); //reads the correct data on port_a to reset  'INTF_A'

   data=data & 0x0f;    //delete the high bits and keep the lower bits

   return data;
}
unsigned char MCP23S17_READ_PORT_A_HIGH_BITS(unsigned char slave_address)
{
    unsigned char data,res;

   data=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTF_A); //reads the flage if there was a interrupt
   res=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTCAP_A); //reads the correct data on port_a to reset  'INTF_A'

   data=data & 0xf0;    //delete thelower bits and keep the high bits

   return data;
}
//////////////////////////////
unsigned char MCP23S17_READ_PORT_B_LOW_BITS(unsigned char slave_address)
{
    unsigned char data,res;

   data=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTF_B); //reads the flage if there was a interrupt
   res=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTCAP_B); //reads the correct data on port_b to reset  'INTF_B'

   data=data & 0x0f;    //delete the high bits and keep the lower bits

   return data;
}
unsigned char MCP23S17_READ_PORT_B_HIGH_BITS(unsigned char slave_address)
{
    unsigned char data,res;

   data=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTF_B); //reads the flage if there was a interrupt
   res=SPI_Read_From_MCP23S17(slave_address, MCP23S17_ADDR_INTCAP_B); //reads the correct data on port_b to reset  'INTF_B'

   data=data & 0xf0;    //delete thelower bits and keep the high bits

   return data;
}