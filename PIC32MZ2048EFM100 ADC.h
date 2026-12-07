//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MZ2048EFM100   -   ADC                                                 //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * The ADC pins:
 * Channel_0 (ADC_0 module), dedicated = AN0, AN45 (class 1)
 * Channel_1 (ADC_1 module), dedicated = AN1, AN46 (class 1)
 * Channel_2 (ADC_2 module), dedicated = AN2, AN47 (class 1)
 * Channel_3 (ADC_3 module), dedicated = AN3, AN48 (class 1)
 * Channel_4 (ADC_4 module), dedicated = AN4, AN49 (class 1)
 * Channel_7 (ADC_7 module), shared    = AN5-AN31 (class 2), AN32-34 (class 3)
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------------------***FUNCTIONS LIST***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "C:/microchip/harmony/v1_07_01/framework/peripheral/adchs/plib_adchs.h"
/*
 * LIBRARY FUNCTIONS (more can be find in the PDF):
 * 
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * |                    FUNCTION                                                    |                           DESCRIPTION                         |
 * --------------------------------------------------------------------------------------------------------------------------------------------------
 * void PLIB_ADCHS_Disable(ADCHS_MODULE_ID index);                                                                      High-Speed SAR ADC module is disabled (turned OFF).
 * void PLIB_ADCHS_Enable(ADCHS_MODULE_ID index);                                                                       Enables the High-Speed SAR ADC module.
 * void PLIB_ADCHS_Setup(   ADCHS_MODULE_ID index, 
 *                          ADCHS_VREF_SOURCE voltageRefSelect, 
 *                          ADCHS_CHARGEPUMP_MODE chargePump, 
 *                          ADCHS_OUTPUT_DATA_FORMAT outputFormat, 
 *                          bool stopInIdle, 
 *                          ADCHS_FAST_SYNC_SYSTEM_CLOCK sysClk,
 *                          ADCHS_FAST_SYNC_PERIPHERAL_CLOCK periClk, 
 *                          ADCHS_INTERRUPT_BIT_SHIFT_LEFT intVectorShift, 
 *                          uint16_t intVectorBase, 
 *                          ADCHS_CLOCK_SOURCE adcClockSource, 
 *                          int8_t adcClockDivider, 
 *                          ADCHS_WARMUP_CLOCK warmUpClock);                                                            Configures the High-Speed SAR ADC converter.
 * void PLIB_ADCHS_ChannelSetup(ADCHS_MODULE_ID index, 
 *                              ADCHS_CHANNEL_ID channelID, 
 *                              ADCHS_DATA_RESOLUTION res,
 *                              uint8_t channelClockDivider, 
 *                              uint16_t sampleTimeCount, 
 *                              ADCHS_EARLY_INTERRUPT_PRIOR_CLOCK earlyInterruptClk);                                   Configures the High-Speed SAR ADC channels.
 * bool PLIB_ADCHS_ChannelTriggerSampleSelect(  ADCHS_MODULE_ID index, 
 *                                              ADCHS_CHANNEL_ID channelID,
 *                                              ADCHS_CHANNEL_TRIGGER_SAMPLING_SEL sampSel);                            Selects the trigger and sampling modes for channels of High-Speed SAR ADC.
 * bool PLIB_ADCHS_ChannelInputSelect(ADCHS_MODULE_ID index,ADCHS_CHANNEL_ID channelID,ADCHS_CHANNEL_INP_SEL sel);      Selects the analog input for Channel 0 to 4.
 * void PLIB_ADCHS_AnalogInputModeSelect(ADCHS_MODULE_ID index,ADCHS_AN_INPUT_ID analogInput,ADCHS_INPUT_MODE mode);    Selects the mode for the specified analog input.
 * void PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_MODULE_ID index,ADCHS_CLASS12_AN_INPUT_ID analogInput);              Sets the trigger as edge sensitive for selected class 1 and 2 analog input.
 * void PLIB_ADCHS_AnalogInputTriggerSourceSelect(  ADCHS_MODULE_ID index, 
 *                                                  ADCHS_CLASS12_AN_INPUT_ID inputId,
 *                                                  ADCHS_TRIGGER_SOURCE triggerSource);                                Selects a trigger Source for analog input (Class 1 or Class 2 analog inputs only).
 * bool PLIB_ADCHS_VREFIsReady(ADCHS_MODULE_ID index);                                                                  Returns the state of VREF.
 * Example:    while(!PLIB_ADCHS_VREFIsReady(ADCHS_MODULE_ID index));                                                   - wait untill the reference voltage and ADC VREF are ready (WATCH FOR '!').
 * bool PLIB_ADCHS_VREFFaultHasOccurred(ADCHS_MODULE_ID index);                                                         Returns the state of VREF fault.
 * Example:    while(PLIB_ADCHS_VREFFaultHasOccurred(ADCHS_MODULE_ID index));                                           - wait untill a VREF Fault has occurred.
 * void PLIB_ADCHS_ChannelAnalogFeatureEnable(ADCHS_MODULE_ID index,ADCHS_CHANNEL_ID channelID);                        Enables the analog circuit for High-Speed SAR ADC channels.
 * 
 * For SCAN mode:
 * void PLIB_ADCHS_AnalogInputScanSetup(ADCHS_MODULE_ID index, 
 *                                      ADCHS_AN_INPUT_ID analogInput,
 *                                      ADCHS_SCAN_TRIGGER_SENSITIVE trgSensitive, 
 *                                      ADCHS_SCAN_TRIGGER_SOURCE triggerSource);                                       Selects input to include in Analog Input Scan mode (CLASS_1/CLASS_2).
 * void PLIB_ADCHS_AnalogInputScanSelect(ADCHS_MODULE_ID index,ADCHS_AN_INPUT_ID analogInput);                          Selects the analog input for scanning (CLASS_3).
 * 
 * For TURBO mode:
 * bool PLIB_ADCHS_TurboModeChannelSelect(  ADCHS_MODULE_ID index, 
 *                                          ADCHS_CHANNEL_ID masterChannelID,
 *                                          ADCHS_CHANNEL_ID slaveChannelID);                                           Configures the channels for Turbo mode.
 * void PLIB_ADCHS_TurboModeEnable(ADCHS_MODULE_ID index);                                                              Enables Turbo mode for the High-Speed SAR ADC module.
 * bool PLIB_ADCHS_TurboModeErrorHasOccurred(ADCHS_MODULE_ID index);                                                    Returns the error state of Turbo mode.
 * 
 * For DIGITAL FILTER mode:
 * void PLIB_ADCHS_DigitalFilterOversamplingModeSetup(  ADCHS_MODULE_ID index, 
 *                                                      ADCHS_DIGITAL_FILTER_ID id,
 *                                                      ADCHS_AN_INPUT_ID analogInput, 
 *                                                      ADCHS_DIGITAL_FILTER_SIGNIFICANT_BITS length,
 *                                                      ADCHS_DIGITAL_FILTER_OVERSAMPLE_RATIO ratio, 
 *                                                      bool intEnable);                                                Configures the Digital Filter on the High-Speed SAR ADC converter in Oversampling mode.
 * void PLIB_ADCHS_DigitalFilterEnable(ADCHS_MODULE_ID index,ADCHS_DIGITAL_FILTER_ID id);                               Enables the Digital Filter.
 * bool PLIB_ADCHS_DigitalFilterDataIsReady(ADCHS_MODULE_ID index,ADCHS_DIGITAL_FILTER_ID id);                          Used to determine if the Digital Filter has data ready.
 * int16_t PLIB_ADCHS_DigitalFilterDataGet(ADCHS_MODULE_ID index,ADCHS_DIGITAL_FILTER_ID dfltrID);                      Used to fetch the data result from the Digital Filter.
 * 
 * For DIGITAL COMPARATOR mode (comparator_2 to comparator_6):
 * void PLIB_ADCHS_DigitalComparatorSetup(  ADCHS_MODULE_ID index, 
 *                                          ADCHS_DIGITAL_COMPARATOR_ID id, 
 *                                          bool intEnable, 
 *                                          bool inBetweenOrEqual, 
 *                                          bool greaterEqualHi, 
 *                                          bool lessThanHi, 
 *                                          bool greaterEqualLo, 
 *                                          bool lessThanLo, 
 *                                          ADCHS_AN_INPUT_ID analogInput, 
 *                                          int16_t hiLimit, 
 *                                          int16_t loLimit);                                                           Configures the Digital Comparator on the High-Speed SAR ADC converter.
 * void PLIB_ADCHS_DigitalComparatorEnable(ADCHS_MODULE_ID index,ADCHS_DIGITAL_COMPARATOR_ID digComparator);            Enables the specified digital comparator.
 * bool PLIB_ADCHS_DigitalComparatorEventHasOccurred(ADCHS_MODULE_ID index,ADCHS_DIGITAL_COMPARATOR_ID id);             Returns the status of the selected digital comparator.
 * 
 * For CVD mode (with comparator_1):
 * void PLIB_ADCHS_CVDSetup(ADCHS_MODULE_ID index, 
 *                          ADCHS_CVD_CAPACITOR capSel, 
 *                          bool inBetweenOrEqual, 
 *                          bool greaterEqualHi, 
 *                          bool lessThanHi, 
 *                          bool greaterEqualLo, 
 *                          bool lessThanLo, 
 *                          ADCHS_AN_INPUT_ID inputEnable,
 *                          int16_t hiLimit, 
 *                          int16_t loLimit);                                                                           Configures the CVD related setting of ADCHS channel.
 * void PLIB_ADCHS_CVDEnable(ADCHS_MODULE_ID index);                                                                    Enables the CVD feature.
 * int16_t PLIB_ADCHS_CVDResultGet(ADCHS_MODULE_ID index);                                                              Returns a CVD result measured by an ADCHS instance.
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*Lists the possible 'index':
ADCHS_ID_0
 */
////////////////////////////////////////////////////////////////////////////////
#define adc_dont_use_CHANNEL                                    0
#define adc_use_CHANNEL                                         1

/*Channel_0 to channel_4 pins*/
#define adc_CH_0_AN0                                            ADCHS_CHANNEL_0_DEFAULT_INP_AN0
#define adc_CH_0_AN45                                           ADCHS_CHANNEL_0_ALTERNATE_INP_AN45
#define adc_CH_1_AN1                                            ADCHS_CHANNEL_1_DEFAULT_INP_AN1
#define adc_CH_1_AN46                                           ADCHS_CHANNEL_1_ALTERNATE_INP_AN46
#define adc_CH_2_AN2                                            ADCHS_CHANNEL_2_DEFAULT_INP_AN2
#define adc_CH_2_AN47                                           ADCHS_CHANNEL_2_ALTERNATE_INP_AN47
#define adc_CH_3_AN3                                            ADCHS_CHANNEL_3_DEFAULT_INP_AN3
#define adc_CH_3_AN48                                           ADCHS_CHANNEL_3_ALTERNATE_INP_AN48
#define adc_CH_4_AN4                                            ADCHS_CHANNEL_4_DEFAULT_INP_AN4
#define adc_CH_4_AN49                                           ADCHS_CHANNEL_4_ALTERNATE_INP_AN49
/*Channel_7 ENABLE/DISABLE pins*/
#define adc_CHANNEL_7_dont_use_pin                              0                                
#define adc_CHANNEL_7_use_pin                                   1 

#define adc_DONT_USE_INTERRUPT                                  false
#define adc_USE_INTERRUPT                                       true    //Interrupts never tested

#define adc_dont_use_DIGITAL_FILTER                             10
#define adc_use_DIGITAL_FILTER_1                                ADCHS_DIGITAL_FILTER_1  
#define adc_use_DIGITAL_FILTER_2                                ADCHS_DIGITAL_FILTER_2
#define adc_use_DIGITAL_FILTER_3                                ADCHS_DIGITAL_FILTER_3
#define adc_use_DIGITAL_FILTER_4                                ADCHS_DIGITAL_FILTER_4
#define adc_use_DIGITAL_FILTER_5                                ADCHS_DIGITAL_FILTER_5
#define adc_use_DIGITAL_FILTER_6                                ADCHS_DIGITAL_FILTER_6

#define adc_resolution_12_bits                                  10
#define adc_resolution_13_bits                                  ADCHS_DIGITAL_FILTER_OVERSAMPLE_RATIO_4X
#define adc_resolution_14_bits                                  ADCHS_DIGITAL_FILTER_OVERSAMPLE_RATIO_16X
#define adc_resolution_15_bits                                  ADCHS_DIGITAL_FILTER_OVERSAMPLE_RATIO_64X
#define adc_resolution_16_bits                                  ADCHS_DIGITAL_FILTER_OVERSAMPLE_RATIO_256X

#define adc_dont_use_DIGITAL_COMPARATOR                         10
#define adc_use_DIGITAL_COMPARATOR_1                            ADCHS_DIGITAL_COMPARATOR_1  //Save to CVD mode
#define adc_use_DIGITAL_COMPARATOR_2                            ADCHS_DIGITAL_COMPARATOR_2
#define adc_use_DIGITAL_COMPARATOR_3                            ADCHS_DIGITAL_COMPARATOR_3
#define adc_use_DIGITAL_COMPARATOR_4                            ADCHS_DIGITAL_COMPARATOR_4
#define adc_use_DIGITAL_COMPARATOR_5                            ADCHS_DIGITAL_COMPARATOR_5
#define adc_use_DIGITAL_COMPARATOR_6                            ADCHS_DIGITAL_COMPARATOR_6

#define adc_DIGITAL_COMPARATOR_event_between_low_and_high       1
#define adc_DIGITAL_COMPARATOR_event_greater_or_equal_to_high   2
#define adc_DIGITAL_COMPARATOR_event_less_than_high             3
#define adc_DIGITAL_COMPARATOR_event_greater_or_equal_to_low    4
#define adc_DIGITAL_COMPARATOR_event_less_than_low              5

#define adc_dont_use_TURBO_MODE                                 0
#define adc_use_TURBO_MODE                                      1

#define adc_dont_use_CVD_mode                                   0
#define adc_use_CVD_mode                                        1

#define adc_CVD_MODE_event_between_low_and_high                 1
#define adc_CVD_MODE_event_greater_or_equal_to_high             2
#define adc_CVD_MODE_event_less_than_high                       3
#define adc_CVD_MODE_event_greater_or_equal_to_low              4
#define adc_CVD_MODE_event_less_than_low                        5

unsigned char cvd_flag=0;                                       //Sign if we use or not the CVD mode

/*For reading the value*/
#define adc_dont_check                                          10
////////////////////////////////////////////////////////////////////////////////
unsigned int adc_value; //When digital comparator + digital filter are used, it's keep the digital filter/adc value
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_ADC(void);
void PIC32MZ2048EFM100_ADC_SET_digital_filter(unsigned long ANx_pin,unsigned long digital_filter,unsigned long resolution,unsigned long use_int);
void PIC32MZ2048EFM100_ADC_SET_digital_comparator(unsigned long ANx_pin,unsigned long digital_comparator,unsigned int limit_high,unsigned int limit_low,unsigned long use_int,unsigned char event);
void PIC32MZ2048EFM100_ADC_SET_turbo_mode(unsigned char use_or_not,unsigned long master,unsigned long slave);
void PIC32MZ2048EFM100_ADC_SET_cvd_mode(unsigned long ANx_pin,unsigned char use_or_not,unsigned long capacitor,unsigned int limit_high,unsigned int limit_low,unsigned char event);
void PIC32MZ2048EFM100_ADC_CHANNEL_ENABLE(unsigned long channel);
unsigned int PIC32MZ2048EFM100_ADC_READ_VALUE(unsigned long ANx_pin,unsigned long digital_filter,unsigned long digital_comparator);
unsigned char PIC32MZ2048EFM100_ADC_check_CVD_pins(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_ADC(void)
{
    /*
     * Don't forget to change the mode of used pins here to 'analog input' on "PIC32MZ2048EFM100 PORTS.h"!
     */   
    PLIB_ADCHS_Disable(ADCHS_ID_0); 
    
    /*Configure the ADC in general*/
    PLIB_ADCHS_Setup
            (   ADCHS_ID_0,
                ADCHS_VREF_AVDD_AVSS, // AVDD and AVSS as reference
                ADCHS_CHARGEPUMP_DISABLE, // No charge pump
                ADCHS_OUTPUT_DATA_FORMAT_INTEGER, // Use 'unsigned int' format
                ADC_on_IDLE, //Operation on idle (this option is configure in "PIC32MZ2048EFM144 POWER_MODES.h")
                ADCHS_FAST_SYNC_SYSTEM_CLOCK_ENABLE, // Enable Fast synchronous system clock
                ADCHS_FAST_SYNC_PERIPHERAL_CLOCK_DISABLE, // Disable Fast synchronous peripheral clock
                ADCHS_INTERRUPT_BIT_SHIFT_LEFT_0_BITS, // vector shift unused, interrupt not used
                0, // vector base address unused, interrupt not used
                ADCHS_CLOCK_SOURCE_SYSCLK, // SYSCLK is the clock source
                1, // TQ = 1/SYSCLK * 2
                ADCHS_WARMUP_CLOCK_32 // Warm-up time = 32 clocks
            ); 
    
    /*************************************************************CHANNEL_0*************************************************************/
    #define adc_CHANNEL_0           adc_dont_use_CHANNEL
    #define adc_CHANNEL_0_ANx_pin   adc_CH_0_AN45 
    
    if(adc_CHANNEL_0==adc_use_CHANNEL)
    {    
        /*Configure the channel*/
        PLIB_ADCHS_ChannelSetup(ADCHS_ID_0,ADCHS_CHANNEL_0,ADCHS_DATA_RESOLUTION_12BIT,
                1, //Clock divider bit is, TAD0 = 2 * TQ
                1, //Sample time is 3 * TAD
                ADCHS_EARLY_INTERRUPT_PRIOR_CLOCK_1); // 1 clock early interrupt (ignored, interrupt not used)       
        /*Configure the synchronous sampling for Channel*/
        if(false==PLIB_ADCHS_ChannelTriggerSampleSelect(ADCHS_ID_0,ADCHS_CHANNEL_0,ADCHS_CHANNEL_SYNC_SAMPLING)){while(1);}   //If error has occurred, stay here      
        if(false==PLIB_ADCHS_ChannelInputSelect(ADCHS_ID_0,ADCHS_CHANNEL_0,adc_CHANNEL_0_ANx_pin)){while(1);}   //If error has occurred, stay here 
        /*Select input mode+trigger*/
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN0,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN0);
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN0,ADCHS_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN0,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN0,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
    }
    /*************************************************************CHANNEL_1*************************************************************/
    #define adc_CHANNEL_1           adc_dont_use_CHANNEL
    #define adc_CHANNEL_1_ANx_pin   adc_CH_1_AN46 
    
    if(adc_CHANNEL_1==adc_use_CHANNEL)
    {    
        /*Configure the channel*/
        PLIB_ADCHS_ChannelSetup(ADCHS_ID_0,ADCHS_CHANNEL_1,ADCHS_DATA_RESOLUTION_12BIT,
                1, //Clock divider bit is, TAD0 = 2 * TQ
                1, //Sample time is 3 * TAD
                ADCHS_EARLY_INTERRUPT_PRIOR_CLOCK_1); // 1 clock early interrupt (ignored, interrupt not used)       
        /*Configure the synchronous sampling for Channel*/
        if(false==PLIB_ADCHS_ChannelTriggerSampleSelect(ADCHS_ID_0,ADCHS_CHANNEL_1,ADCHS_CHANNEL_SYNC_SAMPLING)){while(1);}   //If error has occurred, stay here      
        if(false==PLIB_ADCHS_ChannelInputSelect(ADCHS_ID_0,ADCHS_CHANNEL_1,adc_CHANNEL_1_ANx_pin)){while(1);}   //If error has occurred, stay here 
        /*Select input mode+trigger*/
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN1,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN1);
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN1,ADCHS_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN1,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN1,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
    }
    /*************************************************************CHANNEL_2*************************************************************/
    #define adc_CHANNEL_2           adc_dont_use_CHANNEL
    #define adc_CHANNEL_2_ANx_pin   adc_CH_2_AN2 
    
    if(adc_CHANNEL_2==adc_use_CHANNEL)
    {    
        /*Configure the channel*/
        PLIB_ADCHS_ChannelSetup(ADCHS_ID_0,ADCHS_CHANNEL_2,ADCHS_DATA_RESOLUTION_12BIT,
                1, //Clock divider bit is, TAD0 = 2 * TQ
                1, //Sample time is 3 * TAD
                ADCHS_EARLY_INTERRUPT_PRIOR_CLOCK_1); // 1 clock early interrupt (ignored, interrupt not used)       
        /*Configure the synchronous sampling for Channel*/
        if(false==PLIB_ADCHS_ChannelTriggerSampleSelect(ADCHS_ID_0,ADCHS_CHANNEL_2,ADCHS_CHANNEL_SYNC_SAMPLING)){while(1);}   //If error has occurred, stay here      
        if(false==PLIB_ADCHS_ChannelInputSelect(ADCHS_ID_0,ADCHS_CHANNEL_2,adc_CHANNEL_2_ANx_pin)){while(1);}   //If error has occurred, stay here 
        /*Select input mode+trigger*/
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN2,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN2);
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN2,ADCHS_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN2,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN2,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
    }
    /*************************************************************CHANNEL_3*************************************************************/
    #define adc_CHANNEL_3           adc_dont_use_CHANNEL
    #define adc_CHANNEL_3_ANx_pin   adc_CH_3_AN3 
    
    if(adc_CHANNEL_3==adc_use_CHANNEL)
    {    
        /*Configure the channel*/
        PLIB_ADCHS_ChannelSetup(ADCHS_ID_0,ADCHS_CHANNEL_3,ADCHS_DATA_RESOLUTION_12BIT,
                1, //Clock divider bit is, TAD0 = 2 * TQ
                1, //Sample time is 3 * TAD
                ADCHS_EARLY_INTERRUPT_PRIOR_CLOCK_1); // 1 clock early interrupt (ignored, interrupt not used)       
        /*Configure the synchronous sampling for Channel*/
        if(false==PLIB_ADCHS_ChannelTriggerSampleSelect(ADCHS_ID_0,ADCHS_CHANNEL_3,ADCHS_CHANNEL_SYNC_SAMPLING)){while(1);}   //If error has occurred, stay here      
        if(false==PLIB_ADCHS_ChannelInputSelect(ADCHS_ID_0,ADCHS_CHANNEL_3,adc_CHANNEL_3_ANx_pin)){while(1);}   //If error has occurred, stay here 
        /*Select input mode+trigger*/
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN3,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN3);
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN3,ADCHS_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN3,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN3,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
    }
    /*************************************************************CHANNEL_4*************************************************************/
    #define adc_CHANNEL_4           adc_dont_use_CHANNEL
    #define adc_CHANNEL_4_ANx_pin   adc_CH_4_AN4 
    
    if(adc_CHANNEL_4==adc_use_CHANNEL)
    {    
        /*Configure the channel*/
        PLIB_ADCHS_ChannelSetup(ADCHS_ID_0,ADCHS_CHANNEL_4,ADCHS_DATA_RESOLUTION_12BIT,
                1, //Clock divider bit is, TAD0 = 2 * TQ
                1, //Sample time is 3 * TAD
                ADCHS_EARLY_INTERRUPT_PRIOR_CLOCK_1); // 1 clock early interrupt (ignored, interrupt not used)       
        /*Configure the synchronous sampling for Channel*/
        if(false==PLIB_ADCHS_ChannelTriggerSampleSelect(ADCHS_ID_0,ADCHS_CHANNEL_4,ADCHS_CHANNEL_SYNC_SAMPLING)){while(1);}   //If error has occurred, stay here      
        if(false==PLIB_ADCHS_ChannelInputSelect(ADCHS_ID_0,ADCHS_CHANNEL_4,adc_CHANNEL_4_ANx_pin)){while(1);}   //If error has occurred, stay here 
        /*Select input mode+trigger*/
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN4,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN4);
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN4,ADCHS_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN4,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN4,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
    }    

    /***********************************************************************************************************************************/ 
    
    /*
     * TURBO mode: 
     * Disable digital comparator and digital filter for the selected channels! (both will slow the speed of getting the value).
     * Short the two inputs (master+slave) to present the same input signal to both master and slave for sampling and conversion.
     */
    PIC32MZ2048EFM100_ADC_SET_turbo_mode(adc_dont_use_TURBO_MODE,ADCHS_CHANNEL_2,ADCHS_CHANNEL_3);    
    
    /*************************************************************CHANNEL_7*************************************************************/    
    #define adc_CHANNEL_7           adc_use_CHANNEL
    
    if(adc_CHANNEL_7==adc_use_CHANNEL)    
    { 
        /*Configure the channel*/
        PLIB_ADCHS_ChannelSetup(ADCHS_ID_0,ADCHS_CHANNEL_7,ADCHS_DATA_RESOLUTION_12BIT,
                1, //Clock divider bit is, TAD0 = 2 * TQ
                1, //Sample time is 3 * TAD
                ADCHS_EARLY_INTERRUPT_PRIOR_CLOCK_1); // 1 clock early interrupt (ignored, interrupt not used)         
    } 
    /*We are always using 'SCAN mode'*/
    /*CLASS 2 - at least one of this pins from AN5-AN11 must to be configure to start the 'scan'! (AN6 (RB11) -my choice)*/
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN5       adc_CHANNEL_7_use_pin
    if(adc_CHANNEL_7_AN5==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSetup(ADCHS_ID_0,ADCHS_AN5,ADCHS_SCAN_TRIGGER_SENSITIVE_EDGE,ADCHS_SCAN_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN5,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN5,ADCHS_TRIGGER_SOURCE_SCAN);        
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN5);
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN5,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN5,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN5,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN6       adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN6==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSetup(ADCHS_ID_0,ADCHS_AN6,ADCHS_SCAN_TRIGGER_SENSITIVE_EDGE,ADCHS_SCAN_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN6,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN6,ADCHS_TRIGGER_SOURCE_SCAN);        
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN6);
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN6,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN6,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN6,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN7       adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN7==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSetup(ADCHS_ID_0,ADCHS_AN7,ADCHS_SCAN_TRIGGER_SENSITIVE_EDGE,ADCHS_SCAN_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN7,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN7,ADCHS_TRIGGER_SOURCE_SCAN);        
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN7);
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN7,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN7,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN7,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN8       adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN8==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSetup(ADCHS_ID_0,ADCHS_AN8,ADCHS_SCAN_TRIGGER_SENSITIVE_EDGE,ADCHS_SCAN_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN8,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN8,ADCHS_TRIGGER_SOURCE_SCAN);        
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN8);
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN8,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN8,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN8,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN9       adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN9==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSetup(ADCHS_ID_0,ADCHS_AN9,ADCHS_SCAN_TRIGGER_SENSITIVE_EDGE,ADCHS_SCAN_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN9,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN9,ADCHS_TRIGGER_SOURCE_SCAN);        
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN9);
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN9,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN9,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN9,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN10      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN10==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSetup(ADCHS_ID_0,ADCHS_AN10,ADCHS_SCAN_TRIGGER_SENSITIVE_EDGE,ADCHS_SCAN_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN10,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN10,ADCHS_TRIGGER_SOURCE_SCAN);        
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN10);
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN10,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN10,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN10,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN11      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN11==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSetup(ADCHS_ID_0,ADCHS_AN11,ADCHS_SCAN_TRIGGER_SENSITIVE_EDGE,ADCHS_SCAN_TRIGGER_SOURCE_GLOBAL_SOFTWARE_EDGE);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN11,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PLIB_ADCHS_AnalogInputTriggerSourceSelect(ADCHS_ID_0,ADCHS_CLASS12_AN11,ADCHS_TRIGGER_SOURCE_SCAN);        
        PLIB_ADCHS_AnalogInputEdgeTriggerSet(ADCHS_ID_0,ADCHS_CLASS12_AN11);
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN11,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN11,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN11,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN12      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN12==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN12);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN12,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN12,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN12,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN12,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN13      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN13==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN13);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN13,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN13,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN13,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN13,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN14      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN14==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN14);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN14,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN14,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN14,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN14,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN15      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN15==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN15);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN15,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN15,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN15,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN15,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN16      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN16==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN16);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN16,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN16,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN16,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN16,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN17      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN17==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN17);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN17,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN17,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN17,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN17,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN18      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN18==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN18);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN18,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN18,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN18,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN18,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN19      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN19==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN19);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN19,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN19,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN19,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN19,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN20      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN20==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN20);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN20,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN20,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN20,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN20,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN21      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN21==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN21);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN21,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN21,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN21,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN21,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN22      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN22==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN22);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN22,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN22,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN22,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN22,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN23      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN23==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN23);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN23,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN23,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN23,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN23,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN24      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN24==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN24);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN24,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN24,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN24,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN24,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN25      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN25==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN25);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN25,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN25,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN25,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN25,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }    
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN26      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN26==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN26);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN26,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN26,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN26,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN26,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }    
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN27      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN27==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN27);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN27,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN27,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN27,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN27,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }    
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN28      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN28==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN28);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN28,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN28,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN28,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN28,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }    
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN29      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN29==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN29);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN29,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN29,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN29,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN29,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }    
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN30      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN30==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN30);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN30,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN30,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN30,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN30,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }    
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN31      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN31==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN31);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN31,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_digital_filter(ADCHS_AN31,adc_dont_use_DIGITAL_FILTER,adc_resolution_12_bits,adc_DONT_USE_INTERRUPT);
        PIC32MZ2048EFM100_ADC_SET_digital_comparator(ADCHS_AN31,adc_dont_use_DIGITAL_COMPARATOR,0x0CCD,0x0333,adc_DONT_USE_INTERRUPT,adc_DIGITAL_COMPARATOR_event_between_low_and_high);
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN31,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }    
    /*CLASS 3 - digital filter and digital comparator are unused (except comparator_1 for cvd mode)*/ 
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN32      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN32==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN32);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN32,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN32,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }        
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN33      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN33==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN33);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN33,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN33,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }  
    //////////////////////////////////////////////////////////
    #define adc_CHANNEL_7_AN34      adc_CHANNEL_7_dont_use_pin
    if(adc_CHANNEL_7_AN34==adc_CHANNEL_7_use_pin)
    {
        PLIB_ADCHS_AnalogInputScanSelect(ADCHS_ID_0,ADCHS_AN34);
        PLIB_ADCHS_AnalogInputModeSelect(ADCHS_ID_0,ADCHS_AN34,ADCHS_INPUT_MODE_SINGLE_ENDED_UNIPOLAR);//Select input mode
        PIC32MZ2048EFM100_ADC_SET_cvd_mode(ADCHS_AN34,adc_dont_use_CVD_mode,ADCHS_CVD_CAPACITOR_5PF,0x0CCD,0x0333,adc_CVD_MODE_event_between_low_and_high);
    }           
    /***********************************************************************************************************************************/ 
    
    if(adc_CHANNEL_7==adc_use_CHANNEL && cvd_flag==1)
    {
        //Enable the digital comparator-1, since CVD works with comparator_1
        PLIB_ADCHS_DigitalComparatorEnable(ADCHS_ID_0,ADCHS_DIGITAL_COMPARATOR_1);
        PLIB_ADCHS_CVDEnable(ADCHS_ID_0);//Enable CVD mode   
    }  
    
    PLIB_ADCHS_Enable(ADCHS_ID_0);// Enable ADC
    while(!PLIB_ADCHS_VREFIsReady(ADCHS_ID_0));// Check VREF to be ready       
    while(PLIB_ADCHS_VREFFaultHasOccurred(ADCHS_ID_0));// Check for VREF Fault
    /*Enable each channel*/    
    if(adc_CHANNEL_0==adc_use_CHANNEL){PIC32MZ2048EFM100_ADC_CHANNEL_ENABLE(ADCHS_CHANNEL_0);} 
    if(adc_CHANNEL_1==adc_use_CHANNEL){PIC32MZ2048EFM100_ADC_CHANNEL_ENABLE(ADCHS_CHANNEL_1);}
    if(adc_CHANNEL_2==adc_use_CHANNEL){PIC32MZ2048EFM100_ADC_CHANNEL_ENABLE(ADCHS_CHANNEL_2);} 
    if(adc_CHANNEL_3==adc_use_CHANNEL){PIC32MZ2048EFM100_ADC_CHANNEL_ENABLE(ADCHS_CHANNEL_3);} 
    if(adc_CHANNEL_4==adc_use_CHANNEL){PIC32MZ2048EFM100_ADC_CHANNEL_ENABLE(ADCHS_CHANNEL_4);}
    if(adc_CHANNEL_7==adc_use_CHANNEL){PIC32MZ2048EFM100_ADC_CHANNEL_ENABLE(ADCHS_CHANNEL_7);}     
       
    /*NOW THE ADC IS READY*/   
}    
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MZ2048EFM100_ADC_SET_digital_filter(unsigned long ANx_pin,unsigned long digital_filter,unsigned long resolution,unsigned long use_int)
{
    if(digital_filter!=adc_dont_use_DIGITAL_FILTER)
    {
        PLIB_ADCHS_DigitalFilterOversamplingModeSetup(ADCHS_ID_0,digital_filter,ANx_pin,ADCHS_DIGITAL_FILTER_SIGNIFICANT_ALL_16BITS,resolution,use_int);//16 bits significant 
        PLIB_ADCHS_DigitalFilterEnable(ADCHS_ID_0,digital_filter);//Enable digital filter  
    }
}
void PIC32MZ2048EFM100_ADC_SET_digital_comparator(unsigned long ANx_pin,unsigned long digital_comparator,unsigned int limit_high,unsigned int limit_low,unsigned long use_int,unsigned char event)
{
    if(digital_comparator!=adc_dont_use_DIGITAL_COMPARATOR)
    {
        switch(event)
        {
            case adc_DIGITAL_COMPARATOR_event_between_low_and_high:
                PLIB_ADCHS_DigitalComparatorSetup(ADCHS_ID_0,digital_comparator,use_int,true,false,false,false,false,ANx_pin,limit_high,limit_low); break;
            case adc_DIGITAL_COMPARATOR_event_greater_or_equal_to_high:
                PLIB_ADCHS_DigitalComparatorSetup(ADCHS_ID_0,digital_comparator,use_int,false,true,false,false,false,ANx_pin,limit_high,limit_low); break;
            case adc_DIGITAL_COMPARATOR_event_less_than_high:
                PLIB_ADCHS_DigitalComparatorSetup(ADCHS_ID_0,digital_comparator,use_int,false,false,true,false,false,ANx_pin,limit_high,limit_low); break;
            case adc_DIGITAL_COMPARATOR_event_greater_or_equal_to_low :
                PLIB_ADCHS_DigitalComparatorSetup(ADCHS_ID_0,digital_comparator,use_int,false,false,false,true,false,ANx_pin,limit_high,limit_low); break;
            case adc_DIGITAL_COMPARATOR_event_less_than_low:
                PLIB_ADCHS_DigitalComparatorSetup(ADCHS_ID_0,digital_comparator,use_int,false,false,false,false,true,ANx_pin,limit_high,limit_low); break;               
        }
        
        PLIB_ADCHS_DigitalComparatorEnable(ADCHS_ID_0,digital_comparator); //Enable the digital comparator
    }   
}
void PIC32MZ2048EFM100_ADC_SET_turbo_mode(unsigned char use_or_not,unsigned long master,unsigned long slave)
{
    if(use_or_not==adc_use_TURBO_MODE)
    {
        //Configure the ADC with the MASTER channel and SLAVE channel
        if(!PLIB_ADCHS_TurboModeChannelSelect(ADCHS_ID_0,master,slave))
        {
            while(1);   //Error has occurred, stay here
        }
        PLIB_ADCHS_TurboModeEnable(ADCHS_ID_0);//Enable Turbo mode
        if(PLIB_ADCHS_TurboModeErrorHasOccurred(ADCHS_ID_0))//Check for Turbo mode error
        {
            while(1);   //Error has occurred, stay here
        } 
    }
}
void PIC32MZ2048EFM100_ADC_SET_cvd_mode(unsigned long ANx_pin,unsigned char use_or_not,unsigned long capacitor,unsigned int limit_high,unsigned int limit_low,unsigned char event)
{
    if(use_or_not==adc_use_CVD_mode)
    {
        cvd_flag=1; //Sign that we use CVD mode
                                    
        switch(event)
        {
            case adc_CVD_MODE_event_between_low_and_high:
                PLIB_ADCHS_CVDSetup(ADCHS_ID_0,capacitor,true,false,false,false,false,ANx_pin,limit_high,limit_low);    break;
            case adc_CVD_MODE_event_greater_or_equal_to_high:
                PLIB_ADCHS_CVDSetup(ADCHS_ID_0,capacitor,false,true,false,false,false,ANx_pin,limit_high,limit_low);    break;                
            case adc_CVD_MODE_event_less_than_high:
                PLIB_ADCHS_CVDSetup(ADCHS_ID_0,capacitor,false,false,true,false,false,ANx_pin,limit_high,limit_low);    break;                
            case adc_CVD_MODE_event_greater_or_equal_to_low:
                PLIB_ADCHS_CVDSetup(ADCHS_ID_0,capacitor,false,false,false,true,false,ANx_pin,limit_high,limit_low);    break;                
            case adc_CVD_MODE_event_less_than_low: 
                PLIB_ADCHS_CVDSetup(ADCHS_ID_0,capacitor,false,false,false,false,true,ANx_pin,limit_high,limit_low);    break;                
        }
    }
}
void PIC32MZ2048EFM100_ADC_CHANNEL_ENABLE(unsigned long channel)
{
    PLIB_ADCHS_ChannelAnalogFeatureEnable(ADCHS_ID_0,channel);//Enable analog circuit for channel 
    while(!PLIB_ADCHS_ChannelIsReady(ADCHS_ID_0,channel));//Wait for the channel to be ready (warm-up)
    PLIB_ADCHS_ChannelDigitalFeatureEnable(ADCHS_ID_0,channel);  //Enable digital circuit for channel       
}
unsigned int PIC32MZ2048EFM100_ADC_READ_VALUE(unsigned long ANx_pin,unsigned long digital_filter,unsigned long digital_comparator)
{
    /*
     * For 'ANx_pin':
     * 'ADCHS_AN0' - for channel_0 (AN0/AN45)
     * 'ADCHS_AN1' - for channel_1 (AN1/AN46)
     * 'ADCHS_AN2' - for channel_2 (AN2/AN47)
     * 'ADCHS_AN3' - for channel_3 (AN3/AN48)
     * 'ADCHS_AN4' - for channel_4 (AN4/AN49)
     * 'ADCHS_AN5' to 'ADCHS_AN42' for channel_7
     * 
     * For TURBO mode:
     * Read ANx MASTER! 
     * 
     * For 'digital_filter':
     * ADCHS_DIGITAL_FILTER_1
     * ADCHS_DIGITAL_FILTER_2
     * ADCHS_DIGITAL_FILTER_3
     * ADCHS_DIGITAL_FILTER_4
     * ADCHS_DIGITAL_FILTER_5
     * ADCHS_DIGITAL_FILTER_6 
     * 
     * For 'digital_comparator':
     * ADCHS_DIGITAL_COMPARATOR_1  //Save to CVD mode
     * ADCHS_DIGITAL_COMPARATOR_2
     * ADCHS_DIGITAL_COMPARATOR_3
     * ADCHS_DIGITAL_COMPARATOR_4
     * ADCHS_DIGITAL_COMPARATOR_5
     * ADCHS_DIGITAL_COMPARATOR_6
     */
    unsigned int data,i;
    
    //Enable global software trigger
    PLIB_ADCHS_GlobalSoftwareTriggerEnable(ADCHS_ID_0);
    //Wait for conversion complete
    
    /*Read DIGITAL FILTER value*/
    if(digital_filter!=adc_dont_check)
    {
        while(!PLIB_ADCHS_DigitalFilterDataIsReady(ADCHS_ID_0,digital_filter));
        data=PLIB_ADCHS_DigitalFilterDataGet(ADCHS_ID_0,digital_filter);
        i=(data>>15);  //Check bit no.15 (MSB), if '0' - the data is 0 to 32768, if '1' - the data is 32769 to 65536
        if(i>0x30)
        {
            data=data+65536;
        }
    }
    /*Read value for all other modes*/    
    else
    {
        while(!PLIB_ADCHS_AnalogInputDataIsReady(ADCHS_ID_0,ANx_pin)); 
        data=PLIB_ADCHS_AnalogInputResultGet(ADCHS_ID_0,ANx_pin);
    }
    
    /*Check DIGITAL COMPARATOR*/
    if(digital_comparator!=adc_dont_check)
    {
        adc_value=data; //When digital comparator + digital filter are used, it's keep the digital filter/adc value
        
        if(PLIB_ADCHS_DigitalComparatorEventHasOccurred(ADCHS_ID_0,digital_comparator))
        {
            data=1;
        }
        else
        {
            data=0;
        }
    }
    
    return data;
}
unsigned char PIC32MZ2048EFM100_ADC_check_CVD_pins(void)
{
    unsigned char pin_touch=0;
    
    //Enable global software trigger
    PLIB_ADCHS_GlobalSoftwareTriggerEnable(ADCHS_ID_0);
    //Check if there is touch event sensed by CVD + comparator
    if(PLIB_ADCHS_DigitalComparatorEventHasOccurred(ADCHS_ID_0,ADCHS_DIGITAL_COMPARATOR_1))
    {
        switch(PLIB_ADCHS_DigitalComparatorAnalogInputGet(ADCHS_ID_0,ADCHS_DIGITAL_COMPARATOR_1))
        {
            case ADCHS_AN5:  pin_touch=5;    break;
            case ADCHS_AN6:  pin_touch=6;    break;
            case ADCHS_AN7:  pin_touch=7;    break;
            case ADCHS_AN8:  pin_touch=8;    break;
            case ADCHS_AN9:  pin_touch=9;    break;
            case ADCHS_AN10: pin_touch=10;   break;
            case ADCHS_AN11: pin_touch=11;   break;
            case ADCHS_AN12: pin_touch=12;   break;
            case ADCHS_AN13: pin_touch=13;   break;
            case ADCHS_AN14: pin_touch=14;   break;
            case ADCHS_AN15: pin_touch=15;   break;
            case ADCHS_AN16: pin_touch=16;   break;
            case ADCHS_AN17: pin_touch=17;   break;
            case ADCHS_AN18: pin_touch=18;   break;
            case ADCHS_AN19: pin_touch=19;   break;
            case ADCHS_AN20: pin_touch=20;   break;
            case ADCHS_AN21: pin_touch=21;   break;
            case ADCHS_AN22: pin_touch=22;   break;
            case ADCHS_AN23: pin_touch=23;   break;
            case ADCHS_AN24: pin_touch=24;   break;
            case ADCHS_AN25: pin_touch=25;   break; 
            case ADCHS_AN26: pin_touch=26;   break;
            case ADCHS_AN27: pin_touch=27;   break; 
            case ADCHS_AN28: pin_touch=28;   break;
            case ADCHS_AN29: pin_touch=29;   break;
            case ADCHS_AN30: pin_touch=30;   break;
            case ADCHS_AN31: pin_touch=31;   break;
            case ADCHS_AN32: pin_touch=32;   break;
            case ADCHS_AN33: pin_touch=33;   break; 
            case ADCHS_AN34: pin_touch=34;   break;        
        }
    }        
    
    //If no touch event sensed return '0'.
    //If touch event sensed return the ANx number. Example: AN8 -> return '8'
    return pin_touch;     
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void __ISR(_ADC_VECTOR, ipl1AUTO) _IntHandlerDrvAdc(void)
{
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PLIB_INT_VectorPrioritySet()' !*/
    
    /* Clear ADC Interrupt Flag */
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_ADC_1_DC1);
}
  

