/**
* @file adc.c
* @brief This file provides all the ADC firmware functions.
* @author CHIPSEA
* @version V0.0.1
* @date 2019.1.28
* @details
* @copyright CHIPSEA
* @note
*/
#include "cst92f30.h"
#include "app_config.h"
#include "adc.h"

#define MAX_ADC_SAMPLE_SIZE 32		//when finish sample 32 points, generate IRQ interrupt
#define ADC_IGNORE_POINT	3

typedef struct {
	bool    	enable;
	bool		convBusy;
	AdcChannel_t curCh;					//!<current channel
	uint8_t adcCfgValid[ADC_CH_MAX];	//!<adc is config flag
	AdcCfg_t adcCfg[ADC_CH_MAX]; 		//!<adc config
}AdcCtl_t;

static AdcCtl_t adcCtl;

const static GpioPin_t adcPinMap[ADC_CH_MAX] = {
	GPIO_DUMMY, //!< ADC_CH_PGA  = 0, PGA
	GPIO_DUMMY, //!< ADC_CH_TPS  = 1, tempsensor
	P12,		//!< ADC_CH1P_P12= 2, ADC_CH1DIFF = 2,
	P11,		//!< ADC_CH1N_P11= 3,
	P14,		//!< ADC_CH2P_P14= 4, ADC_CH2DIFF = 4,
	P13,		//!< ADC_CH2N_P13= 5,
	P20,		//!< ADC_CH3P_P20= 6, ADC_CH3DIFF = 6,
	P15,		//!< ADC_CH3N_P15= 7,
	GPIO_DUMMY, //!< ADC_CH_VOICE= 8, voice
};

/**
* @fn static void __attribute__((used)) HalAdcIRQHandler(void)
* @brief adc interrupt function
* @param NONE.
* @return NONE.
*/
static void __attribute__((used)) HalAdcIRQHandler(void)
{
	int ch, n;
	uint16_t adcData[MAX_ADC_SAMPLE_SIZE];
	DISABLE_ADC_INT();
	//LOG("I:%x ",REG_ADCC_INT_STATUS);
	for(ch = 0; ch< (ADC_CH_MAX - 1); ch++) 
	{
		if (REG_ADCC_INT_STATUS & BIT(ch))
		{
			for (n = 0; n < (MAX_ADC_SAMPLE_SIZE - ADC_IGNORE_POINT); n++)
			{
				adcData[n] = (uint16_t)(read_reg(ADDR_ADCC_MEM_CH0 + (ch * 0x80) + ((n + ADC_IGNORE_POINT) * 4)) & 0xfff);
			}
			CLEAR_ADC_INT(ch);
			if(!adcCtl.convBusy) {
				continue;
			}
			if (adcCtl.adcCfg[ch].evtHdlCB != NULL)
			{
				AdcEvt_t evt;
				evt.ch = (AdcChannel_t)ch;
				evt.adcValue = adcData;
				evt.size = MAX_ADC_SAMPLE_SIZE-3;
				adcCtl.adcCfg[ch].evtHdlCB(&evt);
			}
		}
	}
	if (adcCtl.adcCfg[adcCtl.curCh].isContinue == FALSE)
	{
		HalAdcStopConversion();
	}
	else 
	{
		ENABLE_ADC_INT();
	}
}
/**
* @fn static __inline void setSamplingResolution(AdcChannel_t ch, bool isHighResolution, bool isDifferential)
* @brief Set the sampling resolution of the ADC
* @param ch:adc channel.
* @param isHighResolution:high resolution enable, when enable, the adc is working in bypass mode(0 < Vin < 1V, Rin > 1Mohm)
* @param isDifferential:differential enable, when enable, the adc is differential input.
* @return NONE.
*/
static __inline void setSamplingResolution(AdcChannel_t ch, bool isHighResolution, bool isDifferential)
{
	if(isHighResolution){
		if(isDifferential)
		{
			REG_ADDC_IO_CONTROL &= ~BIT(7 + ((ch >> 1) << 1) - (ch & 0x01));
			REG_ADDC_IO_CONTROL |= BIT(((ch >> 1) << 1) - (ch & 0x01) - 1);
			REG_ADDC_IO_CONTROL &= ~BIT(7+(((ch+1)>>1)<<1)-((ch+1)&0x01));
			REG_ADDC_IO_CONTROL |= BIT((((ch+1)>>1)<<1)-((ch+1)&0x01)-1);
		}
		else
		{
			REG_ADDC_IO_CONTROL &= ~BIT(7+((ch>>1)<<1)-(ch&0x01));
			REG_ADDC_IO_CONTROL |= BIT(((ch>>1)<<1)-(ch&0x01)-1);
		}
	}
	else
	{
		if(isDifferential)
		{
			REG_ADDC_IO_CONTROL &= ~BIT(((ch>>1)<<1)-(ch&0x01)-1);
			REG_ADDC_IO_CONTROL |= BIT(7+((ch>>1)<<1)-(ch&0x01));
			REG_ADDC_IO_CONTROL &= ~BIT((((ch+1)>>1)<<1)-((ch+1)&0x01)-1);
			REG_ADDC_IO_CONTROL |= BIT(7+(((ch+1)>>1)<<1)-((ch+1)&0x01));
		}
		else
		{
			REG_ADDC_IO_CONTROL &= ~ BIT(((ch>>1)<<1)-(ch&0x01)-1);
			REG_ADDC_IO_CONTROL |= BIT(7+((ch>>1)<<1)-(ch&0x01));
		}
	}
}

/**
* @fn static void setChannel(AdcChannel_t ch)
* @brief set adc channel
* @param ch:adc channel.
* @return errCode.
*/
static void setChannel(AdcChannel_t ch)
{
	if(ch==ADC_CH_TPS) {
		subWriteReg(ADDR_PCRM_ANALOG_CTL,7,5,1);
		subWriteReg(ADDR_PCRM_ANALOG_CTL, 29, 29, 1); //enable tempsensor
		return;
	}
	GpioPin_t pin = adcPinMap[(int)ch];
	if(pin != GPIO_DUMMY) {
		subWriteReg(ADDR_PCRM_ANALOG_CTL,7,5,((ch>>1)+1));
	}
}
/**
* @fn static __inline void setDifferentialMode(void)
* @brief Set ADC to use differential mode
* @return NONE.
*/
static __inline void setDifferentialMode(void)
{
	subWriteReg(ADDR_PCRM_ANALOG_CTL,8,8,0);
	subWriteReg(ADDR_PCRM_ANALOG_CTL,11,11,0);
}

/**
* @fn static __inline void setSingleMode(AdcChannel_t ch)
* @brief Set ADC to use single mode
* @param ch:adc channel.
* @return NONE.
*/
static __inline void setSingleMode(AdcChannel_t ch)
{
	if(ch & 1) {
		subWriteReg(ADDR_PCRM_ANALOG_CTL, 8, 8, 0);		//add
		subWriteReg(ADDR_PCRM_ANALOG_CTL,11,11,1);
	}
	else {
		subWriteReg(ADDR_PCRM_ANALOG_CTL,8,8,1);
		subWriteReg(ADDR_PCRM_ANALOG_CTL, 11, 11, 0);	//add
	}
}

/**
* @fn static void enableAnalogPin(AdcChannel_t ch)
* @brief Set the ADC channel pin
* @param ch:adc channel.
* @return NONE.
*/
static void enableAnalogPin(AdcChannel_t ch)
{
	GpioPin_t pin = adcPinMap[(int)ch];
	if (pin == GPIO_DUMMY)
	{
		return;
	}
	HalGpioPinInit(pin,GPIO_MODE_AF,GPIO_PUPD_NOPULL);
}

/**
* @fn static void HalAdcWakeupCallback(void)
* @brief ADC callback function when wakeup from sleep 
* @param NONE
* @return NONE
*/
static void HalAdcWakeupCallback(void)
{
	NVIC_SetPriority((IRQn_Type)ADC_IRQn, IRQ_PRIO_HAL);
	NVIC_EnableIRQ((IRQn_Type)ADC_IRQn);
	
	HalRccPeriphClockCmd(MOD_ADCC,ENABLE);
	//config ADC
	REG_PCRM_CLK_SEL |= BIT(6);		  //CLK_1P28M_ENABLE;
	REG_PCRM_CLK_CNTROL0 |= BIT(18);  //ENABLE_XTAL_OUTPUT;//enable xtal 16M output,generate the 32M dll clock
	REG_PCRM_CLK_CNTROL1 |= BIT(7);   //ENABLE_DLL;//enable DLL
	REG_PCRM_CLK_CNTROL1 &= ~BIT(21); //ADC_DBLE_CLOCK_DISABLE;//disable double 32M clock,we are now use 32M clock,should enable bit<13>, diable bit<21>
	REG_PCRM_CLK_CNTROL1 |= BIT(13);  //ADC_CLOCK_ENABLE;//adc clock enbale,always use clk_32M
	REG_CHANNEL_CTL4 |= BIT(4);	  //set adc mode,1:mannual,0:auto mode
	//config ADC input signal
	HalAdcChannelSelect(adcCtl.curCh);
	
	REG_ADCC_INT_CLEAR = 0x1FF;		//clear all adc interrupt flag
//	REG_PCRM_ANALOG_CTL |= BIT(3);		 //ADC_ENABLE: Power up ADC
//	delay_us(5);
//	REG_PCRM_ANALOG_CTL &= ~BIT(3);   	//DISABLE_ADC: Power down ADC
}


/**
* @fn ErrCode_t HalAdcDeInit(void)
* @brief Deinitializes ADC to their default reset values.
* @param none
* @return error code.
*/
ErrCode_t HalAdcDeInit(void)
{
	if(!adcCtl.enable) {
		return ERR_NOT_FOUND;
	}
	adcCtl.enable = FALSE;
	adcCtl.convBusy = FALSE;
	HalAdcStopConversion();
	//disable ADC interrupt
	HAL_ENTER_CRITICAL_SECTION();
	NVIC_DisableIRQ((IRQn_Type)ADC_IRQn);
	HAL_EXIT_CRITICAL_SECTION();
	DeregisterISR(ADC_IRQn);
	
	HalPwrmgrUnregister(MOD_ADCC);
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalAdcInit(void)
* @brief adc initialize
* @param none
* @return error code.
*/
ErrCode_t HalAdcInit(void)
{
	if (adcCtl.enable) {
		return ERR_BUSY;
	}

	osal_memset(&adcCtl, 0, sizeof(adcCtl));
	adcCtl.enable = TRUE;
	adcCtl.convBusy = FALSE;
	adcCtl.curCh = ADC_CH_MAX;
	DISABLE_ADC_INT();
	REG_ADCC_INT_CLEAR = 0x1FF;		//clear all adc interrupt flag
	REG_PCRM_ANALOG_CTL &= ~BIT(3);		 //ADC_DISABLE;
	
	HalPwrmgrRegister(MOD_ADCC, NULL, HalAdcWakeupCallback);
	RegisterISR(ADC_IRQn, HalAdcIRQHandler);
	
	NVIC_ClearPendingIRQ((IRQn_Type)ADC_IRQn); 
	NVIC_SetPriority((IRQn_Type)ADC_IRQn, IRQ_PRIO_HAL);
	NVIC_DisableIRQ((IRQn_Type)ADC_IRQn);
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalAdcChannelConfig(AdcChannel_t ch, AdcCfg_t *cfg)
* @brief adc channel config
* @param ch:adc channel.
* @param cfg:adc configuration.
* @return errCode.
*/
ErrCode_t HalAdcChannelConfig(AdcChannel_t ch, AdcCfg_t *cfg)
{
	if (!adcCtl.enable) {
		return ERR_NOT_REGISTED;
	}
	if ((ch >= ADC_CH_VOICE) || (ch <= ADC_CH_TPS))
	{
		return ERR_NOT_SUPPORTED;
	}
	if(cfg->isDifferential && (ch&1)) {
		return ERR_INVALID_PARAM;
	}
	if(adcCtl.convBusy) {
		return ERR_BUSY;
	}
	osal_memset(&adcCtl.adcCfg[ch], 0, sizeof(AdcCfg_t));
	osal_memcpy(&adcCtl.adcCfg[ch], cfg, sizeof(AdcCfg_t));
	adcCtl.adcCfgValid[ch] = 1;
	setSamplingResolution(ch,cfg->isHighResolution, cfg->isDifferential);	//set adc sampling resolution
	if(cfg->isDifferential) {
		enableAnalogPin(ch);
		enableAnalogPin((AdcChannel_t)(ch + 1));
	}
	else {
		enableAnalogPin(ch);
	}
	HalRccPeriphClockCmd(MOD_ADCC,ENABLE);
	//config ADC
	REG_PCRM_CLK_SEL |= BIT(6);		  //CLK_1P28M_ENABLE;
	REG_PCRM_CLK_CNTROL0 |= BIT(18);  //ENABLE_XTAL_OUTPUT;//enable xtal 16M output,generate the 32M dll clock
	REG_PCRM_CLK_CNTROL1 |= BIT(7);   //ENABLE_DLL;//enable DLL
	REG_PCRM_CLK_CNTROL1 &= ~BIT(21); //ADC_DBLE_CLOCK_DISABLE;//disable double 32M clock,we are now use 32M clock,should enable bit<13>, diable bit<21>
	REG_PCRM_CLK_CNTROL1 |= BIT(13);  //ADC_CLOCK_ENABLE;//adc clock enbale,always use clk_32M
	REG_CHANNEL_CTL4 |= BIT(4);	  //set adc mode,1:mannual,0:auto mode
	//config ADC input signal
	HalAdcChannelSelect(ch);
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalAdcChannelSelect(AdcChannel_t ch)
* @brief select adc conversion channel.
* @param ch:adc channel.
* @return errCode.
*/
ErrCode_t HalAdcChannelSelect(AdcChannel_t ch)
{
	if ((ch >= ADC_CH_VOICE) || (ch <= ADC_CH_TPS))
	{
		return ERR_NOT_SUPPORTED;
	}
	if(adcCtl.adcCfgValid[ch] == 0) {
		return ERR_NOT_SUPPORTED;
	}
	if(adcCtl.convBusy) {
		return ERR_BUSY;
	}
	
	adcCtl.curCh = ch;
	
	//config ADC input signal
	if(adcCtl.adcCfg[ch].isDifferential) {
		setChannel(ch);
		setDifferentialMode();
	}
	else {
		setChannel(ch);
		setSingleMode(ch);
	}
	//disable adc interrupt
	DISABLE_ADC_INT();
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalAdcStartConversion(void)
* @brief start adc conversion, after conversion, it will generate adc interrupt
* @param none
* @return errCode.
*/
ErrCode_t HalAdcStartConversion(void)
{
	uint32_t timeout = 0;
	if(adcCtl.curCh >= ADC_CH_MAX) {
		return ERR_FORBIDDEN;
	}
	if(adcCtl.convBusy) {
		return ERR_BUSY;
	}
	adcCtl.convBusy = TRUE;
	HalPwrmgrLock(MOD_ADCC);
	REG_ADCC_INT_CLEAR = 0x1FF;		//clear all adc interrupt flag
	while(REG_ADCC_INT_STATUS != 0 && timeout < 50)
	{
		timeout++;
		delay_us(100);
	}
	NVIC_EnableIRQ((IRQn_Type)ADC_IRQn);
	ENABLE_ADC_INT();
	REG_PCRM_ANALOG_CTL |= BIT(3);		 //ADC_ENABLE;
	return ERR_NONE;
}

/**
* @fn void HalAdcStopConversion(void)
* @brief stop ADC conversion, if call HalAdcStartConversion, it should call this function to stop adc conversion
* @param none
* @return none.
*/
void HalAdcStopConversion(void)
{
	DISABLE_ADC_INT();
	REG_ADCC_INT_CLEAR = 0x1FF;		//clear all adc interrupt flag
	REG_PCRM_ANALOG_CTL &= ~BIT(3);		 //ADC_DISABLE;
	HalPwrmgrUnlock(MOD_ADCC);
	adcCtl.convBusy = FALSE;
}

/**
* @fn uint16_t HalAdcPollingGetValue(void)
* @brief get adc value by polling mode, after call the function, adc will start conversion, but it can't generate adc interrupt
* @param none
* @return adc value.
*/
uint16_t HalAdcPollingGetValue(void)
{
	uint16_t result;
	REG_ADCC_INT_CLEAR = 0x1FF;		//clear all adc interrupt flag
	REG_PCRM_ANALOG_CTL |= BIT(3);		 //ADC_ENABLE: Power up ADC
	delay_us(20);
	result = (uint16_t)((read_reg(ADDR_ADCC_MEM_CH0 + adcCtl.curCh * 0x80 + (ADC_IGNORE_POINT*4))) & 0xfff);
	REG_PCRM_ANALOG_CTL &= ~BIT(3);   	//DISABLE_ADC: Power down ADC
	return result;
}

/**
* @fn int32_t HalAdcCalcVoltage(AdcChannel_t ch, uint16_t adcValue, bool isHighResolution, bool isDifferential)
* @brief calculate voltage by adc value.
* @param ch:adc channel.
* @param adcValue:adc value.
* @param isHighResolution:high resolution mode
* @param isDifferential:differential mode
* @return voltage value.
*/
int32_t HalAdcCalcVoltage(AdcChannel_t ch, uint16_t adcValue, bool isHighResolution, bool isDifferential)
{
	int32_t result;
	int32_t delta;
	uint16_t postive = (read_reg(0x11001008) >> 16) & 0x0fff;
	uint16_t negtive = read_reg(0x11001008) & 0x0fff;
	result = adcValue;
	if ((postive != 0xfff) && (negtive != 0xfff))
	{
		delta = ((postive - negtive)>>1);
		if(ch&0x01)
        {
            result = (isDifferential) ? ((result-2048-delta)*2000/(postive+negtive)) : ((result+delta)*1000 /(postive+negtive));
        }
        else
        {
            result = (isDifferential) ? ((result-2048-delta)*2000/(postive+negtive)) : ((result-delta)*1000 /(postive+negtive));
        }
	}
	else
	{
		result = (isDifferential) ? (((result*1000)>>11) - 1000) : ((result*1000)>>12);
	}
	if(!isHighResolution) 
	{
		result = result*4;
	}
	return result;
}

/**
* @fn bool HalGetAdcConvStatus(void)
* @brief get adc conversion status;
* @param none
* @return TRUE, adc is conversing, busy; FALSE, adc is not conversing, idle.
*/
bool HalGetAdcConvStatus(void)
{
	return adcCtl.convBusy;
}
