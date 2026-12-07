//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                        PIC32MZ2048EFM100   -   CHANGE NOTIFICATION                                       //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------------------***FUNCTIONS LIST***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/ports/plib_ports.h"
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/int/plib_int.h"
/*
 * LIBRARY FUNCTIONS (more can be find in the PDF):
 * 
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * |                    FUNCTION                                                    |                           DESCRIPTION                         |
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * void PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_MODULE_ID index,PORTS_CHANNEL channel,PORTS_BIT_POS bitPos);      Enables CN interrupt for the selected pin.
 * void PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_MODULE_ID index,PORTS_CHANNEL channel,PORTS_BIT_POS bitPos);     Disables CN interrupt for the selected pin.
 * void PLIB_PORTS_ChannelChangeNoticePullUpDisable(PORTS_MODULE_ID index,PORTS_CHANNEL channel,PORTS_DATA_MASK mask);  Disables Change Notice pull-up for the selected channel pins.
 * void PLIB_PORTS_ChannelChangeNoticePullDownDisable(PORTS_MODULE_ID index,PORTS_CHANNEL channel,PORTS_DATA_MASK mask);Disables Change Notice pull-down for the selected channel pins.
 * void PLIB_PORTS_ChangeNoticePerPortTurnOn(PORTS_MODULE_ID index,PORTS_CHANNEL channel);                              Enables the change notification for selected port.
 * bool PLIB_PORTS_ChangeNoticePerPortHasOccurred(PORTS_MODULE_ID index,PORTS_CHANNEL channel,PORTS_BIT_POS bitPos);    Checks the status of change on the pin. 
 * Example:    if(PLIB_PORTS_ChangeNoticePerPortHasOccurred(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_0));                - check if true
 * 
 * From 'PORTS DRIVER':
 * unsigned int=PLIB_PORTS_Read(PORTS_MODULE_ID index,PORTS_CHANNEL channel);                       Reads the selected digital port.
 * 
 * From 'INTERRUPTS DRIVER':
 * void PLIB_INT_SourceEnable(INT_MODULE_ID index, INT_SOURCE source);          Enables the interrupt source.
 * void PLIB_INT_SourceFlagClear(INT_MODULE_ID index, INT_SOURCE source);       Clears the status of the interrupt flag for the selected source.
 * void PLIB_INT_VectorPrioritySet(INT_MODULE_ID index,INT_VECTOR vector,INT_PRIORITY_LEVEL priority);          Sets the priority of the interrupt vector.
 * void PLIB_INT_VectorSubPrioritySet(INT_MODULE_ID index,INT_VECTOR vector,INT_SUBPRIORITY_LEVEL subPriority); Sets the sub-priority of the interrupt vector.  
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*Lists the possible 'index':
PORTS_ID_0
 */
/*Lists the possible 'channel':
PORT_CHANNEL_A,
PORT_CHANNEL_B,
PORT_CHANNEL_C,
PORT_CHANNEL_D,
PORT_CHANNEL_E,
PORT_CHANNEL_F,
PORT_CHANNEL_G,
PORT_CHANNEL_H,
PORT_CHANNEL_J,
PORT_CHANNEL_K
 */
/*Lists the possible 'bitPos':
PORTS_BIT_POS_0,
PORTS_BIT_POS_1,
PORTS_BIT_POS_2,
PORTS_BIT_POS_3,
PORTS_BIT_POS_4,
PORTS_BIT_POS_5,
PORTS_BIT_POS_6,
PORTS_BIT_POS_7,
PORTS_BIT_POS_8,
PORTS_BIT_POS_9,
PORTS_BIT_POS_10,
PORTS_BIT_POS_11,
PORTS_BIT_POS_12,
PORTS_BIT_POS_13,
PORTS_BIT_POS_14,
PORTS_BIT_POS_15
 */
/////////////////////////////
#define dont_use_this_CN    0
#define use_this_CN         1
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_CHANGE_NOTIFICATION(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***INITIAL PORTS***  /////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_CHANGE_NOTIFICATION(void)
{
    /*IMPORTANT: every selected pin use as CN must be configure as DIGITAL INPUT*/
    
    unsigned char sum;
     
    PLIB_INT_Disable(INT_ID_0); //Disable all interrupts to the CPU
    
/*PORT A*/
#define CN_RA0      dont_use_this_CN                               
#define CN_RA1      dont_use_this_CN                                  
#define CN_RA2      dont_use_this_CN                                  
#define CN_RA3      dont_use_this_CN                                 
#define CN_RA4      dont_use_this_CN                                  
#define CN_RA5      dont_use_this_CN                                  
#define CN_RA6      dont_use_this_CN                                 
#define CN_RA7      dont_use_this_CN                                   
#define CN_RA9      dont_use_this_CN                                   
#define CN_RA10     dont_use_this_CN                                
#define CN_RA14     dont_use_this_CN                                 
#define CN_RA15     dont_use_this_CN
/*PORT B*/
#define CN_RB0      dont_use_this_CN
#define CN_RB1      dont_use_this_CN
#define CN_RB2      dont_use_this_CN
#define CN_RB3      dont_use_this_CN
#define CN_RB4      dont_use_this_CN
#define CN_RB5      dont_use_this_CN
#define CN_RB6      dont_use_this_CN
#define CN_RB7      dont_use_this_CN
#define CN_RB8      dont_use_this_CN
#define CN_RB9      dont_use_this_CN
#define CN_RB10     dont_use_this_CN
#define CN_RB11     dont_use_this_CN
#define CN_RB12     dont_use_this_CN
#define CN_RB13     dont_use_this_CN
#define CN_RB14     dont_use_this_CN
#define CN_RB15     dont_use_this_CN
/*PORT C*/
#define CN_RC1      dont_use_this_CN
#define CN_RC2      dont_use_this_CN
#define CN_RC3      dont_use_this_CN
#define CN_RC4      dont_use_this_CN
#define CN_RC12     dont_use_this_CN
#define CN_RC13     dont_use_this_CN
#define CN_RC14     dont_use_this_CN
#define CN_RC15     dont_use_this_CN 
/*PORT D*/
#define CN_RD0      dont_use_this_CN
#define CN_RD1      dont_use_this_CN
#define CN_RD2      dont_use_this_CN
#define CN_RD3      dont_use_this_CN
#define CN_RD4      dont_use_this_CN
#define CN_RD5      dont_use_this_CN
#define CN_RD9      dont_use_this_CN
#define CN_RD10     dont_use_this_CN
#define CN_RD11     dont_use_this_CN
#define CN_RD12     dont_use_this_CN
#define CN_RD13     dont_use_this_CN
#define CN_RD14     dont_use_this_CN
#define CN_RD15     dont_use_this_CN  
/*PORT E*/
#define CN_RE0      dont_use_this_CN
#define CN_RE1      dont_use_this_CN
#define CN_RE2      dont_use_this_CN
#define CN_RE3      dont_use_this_CN
#define CN_RE4      dont_use_this_CN
#define CN_RE5      dont_use_this_CN
#define CN_RE6      dont_use_this_CN
#define CN_RE7      dont_use_this_CN
#define CN_RE8      dont_use_this_CN
#define CN_RE9      dont_use_this_CN
/*PORT F*/
#define CN_RF0      dont_use_this_CN
#define CN_RF1      dont_use_this_CN
#define CN_RF2      dont_use_this_CN
#define CN_RF3      dont_use_this_CN
#define CN_RF4      dont_use_this_CN
#define CN_RF5      dont_use_this_CN
#define CN_RF8      dont_use_this_CN
#define CN_RF12     dont_use_this_CN
#define CN_RF13     dont_use_this_CN
/*PORT G*/
#define CN_RG0      dont_use_this_CN
#define CN_RG1      dont_use_this_CN
#define CN_RG6      dont_use_this_CN
#define CN_RG7      dont_use_this_CN
#define CN_RG8      dont_use_this_CN
#define CN_RG9      dont_use_this_CN
#define CN_RG12     dont_use_this_CN
#define CN_RG13     dont_use_this_CN
#define CN_RG14     dont_use_this_CN
#define CN_RG15     dont_use_this_CN     
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    //  DON'T CHANGE THIS FUNCTIONS!!   ////////////////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /*Disable pull-up to all channels*/     
    PLIB_PORTS_ChannelChangeNoticePullUpDisable(PORTS_ID_0,PORT_CHANNEL_A,0xffff);     
    PLIB_PORTS_ChannelChangeNoticePullUpDisable(PORTS_ID_0,PORT_CHANNEL_B,0xffff);     
    PLIB_PORTS_ChannelChangeNoticePullUpDisable(PORTS_ID_0,PORT_CHANNEL_C,0xffff);
    PLIB_PORTS_ChannelChangeNoticePullUpDisable(PORTS_ID_0,PORT_CHANNEL_D,0xffff);
    PLIB_PORTS_ChannelChangeNoticePullUpDisable(PORTS_ID_0,PORT_CHANNEL_E,0xffff);
    PLIB_PORTS_ChannelChangeNoticePullUpDisable(PORTS_ID_0,PORT_CHANNEL_F,0xffff);
    PLIB_PORTS_ChannelChangeNoticePullUpDisable(PORTS_ID_0,PORT_CHANNEL_G,0xffff);
    /*Disable pull-down to all channels*/
    PLIB_PORTS_ChannelChangeNoticePullDownDisable(PORTS_ID_0,PORT_CHANNEL_A,0xffff);
    PLIB_PORTS_ChannelChangeNoticePullDownDisable(PORTS_ID_0,PORT_CHANNEL_B,0xffff);
    PLIB_PORTS_ChannelChangeNoticePullDownDisable(PORTS_ID_0,PORT_CHANNEL_C,0xffff);
    PLIB_PORTS_ChannelChangeNoticePullDownDisable(PORTS_ID_0,PORT_CHANNEL_D,0xffff);    
    PLIB_PORTS_ChannelChangeNoticePullDownDisable(PORTS_ID_0,PORT_CHANNEL_E,0xffff);
    PLIB_PORTS_ChannelChangeNoticePullDownDisable(PORTS_ID_0,PORT_CHANNEL_F,0xffff);    
    PLIB_PORTS_ChannelChangeNoticePullDownDisable(PORTS_ID_0,PORT_CHANNEL_G,0xffff);    

    /*PORT A*/                 
    if(CN_RA0==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_0);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_0);}
    if(CN_RA1==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_1);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_1);}
    if(CN_RA2==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_2);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_2);}
    if(CN_RA3==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_3);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_3);}
    if(CN_RA4==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_4);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_4);}
    if(CN_RA5==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_5);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_5);}  
    if(CN_RA6==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_6);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_6);}
    if(CN_RA7==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_7);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_7);} 
    if(CN_RA9==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_9);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_9);}
    if(CN_RA10==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_10);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_10);}
    if(CN_RA14==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_14);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_14);}
    if(CN_RA15==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_15);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_15);}    
    sum=CN_RA0+CN_RA1+CN_RA2+CN_RA3+CN_RA4+CN_RA5+CN_RA6+CN_RA7+CN_RA9+CN_RA10+CN_RA14+CN_RA15;
    if(sum>0)
    {
        PLIB_PORTS_ChangeNoticePerPortTurnOn(PORTS_ID_0,PORT_CHANNEL_A);//Enables the change notification for selected port
        PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_A);    
        PLIB_INT_VectorPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_A,INT_PRIORITY_LEVEL1);    //Set here the priority         
        PLIB_INT_VectorSubPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_A,INT_SUBPRIORITY_LEVEL0); 
        PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_A);
    }
    /*PORT B*/                 
    if(CN_RB0==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_0);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_0);}
    if(CN_RB1==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_1);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_1);}
    if(CN_RB2==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_2);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_2);}
    if(CN_RB3==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_3);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_3);}
    if(CN_RB4==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_4);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_4);}
    if(CN_RB5==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_5);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_5);}  
    if(CN_RB6==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_6);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_6);}
    if(CN_RB7==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_7);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_7);}
    if(CN_RB8==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_8);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_8);}  
    if(CN_RB9==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_9);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_9);}
    if(CN_RB10==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_10);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_10);}
    if(CN_RB11==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_11);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_11);}  
    if(CN_RB12==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_12);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_12);}
    if(CN_RB13==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_13);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_13);}
    if(CN_RB14==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_14);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_14);}
    if(CN_RB15==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_15);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_15);}    
    sum=CN_RB0+CN_RB1+CN_RB2+CN_RB3+CN_RB4+CN_RB5+CN_RB6+CN_RB7+CN_RB8+CN_RB9+CN_RB10+CN_RB11+CN_RB12+CN_RB13+CN_RB14+CN_RB15;
    if(sum>0)
    {
        PLIB_PORTS_ChangeNoticePerPortTurnOn(PORTS_ID_0,PORT_CHANNEL_B);//Enables the change notification for selected port
        PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_B);    
        PLIB_INT_VectorPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_B,INT_PRIORITY_LEVEL1);    //Set here the priority         
        PLIB_INT_VectorSubPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_B,INT_SUBPRIORITY_LEVEL0); 
        PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_B);
    }
    /*PORT C*/                 
    if(CN_RC1==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_1);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_1);}
    if(CN_RC2==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_2);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_2);}
    if(CN_RC3==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_3);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_3);}
    if(CN_RC4==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_4);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_4);}  
    if(CN_RC12==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_12);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_12);}
    if(CN_RC13==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_13);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_13);}
    if(CN_RC14==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_14);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_14);}
    if(CN_RC15==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_15);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_15);}    
    sum=CN_RC1+CN_RC2+CN_RC3+CN_RC4+CN_RC12+CN_RC13+CN_RC14+CN_RC15;
    if(sum>0)
    {
        PLIB_PORTS_ChangeNoticePerPortTurnOn(PORTS_ID_0,PORT_CHANNEL_C);//Enables the change notification for selected port
        PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_C);    
        PLIB_INT_VectorPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_C,INT_PRIORITY_LEVEL1);    //Set here the priority         
        PLIB_INT_VectorSubPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_C,INT_SUBPRIORITY_LEVEL0); 
        PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_C);
    }
    /*PORT D*/                 
    if(CN_RD0==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_0);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_0);}
    if(CN_RD1==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_1);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_1);}
    if(CN_RD2==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_2);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_2);}
    if(CN_RD3==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_3);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_3);}
    if(CN_RD4==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_4);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_4);}
    if(CN_RD5==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_5);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_5);}  
    if(CN_RD9==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_9);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_9);}
    if(CN_RD10==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_10);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_10);}
    if(CN_RD11==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_11);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_11);}  
    if(CN_RD12==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_12);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_12);}
    if(CN_RD13==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_13);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_13);}
    if(CN_RD14==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_14);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_14);}
    if(CN_RD15==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_15);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_D,PORTS_BIT_POS_15);}    
    sum=CN_RD0+CN_RD1+CN_RD2+CN_RD3+CN_RD4+CN_RD5+CN_RD9+CN_RD10+CN_RD11+CN_RD12+CN_RD13+CN_RD14+CN_RD15;
    if(sum>0)
    {
        PLIB_PORTS_ChangeNoticePerPortTurnOn(PORTS_ID_0,PORT_CHANNEL_D);//Enables the change notification for selected port
        PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_D);    
        PLIB_INT_VectorPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_D,INT_PRIORITY_LEVEL1);    //Set here the priority         
        PLIB_INT_VectorSubPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_D,INT_SUBPRIORITY_LEVEL0); 
        PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_D);
    }
    /*PORT E*/                 
    if(CN_RE0==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_0);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_0);}
    if(CN_RE1==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_1);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_1);}
    if(CN_RE2==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_2);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_2);}
    if(CN_RE3==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_3);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_3);}
    if(CN_RE4==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_4);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_4);}
    if(CN_RE5==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_5);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_5);}  
    if(CN_RE6==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_6);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_6);}
    if(CN_RE7==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_7);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_7);}
    if(CN_RE8==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_8);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_8);}  
    if(CN_RE9==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_9);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_E,PORTS_BIT_POS_9);}   
    sum=CN_RE0+CN_RE1+CN_RE2+CN_RE3+CN_RE4+CN_RE5+CN_RE6+CN_RE7+CN_RE8+CN_RE9;
    if(sum>0)
    {
        PLIB_PORTS_ChangeNoticePerPortTurnOn(PORTS_ID_0,PORT_CHANNEL_E);//Enables the change notification for selected port
        PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_E);    
        PLIB_INT_VectorPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_E,INT_PRIORITY_LEVEL1);    //Set here the priority         
        PLIB_INT_VectorSubPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_E,INT_SUBPRIORITY_LEVEL0); 
        PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_E);
    }
    /*PORT F*/                 
    if(CN_RF0==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_0);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_0);}
    if(CN_RF1==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_1);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_1);}
    if(CN_RF2==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_2);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_2);}
    if(CN_RF3==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_3);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_3);}
    if(CN_RF4==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_4);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_4);}
    if(CN_RF5==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_5);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_5);}  
    if(CN_RF8==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_8);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_8);}   
    if(CN_RF12==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_12);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_12);}
    if(CN_RF13==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_13);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_F,PORTS_BIT_POS_13);}   
    sum=CN_RF0+CN_RF1+CN_RF2+CN_RF3+CN_RF4+CN_RF5+CN_RF8+CN_RF12+CN_RF13;
    if(sum>0)
    {
        PLIB_PORTS_ChangeNoticePerPortTurnOn(PORTS_ID_0,PORT_CHANNEL_F);//Enables the change notification for selected port
        PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_F);    
        PLIB_INT_VectorPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_F,INT_PRIORITY_LEVEL1);    //Set here the priority         
        PLIB_INT_VectorSubPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_F,INT_SUBPRIORITY_LEVEL0); 
        PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_F);
    }    
    /*PORT G*/                 
    if(CN_RG0==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_0);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_0);}
    if(CN_RG1==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_1);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_1);} 
    if(CN_RG6==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_6);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_6);}
    if(CN_RG7==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_7);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_7);}
    if(CN_RG8==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_8);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_8);}  
    if(CN_RG9==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_9);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_9);} 
    if(CN_RG12==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_12);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_12);}
    if(CN_RG13==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_13);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_13);}
    if(CN_RG14==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_14);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_14);}
    if(CN_RG15==use_this_CN) {PLIB_PORTS_PinChangeNoticePerPortEnable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_15);}
                        else{PLIB_PORTS_PinChangeNoticePerPortDisable(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_15);}    
    sum=CN_RG0+CN_RG1+CN_RG6+CN_RG7+CN_RG8+CN_RG9+CN_RG12+CN_RG13+CN_RG14+CN_RG15;
    if(sum>0)
    {
        PLIB_PORTS_ChangeNoticePerPortTurnOn(PORTS_ID_0,PORT_CHANNEL_G);//Enables the change notification for selected port
        PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_G);    
        PLIB_INT_VectorPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_G,INT_PRIORITY_LEVEL1);    //Set here the priority         
        PLIB_INT_VectorSubPrioritySet(INT_ID_0,INT_VECTOR_CHANGE_NOTICE_G,INT_SUBPRIORITY_LEVEL0); 
        PLIB_INT_SourceEnable(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_G);
    }      

    PLIB_INT_Enable(INT_ID_0); //Enable all interrupts to the CPU
    PLIB_INT_MultiVectorSelect(INT_ID_0);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***ISR FUNCTIONS***  /////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void __ISR(_CHANGE_NOTICE_A_VECTOR, ipl1AUTO) _IntHandlerChangeNotification_PortA(void)
{
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_A);  //Reset the flag for this interrupt

    if(PLIB_PORTS_ChangeNoticePerPortHasOccurred(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_0))
    {
        LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("RA0 PRESSED");DELAY_1sec;LCD1602_CLEAR();
    }
    //if(PLIB_PORTS_ChangeNoticePerPortHasOccurred(PORTS_ID_0,PORT_CHANNEL_A,PORTS_BIT_POS_10))
    //{
    //    LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("RA10 PRESSED");DELAY_1sec;LCD1602_CLEAR();
    //}
    
    PLIB_PORTS_Read(PORTS_ID_0,PORT_CHANNEL_A);    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_A);  //Reset the flag for this interrupt
}
//////////////////////////////////
void __ISR(_CHANGE_NOTICE_B_VECTOR, ipl1AUTO) _IntHandlerChangeNotification_PortB(void)
{
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_B);  //Reset the flag for this interrupt
        
    if(PLIB_PORTS_ChangeNoticePerPortHasOccurred(PORTS_ID_0,PORT_CHANNEL_B,PORTS_BIT_POS_4))
    {
        LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("RB4 PRESSED");DELAY_1sec;LCD1602_CLEAR();
    }
    
    PLIB_PORTS_Read(PORTS_ID_0,PORT_CHANNEL_B);    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_B);  //Reset the flag for this interrupt
}
//////////////////////////////////
void __ISR(_CHANGE_NOTICE_C_VECTOR, ipl1AUTO) _IntHandlerChangeNotification_PortC(void)
{
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_C);  //Reset the flag for this interrupt
    
    if(PLIB_PORTS_ChangeNoticePerPortHasOccurred(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_3))
    {
        LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("RC3 PRESSED");PIC32MZ2048EFM100_delay_SECONDS(1);LCD1602_CLEAR();
    }
    if(PLIB_PORTS_ChangeNoticePerPortHasOccurred(PORTS_ID_0,PORT_CHANNEL_C,PORTS_BIT_POS_4))
    {
        LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("RC4 PRESSED");PIC32MZ2048EFM100_delay_SECONDS(1);LCD1602_CLEAR();
    }
    
    PLIB_PORTS_Read(PORTS_ID_0,PORT_CHANNEL_C);    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_C);  //Reset the flag for this interrupt
}
//////////////////////////////////
void __ISR(_CHANGE_NOTICE_D_VECTOR, ipl1AUTO) _IntHandlerChangeNotification_PortD(void)
{
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_D);  //Reset the flag for this interrupt
    /*ADD HERE THE CODE*/
    PLIB_PORTS_Read(PORTS_ID_0,PORT_CHANNEL_D);    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_D);  //Reset the flag for this interrupt
}
//////////////////////////////////
void __ISR(_CHANGE_NOTICE_E_VECTOR, ipl1AUTO) _IntHandlerChangeNotification_PortE(void)
{
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_E);  //Reset the flag for this interrupt
    /*ADD HERE THE CODE*/
    PLIB_PORTS_Read(PORTS_ID_0,PORT_CHANNEL_E);    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_E);  //Reset the flag for this interrupt
}
//////////////////////////////////
void __ISR(_CHANGE_NOTICE_F_VECTOR, ipl1AUTO) _IntHandlerChangeNotification_PortF(void)
{
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_F);  //Reset the flag for this interrupt
    /*ADD HERE THE CODE*/
    PLIB_PORTS_Read(PORTS_ID_0,PORT_CHANNEL_F);    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_F);  //Reset the flag for this interrupt
}
//////////////////////////////////
void __ISR(_CHANGE_NOTICE_G_VECTOR, ipl1AUTO) _IntHandlerChangeNotification_PortG(void)
{
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_G);  //Reset the flag for this interrupt
    
    if(PLIB_PORTS_ChangeNoticePerPortHasOccurred(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_7))
    {
        LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("RG7 PRESSED");PIC32MZ2048EFM100_delay_SECONDS(1);LCD1602_CLEAR();
    }
    if(PLIB_PORTS_ChangeNoticePerPortHasOccurred(PORTS_ID_0,PORT_CHANNEL_G,PORTS_BIT_POS_8))
    {
        LCD1602_SET_CURSOR(1,0);LCD1602_WRITE_STRING("RG8 PRESSED");PIC32MZ2048EFM100_delay_SECONDS(1);LCD1602_CLEAR();
    }
    
    PLIB_PORTS_Read(PORTS_ID_0,PORT_CHANNEL_G);    
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_G);  //Reset the flag for this interrupt
}
