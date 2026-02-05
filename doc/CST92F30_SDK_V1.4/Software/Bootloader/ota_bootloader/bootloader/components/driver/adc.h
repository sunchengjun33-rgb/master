/**
* @file adc.h
* @brief This file provides all the ADC firmware functions.
* Details.
*/
#ifndef __ADC__H__
#define __ADC__H__

#include "common.h"
#include "gpio.h"
#include "pwrmgr.h"
#include "rcc.h"
#include <string.h>
#include "log.h"
#include "types.h"
#include "cst92f30_btlib.h"


/**
* @def ADC register address
* @brief ADC register address.
* Details.
*/
#define ADDR_ADCC_BASE			0x40050000
#define ADDR_ADCC_ENABLE 		0x40050000
#define ADDR_ADCC_CONTROL1 		0x4005000C
#define ADDR_ADCC_CONTROL2 		0x40050010
#define ADDR_ADCC_CONTROL3 		0x40050014
#define ADDR_ADCC_CONTROL4 		0x40050018
#define ADDR_ADCC_INT_MASK 		0x40050034
#define ADDR_ADCC_INT_CLEAR 	0x40050038
#define ADDR_ADCC_INT_STATUS 	0x4005003C
#define ADDR_ADCC_MEM_CH0 		0x40050400
#define ADDR_ADCC_MEM_CH1 		0x40050480
#define ADDR_ADCC_MEM_CH2 		0x40050500
#define ADDR_ADCC_MEM_CH3 		0x40050580
#define ADDR_ADCC_MEM_CH4 		0x40050600
#define ADDR_ADCC_MEM_CH5 		0x40050680
#define ADDR_ADCC_MEM_CH6 		0x40050700
#define ADDR_ADCC_MEM_CH7 		0x40050780
#define ADDR_ADCC_MEM_VOICE 	0x40050800

#define ADDR_ADCC_IO_CONTROL 	0x4000F020
#define ADDR_PCRM_CLK_SEL 		0x4000F03C
#define ADDR_PCRM_CLK_CNTROL0 	0x4000F040
#define ADDR_PCRM_CLK_CNTROL1 	0x4000F044
#define ADDR_PCRM_ANALOG_CTL 	0x4000F048
#define ADDR_CHANNEL_CTL0 		0x4000F06C
#define ADDR_CHANNEL_CTL1 		0x4000F070
#define ADDR_CHANNEL_CTL2 		0x4000F074
#define ADDR_CHANNEL_CTL3 		0x4000F078
#define ADDR_CHANNEL_CTL4 		0x4000F07C

/**
* @def ADC register operation
* @brief ADC register read or write.
* Details.
*/
#define REG_ADCC_BASE 		    (*((volatile unsigned int *)(ADDR_ADCC_BASE)))
#define REG_ADCC_ENABLE 	    (*((volatile unsigned int *)(ADDR_ADCC_ENABLE)))
#define REG_ADCC_CONTROL1 	    (*((volatile unsigned int *)(ADDR_ADCC_CONTROL1)))
#define REG_ADCC_CONTROL2 	    (*((volatile unsigned int *)(ADDR_ADCC_CONTROL2)))
#define REG_ADCC_CONTROL3 	    (*((volatile unsigned int *)(ADDR_ADCC_CONTROL3)))
#define REG_ADCC_CONTROL4 	    (*((volatile unsigned int *)(ADDR_ADCC_CONTROL4)))
#define REG_ADCC_INT_MASK 	    (*((volatile unsigned int *)(ADDR_ADCC_INT_MASK)))
#define REG_ADCC_INT_CLEAR 	    (*((volatile unsigned int *)(ADDR_ADCC_INT_CLEAR)))
#define REG_ADCC_INT_STATUS     (*((volatile unsigned int *)(ADDR_ADCC_INT_STATUS)))
#define REG_ADCC_MEM_CH0 	    (*((volatile unsigned int *)(ADDR_ADCC_MEM_CH0)))
#define REG_ADCC_MEM_CH1 	    (*((volatile unsigned int *)(ADDR_ADCC_MEM_CH1)))
#define REG_ADCC_MEM_CH2 	    (*((volatile unsigned int *)(ADDR_ADCC_MEM_CH2)))
#define REG_ADCC_MEM_CH3 	    (*((volatile unsigned int *)(ADDR_ADCC_MEM_CH3)))
#define REG_ADCC_MEM_CH4 	    (*((volatile unsigned int *)(ADDR_ADCC_MEM_CH4)))
#define REG_ADCC_MEM_CH5 	    (*((volatile unsigned int *)(ADDR_ADCC_MEM_CH5)))
#define REG_ADCC_MEM_CH6 	    (*((volatile unsigned int *)(ADDR_ADCC_MEM_CH6)))
#define REG_ADCC_MEM_CH7 	    (*((volatile unsigned int *)(ADDR_ADCC_MEM_CH7)))
#define REG_ADCC_MEM_VOICE 	    (*((volatile unsigned int *)(ADDR_ADCC_MEM_VOICE)))

#define REG_ADDC_IO_CONTROL 	(*((volatile unsigned int *)(ADDR_ADCC_IO_CONTROL)))
#define REG_PCRM_CLK_SEL 		(*((volatile unsigned int *)(ADDR_PCRM_CLK_SEL)))
#define REG_PCRM_CLK_CNTROL0 	(*((volatile unsigned int *)(ADDR_PCRM_CLK_CNTROL0)))
#define REG_PCRM_CLK_CNTROL1 	(*((volatile unsigned int *)(ADDR_PCRM_CLK_CNTROL1)))
#define REG_PCRM_ANALOG_CTL 	(*((volatile unsigned int *)(ADDR_PCRM_ANALOG_CTL)))
#define REG_CHANNEL_CTL0 		(*((volatile unsigned int *)(ADDR_CHANNEL_CTL0)))
#define REG_CHANNEL_CTL1 		(*((volatile unsigned int *)(ADDR_CHANNEL_CTL1)))
#define REG_CHANNEL_CTL2 		(*((volatile unsigned int *)(ADDR_CHANNEL_CTL2)))
#define REG_CHANNEL_CTL3 		(*((volatile unsigned int *)(ADDR_CHANNEL_CTL3)))
#define REG_CHANNEL_CTL4 		(*((volatile unsigned int *)(ADDR_CHANNEL_CTL4)))

/**
* @def ENABLE_ADC_INT
* @brief open adc interrupt.
* Details.
*/
#define ENABLE_ADC_INT() 	    REG_ADCC_INT_MASK |= 0x000001ff

/**
* @def DISABLE_ADC_INT
* @brief close adc interrupt.
* Details.
*/
#define DISABLE_ADC_INT() 	    REG_ADCC_INT_MASK &= 0xfffffe00

/**
* @def CLEAR_ADC_INT
* @brief Clear the ADC interrupt flag bit.
* Details.
*/
#define CLEAR_ADC_INT(n) 	    REG_ADCC_INT_CLEAR |= BIT(n)

/**
* @enum AdcChannel_t
* @brief ADC channel
*/
typedef enum
{
	ADC_CH_PGA   = 0,	//!< PGA channel, it's not supported now
	ADC_CH_TPS   = 1, 	//!< tempsensor channel, it's not supported now
	ADC_CH1P_P12 = 2,
	ADC_CH1DIFF  = 2,  	//!< channel1 positive
	ADC_CH1N_P11 = 3, 	//!< channel1 negative
	ADC_CH2P_P14 = 4,
	ADC_CH2DIFF  = 4,  	//!< channel2 positive
	ADC_CH2N_P13 = 5, 	//!< channel2 negative
	ADC_CH3P_P20 = 6,
	ADC_CH3DIFF  = 6,  	//!< channel3 positive
	ADC_CH3N_P15 = 7, 	//!< channel3 negative
	ADC_CH_VOICE = 8, 	//!< voice, it's not supported now
	
	ADC_CH_MAX   = 9,
} AdcChannel_t;

/**
* @struct AdcEvt_t
* @brief adc event
*/
typedef struct
{
	AdcChannel_t ch;		//!< adc channel
	uint16_t *adcValue;		//!< adc value buffer
	uint8_t size;			//!< adc value buffer size
} AdcEvt_t;

/**
* @struct pfnAdcHdlCB_t
* @brief adc interrupt handle
*/
typedef void (*pfnAdcHdlCB_t)(AdcEvt_t *Evt);

/**
* @struct AdcCfg_t
* @brief adc config item
*/
typedef struct
{
	bool isContinue;				//!< continuous test flag
	bool isDifferential;			//!< adc differential input
	bool isHighResolution;  		//!< high resolution for adc sampling.when is true, the adc is working in bypass mode(0 < Vin < 1V, Rin > 1Mohm),  
									//!< otherwise the adc is working in attenuation mode(0 < Vin < VDD, Rin = 18.28Kohm).
	pfnAdcHdlCB_t evtHdlCB;			//!< adc interrupt event callback handler, it's valid when adc work mode is int.
} AdcCfg_t;
	
ErrCode_t HalAdcInit(void);										//!< adc initialize
ErrCode_t HalAdcChannelConfig(AdcChannel_t ch, AdcCfg_t *cfg);	//!< adc channel config
ErrCode_t HalAdcChannelSelect(AdcChannel_t ch);					//!< select adc conversion channel.
ErrCode_t HalAdcStartConversion(void);							//!< start adc conversion, after conversion, it will generate adc interrupt
void HalAdcStopConversion(void);								//!< stop ADC conversion, if call HalAdcStartConversion, it should call this function to stop adc conversion
uint16_t HalAdcPollingGetValue(void);							//!< get adc value by polling mode, after call the function, adc will start conversion, but it can't generate adc interrupt
int32_t HalAdcCalcVoltage(AdcChannel_t ch, uint16_t adcValue, bool isHighResolution, bool isDifferential);	//!< calculate voltage by adc value.
bool HalGetAdcConvStatus(void);									//!< get adc conversion status
#endif
