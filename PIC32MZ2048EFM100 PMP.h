//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            PIC32MZ2048EFM100   -   PMP                                                   //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v2_05_01/framework/peripheral/pmp/plib_pmp.h"
#include "C:/microchip/harmony/v2_05_01/framework/peripheral/int/plib_int.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * PMP pins:
 * Data:
 * PMD0 - RE0
 * PMD1 - RE1
 * PMD2 - RE2
 * PMD3 - RE3
 * PMD4 - RE4
 * PMD5 - RE5
 * PMD6 - RE6
 * PMD7 - RE7
 * PMD8 - RG0
 * PMD9 - RG1
 * PMD10 - RF1
 * PMD11 - RF0
 * PMD12 - RD12
 * PMD13 - RD13
 * PMD14 - RD2
 * PMD15 - RD3
 * Control:
 * PMWR - RC3
 * PMRD - RC4
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PMP_INITIAL(void);
void PIC32MZ2048EFM100_PMP_SET_HIGH_SPEED(void);
void PIC32MZ2048EFM100_PMP_SET_SPEED_for_MT29F2G16ABAEAWP(void);
void PIC32MZ2048EFM100_PMP_WRITE(unsigned int data);
unsigned int PIC32MZ2048EFM100_PMP_READ(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PMP_INITIAL(void)
{    
    PLIB_INT_Disable(INT_ID_0); //Disable all interrupts to the CPU

    PLIB_PMP_Disable(PMP_ID_0);
        
    PLIB_PMP_InterruptModeSelect(PMP_ID_0,PMP_INTERRUPT_NONE);  //No interrupt
    PLIB_PMP_AddressIncrementModeSelect(PMP_ID_0,PMP_ADDRESS_INCREMENT_DECREMENT_DISABLE);  //Not using address
    PLIB_PMP_DataSizeSelect(PMP_ID_0,PMP_DATA_SIZE_16_BITS);    //PMP is 16 bits data
    PLIB_PMP_OperationModeSelect(PMP_ID_0,PMP_MASTER_READ_WRITE_STROBES_INDEPENDENT);   //Master mode 2: PMWR and PMRD are seperate lines
    /*
     * Wait state scheme (the pulse of PMRD/PMWR):
     *                                       __________
     *                             __________|        |__________
     *                                start    middle     end
     * 
     * Max for read operation:        1TPB      1TPB      0TPB        when 1TPB=1 / PBCLK= 1/100Mhz=10nsec => 2TPB=20nsec      speed of reading=1 / 20nsec=50Mhz
     * Max for write operation:       1TPB      1TPB      1TPB        when 1TPB=1 / PBCLK= 1/100Mhz=10nsec => 3TPB=30nsec      speed of writing=1 / 30nsec=33.3Mhz
     */
    //Set the lowest speed for initial:
    PLIB_PMP_WaitStatesDataSetUpSelect(PMP_ID_0,PMP_DATA_WAIT_FOUR); //Start (ONE,TWO,THREE,FOUR)
    PLIB_PMP_WaitStatesStrobeSelect(PMP_ID_0,PMP_STROBE_WAIT_16);    //Middle (1-16)
    PLIB_PMP_WaitStatesDataHoldSelect(PMP_ID_0,PMP_DATA_HOLD_4);    //End (1-4)

    //Disable all address lines:
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA0_PORT);
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA1_PORT);    
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA2_PORT);
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA3_PORT);    
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA4_PORT);
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA5_PORT);    
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA6_PORT);
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA7_PORT);     
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA8_PORT);
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA9_PORT);    
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA10_PORT);
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA11_PORT);    
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA12_PORT);
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA13_PORT);    
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA14_PORT);
    PLIB_PMP_AddressPortDisable(PMP_ID_0,PMP_PMA15_PORT);
    
    PLIB_PMP_DualBufferDisable(PMP_ID_0);   //We use only one register for read and write: PMDIN
    PLIB_PMP_MultiplexModeSelect(PMP_ID_0,PMP_MUX_NONE);
    PLIB_PMP_InputBufferTypeSelect(PMP_ID_0,PMP_INPUT_BUFFER_SCHMITT);
    PLIB_PMP_WriteEnableStrobePortEnable(PMP_ID_0);  //Enables write strobe port PMWR      
    PLIB_PMP_ReadWriteStrobePortEnable(PMP_ID_0);    //Enables read strobe port PMRD
    PLIB_PMP_ChipSelectFunctionSelect(PMP_ID_0,PMCS1_PMCS2_AS_ADDRESS_LINES);   //Set as address lines, and we disable the address=unused  
    PLIB_PMP_WriteEnableStrobePolaritySelect(PMP_ID_0,PMP_POLARITY_ACTIVE_LOW);
    PLIB_PMP_ReadWriteStrobePolaritySelect(PMP_ID_0,PMP_POLARITY_ACTIVE_LOW);
    
    PLIB_PMP_Enable(PMP_ID_0);
    
    PLIB_INT_Enable(INT_ID_0); //Enable all interrupts to the CPU
    PLIB_INT_MultiVectorSelect(INT_ID_0);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PMP_SET_HIGH_SPEED(void)
{
    PLIB_INT_Disable(INT_ID_0); //Disable all interrupts to the CPU

    PLIB_PMP_Disable(PMP_ID_0);
        
    /*
     * Wait state scheme (the pulse of PMRD/PMWR):
     *                                       __________
     *                             __________|        |__________
     *                                start    middle     end
     * 
     * Max for read operation:        1TPB      1TPB      0TPB        when 1TPB=1 / PBCLK= 1/100Mhz=10nsec => 2TPB=20nsec      speed of reading=1 / 20nsec=50Mhz
     * Max for write operation:       1TPB      1TPB      1TPB        when 1TPB=1 / PBCLK= 1/100Mhz=10nsec => 3TPB=30nsec      speed of writing=1 / 30nsec=33.3Mhz
     */
    //Set the highest speed for best perfomance:
    PLIB_PMP_WaitStatesDataSetUpSelect(PMP_ID_0,PMP_DATA_WAIT_ONE); //Start (ONE,TWO,THREE,FOUR)
    PLIB_PMP_WaitStatesStrobeSelect(PMP_ID_0,PMP_STROBE_WAIT_1);    //Middle (1-16)
    PLIB_PMP_WaitStatesDataHoldSelect(PMP_ID_0,PMP_DATA_HOLD_1);    //End (1-4)
   
    PLIB_PMP_Enable(PMP_ID_0);
    
    PLIB_INT_Enable(INT_ID_0); //Enable all interrupts to the CPU
    PLIB_INT_MultiVectorSelect(INT_ID_0);    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PMP_SET_SPEED_for_MT29F2G16ABAEAWP(void)
{
    PLIB_INT_Disable(INT_ID_0); //Disable all interrupts to the CPU

    PLIB_PMP_Disable(PMP_ID_0);
        
    /*
     * Wait state scheme (the pulse of PMRD/PMWR):
     *                                       __________
     *                             __________|        |__________
     *                                start    middle     end
     * 
     * Max for read operation:        1TPB      1TPB      0TPB        when 1TPB=1 / PBCLK= 1/100Mhz=10nsec => 2TPB=20nsec      speed of reading=1 / 20nsec=50Mhz
     * Max for write operation:       1TPB      1TPB      1TPB        when 1TPB=1 / PBCLK= 1/100Mhz=10nsec => 3TPB=30nsec      speed of writing=1 / 30nsec=33.3Mhz
     */
    //Set the highest speed for best perfomance:
    PLIB_PMP_WaitStatesDataSetUpSelect(PMP_ID_0,PMP_DATA_WAIT_TWO); //Start (ONE,TWO,THREE,FOUR)
    PLIB_PMP_WaitStatesStrobeSelect(PMP_ID_0,PMP_STROBE_WAIT_7);    //Middle (1-16)
    PLIB_PMP_WaitStatesDataHoldSelect(PMP_ID_0,PMP_DATA_HOLD_2);    //End (1-4)
   
    PLIB_PMP_Enable(PMP_ID_0);
    
    PLIB_INT_Enable(INT_ID_0); //Enable all interrupts to the CPU
    PLIB_INT_MultiVectorSelect(INT_ID_0);    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_PMP_WRITE(unsigned int data)
{    
    PLIB_PMP_MasterSend(PMP_ID_0,data);
    while(PLIB_PMP_PortIsBusy(PMP_ID_0));  //Wait to not busy  
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int PIC32MZ2048EFM100_PMP_READ(void)
{
    unsigned int data;
       
    data=PLIB_PMP_MasterReceive(PMP_ID_0);
    while(PLIB_PMP_PortIsBusy(PMP_ID_0));  //Wait to not busy  
    
    return data;
}
