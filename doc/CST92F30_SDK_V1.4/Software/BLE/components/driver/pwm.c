#include "cst92f30.h"
#include "app_config.h"
#include "pwm.h"

/*
 * GLOBAL VARIABLE DEFINITIONS
 */
static PwmPara_t pwmPara[PWM_CH_MAX];
static uint8_t	 pwmModuleEnableFlag = 0;

static void HalPwmWakeupCallback(void);
static void HalPwmSleepCallback(void);
/**
* @fn static ErrCode_t HalPwmEnableChannel(PwmCh_t ch)
* @brief Initialize the path PWM according to the configuration parameters
* @param [ch] the pwm channel.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;
*/
static ErrCode_t HalPwmEnableChannel(PwmCh_t ch)
{
	if (ch >= PWM_CH_MAX)
	{
		return ERR_INVALID_PARAM;
	}

	if (pwmPara[ch].isSetFlag != 1)
	{
		return ERR_FATAL;
	}

	HalRccPeriphClockCmd(MOD_PWM,ENABLE);
	HalPwrmgrRegister(MOD_PWM, HalPwmSleepCallback, HalPwmWakeupCallback);
	HalPwrmgrLock(MOD_PWM);

	HalGpioPinInit(pwmPara[ch].pwmCfg.pwmPin,GPIO_MODE_FMUX,GPIO_PUPD_NOPULL);
	HalGpioFmuxConfig(pwmPara[ch].pwmCfg.pwmPin,(GpioFmux_t)(PWM0 + ch));

	PWM_CHANNELx_DISABLE(ch);

	PWM_CHANNELx_MODE(ch, pwmPara[ch].pwmCfg.pwmMode);
	PWM_CHANNELx_CLK_DIV(ch, pwmPara[ch].pwmCfg.pwmClk);
	PWM_CHANNELx_POLARITY(ch, pwmPara[ch].pwmCfg.pwmPolarity);

	PWM_CHANNELx_INSTANT_LOAD(ch);

	PWM_CHANNELx_SET_CMP_VALUE(ch, pwmPara[ch].pwmCfg.pwmCmpVal);
	PWM_CHANNELx_SET_TOP_VALUE(ch, pwmPara[ch].pwmCfg.pwmTopVal);

	PWM_CHANNELx_ENABLE(ch);

	return ERR_NONE;
}

/**
* @fn static ErrCode_t HalPwmDisableChannel(PwmCh_t ch)
* @brief Uninitialize the path PWM according to the channel number
* @param [ch] pwm channel.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;
*/
static ErrCode_t HalPwmDisableChannel(PwmCh_t ch)
{
	if (ch >= PWM_CH_MAX)
	{
		return ERR_INVALID_PARAM;
	}

	PWM_CHANNELx_DISABLE(ch);
	PWM_CHANNELx_UNLOAD(ch);

	PWM_CHANNELx_MODE(ch, 0);
	PWM_CHANNELx_CLK_DIV(ch, 0);
	PWM_CHANNELx_POLARITY(ch, 0);

	PWM_CHANNELx_SET_CMP_VALUE(ch, 0);
	PWM_CHANNELx_SET_TOP_VALUE(ch, 0);

	HalGpioPinInit(pwmPara[ch].pwmCfg.pwmPin,GPIO_MODE_IN,GPIO_PUPD_DOWN);

	uint8_t chIdx = 0;
	for (chIdx = 0; chIdx < PWM_CH_MAX; chIdx++)
	{
		if (pwmPara[chIdx].pwmCfg.pwmEnable == PWM_ENABLE)
		{
			break;
		}
	}
	if (chIdx == PWM_CH_MAX)
	{
		HalPwrmgrUnlock(MOD_PWM);
		HalPwrmgrUnregister(MOD_PWM);
		HalRccPeriphClockCmd(MOD_PWM,DISABLE);
	}
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwmInit(PwmCh_t ch, PwmCfg_t cfg)
* @brief pwm Initialization function,call by user.
* @param [ch] pwm channel.
* @param [cfg] pwm configuration .
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;
*/
ErrCode_t HalPwmInit(PwmCh_t ch, PwmCfg_t *cfg)
{
	if (ch >= PWM_CH_MAX)
	{
		return ERR_INVALID_PARAM;
	}
	if (cfg->pwmMode > PWM_MODE_UP_AND_DOWN)
	{
		return ERR_INVALID_PARAM;
	}
	if (cfg->pwmClk > PWM_CLK_DIV_128)
	{
		return ERR_INVALID_PARAM;
	}
	if (cfg->pwmPolarity > PWM_POLARITY_FALLING)
	{
		return ERR_INVALID_PARAM;
	}
	if ((cfg->pwmEnable != PWM_DISABLE) && (cfg->pwmEnable != PWM_ENABLE))
	{
		return ERR_INVALID_PARAM;
	}
	if ((cfg->pwmCmpVal > cfg->pwmTopVal))
	{
		return ERR_INVALID_PARAM;
	}

	osal_memset(&(pwmPara[ch].pwmCfg), 0, sizeof(PwmCfg_t));
	osal_memcpy(&(pwmPara[ch].pwmCfg), cfg, sizeof(PwmCfg_t));
	pwmPara[ch].isSetFlag = 1;

	if (pwmPara[ch].pwmCfg.pwmEnable == PWM_ENABLE)
	{
		HalPwmEnableChannel(ch);
	}

	return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwmInit(PwmCh_t ch, PwmCfg_t cfg)
* @brief pwm Initialization function,call by user.
* @param [ch] pwm channel.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;
*/
ErrCode_t HalPwmUninit(PwmCh_t ch)
{
	if (ch >= PWM_CH_MAX)
	{
		return ERR_INVALID_PARAM;
	}

	if (pwmPara[ch].isSetFlag != 1)
	{
		return ERR_FATAL;
	}

	HalPwmDisableChannel(ch);

	osal_memset(&(pwmPara[ch].pwmCfg), 0, sizeof(PwmCfg_t));
	pwmPara[ch].isSetFlag = 0;

	return ERR_NONE;
}

/**
* @fn static void HalPwmWakeupCallback(void)
* @brief pwm callback function,after exit sleep.
* @param NONE.
* @return NONE.
*/
static void HalPwmWakeupCallback(void)
{
	for (int idxCh = 0; idxCh < PWM_CH_MAX; idxCh++)
	{
		if ((pwmPara[idxCh].isSetFlag == 1)&&(pwmPara[idxCh].pwmCfg.pwmEnable == PWM_ENABLE))
		{
			HalPwmEnableChannel((PwmCh_t)idxCh);
		}
	}
	if(pwmModuleEnableFlag == PWM_ENABLE){
		HalPwmModuleEnable(PWM_ENABLE);
	}
}

/**
* @fn static void HalPwmSleepCallback(void)
* @brief pwm callback function,before enter sleep.
* @param NONE.
* @return NONE.
*/
static void HalPwmSleepCallback(void)
{
	//user add
}

/**
* @fn ErrCode_t HalPwmConfig(PwmCh_t ch, uint16_t cmpVal, uint16_t topVal)
* @brief set pwm top value and compare value. duty=(topVal - cmpVal)/topVal
* @param [ch] pwm channel.
* @param [cmpVal] set pwm compare value.
* @param [topVal] set pwm top value.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;
*/
ErrCode_t HalPwmConfig(PwmCh_t ch, uint16_t cmpVal, uint16_t topVal)
{
	if (ch >= PWM_CH_MAX)
	{
		return ERR_INVALID_PARAM;
	}
	pwmPara[ch].pwmCfg.pwmCmpVal = cmpVal;
	pwmPara[ch].pwmCfg.pwmTopVal = topVal;
	PWM_CHANNELx_SET_CMP_VALUE(ch, cmpVal);
	PWM_CHANNELx_SET_TOP_VALUE(ch, topVal);
	PWM_CHANNELx_INSTANT_LOAD(ch);
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwmChannelEnable (PwmCh_t ch, PwmEnable_t newState)
* @brief enable/disable pwm one channel output.must be user whith HalPwmModuleEnable
* @param [ch] pwm channel.
* @param [newState] pwm net state.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;
*/
ErrCode_t HalPwmChannelEnable(PwmCh_t ch, PwmEnable_t newState)
{
	if (ch >= PWM_CH_MAX)
	{
		return ERR_INVALID_PARAM;
	}

	if (pwmPara[ch].pwmCfg.pwmEnable == newState)
	{
		return ERR_NONE;
	}

	pwmPara[ch].pwmCfg.pwmEnable = newState;
	if (pwmPara[ch].pwmCfg.pwmEnable == PWM_ENABLE)
	{
		HalPwmEnableChannel(ch);
	}
	else
	{
		HalPwmDisableChannel(ch);
	}
	return ERR_NONE;
}

/**
* @fn void HalPwmModuleEnable(PwmEnable_t newState)
* @brief enable/disable pwm module.must be user whith HalPwmChannelEnable
* @param [ch] pwm channel.
* @param [newState] pwm net state.
* @return none.
*/
void HalPwmModuleEnable(PwmEnable_t newState)
{
	if (newState == PWM_ENABLE)
	{
		HalPwrmgrLock(MOD_PWM);
		PWM_CHANNEL_ALL_ENABLE();
		pwmModuleEnableFlag = PWM_ENABLE;
	}
	else
	{
		PWM_CHANNEL_ALL_DISABLE();
		HalPwrmgrUnlock(MOD_PWM);
		pwmModuleEnableFlag = PWM_DISABLE;
	}
}
