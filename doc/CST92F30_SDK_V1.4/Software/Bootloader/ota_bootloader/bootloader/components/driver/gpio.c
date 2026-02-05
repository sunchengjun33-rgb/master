#include "cst92f30.h"
#include "app_config.h"
#include "gpio.h"
#include "pwrmgr.h"
#include "log.h"

/**
* @struct GpioPinCtl_t
* @brief gpio pin mode
*/
typedef struct {
	uint8_t 		gpioMode;		//GPIO mode, data is from GpioMode_t
	uint8_t 		wakeupPol;		//GpioWkupType_t
	uint8_t      	pinState;		//pin state, it's updated when sleep
	pfnGpioHdlCB_t  posedgeHdl;
	pfnGpioHdlCB_t  negedgeHdl;
}GpioPinCtl_t;

/**
* @struct GpioCtl_t
* @brief gpio control information
*/
typedef struct {
	bool          	state;
	GpioPinCtl_t  	gpioPinCtl[NUMBER_OF_PINS];
	uint32_t 	  	backupRegGpioPapb;
}GpioCtl_t;

static GpioCtl_t gpioCtl;

/**
* @fn static ErrCode_t GpioInterruptEnable(GpioPin_t gpioPin, GpioWkupType_t wkupType)
* @brief GPIO interrupt enable
* @param gpioPin: specifies the port bits.
* @param wkupType: wakeup signal type, reference GpioWkupType_t
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;
*/
static ErrCode_t GpioInterruptEnable(GpioPin_t gpioPin, GpioWkupType_t wkupType)
{
	if (gpioPin >= NUMBER_OF_IRQ_PINS || wkupType >= GPIO_WKUP_NONE) {
		return ERR_NOT_SUPPORTED;
	}
	REG_GPIO_INTTYPE_LEVEL  |= (1 << gpioPin);		//Edge senstive
	REG_GPIO_INTMASK  &= ~ (1 << gpioPin);			//Unmask interrupt 
	if (wkupType == GPIO_WKUP_POSEDGE) {
		REG_GPIO_INT_POLARITY |= (1 << gpioPin);
    }
    else {
        REG_GPIO_INT_POLARITY &= ~ (1 << gpioPin);
    }
	REG_GPIO_INTEN |= (1 << gpioPin);//Enable GPIO interrupt
	return ERR_NONE;
}

/**
* @fn static ErrCode_t GpioInterruptDisable(GpioPin_t gpioPin)
* @brief GPIO interrupt disable
* @param gpioPin: specifies the port bits.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;*/
static ErrCode_t GpioInterruptDisable(GpioPin_t gpioPin)
{
	uint32_t gpio_tmp = REG_GPIO_INTTYPE_LEVEL;
	if (gpioPin >= NUMBER_OF_IRQ_PINS) {
		return ERR_NOT_SUPPORTED;
	}
	REG_GPIO_INTMASK  |= (1 << gpioPin);			//Mask interrupt 
	REG_GPIO_INTEN &= ~(1 << gpioPin);				//Disable GPIO interrupt
	return ERR_NONE;
}

/**
* @fn static ErrCode_t GpioInEnable(GpioPin_t gpioPin)
* @brief GPIO interrupt input enable
* @param gpioPin: specifies the port bits.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;*/
static ErrCode_t GpioInEnable(GpioPin_t gpioPin)
{
	GpioPinCtl_t* pGpioPinctl = &(gpioCtl.gpioPinCtl[0]);
	GpioWkupType_t type = GPIO_WKUP_NEGEDGE;
	GpioPupd_t pupd;
	uint32_t pinVal = 0;
	uint8_t index = (gpioPin % 10) * 3 + 1;
	pupd = (GpioPupd_t)((REG_GPIO_PULL(gpioPin) >> index) & 0x03);

	if (pGpioPinctl[gpioPin].posedgeHdl == NULL && pGpioPinctl[gpioPin].negedgeHdl == NULL) {
		return ERR_NOT_REGISTED;
	}
	if(gpioPin >= NUMBER_OF_IRQ_PINS) {
		return ERR_NOT_SUPPORTED;
	}
	if(pGpioPinctl[gpioPin].gpioMode != GPIO_MODE_IN) {
		return ERR_NOT_SUPPORTED;
	}
	HalGpioPinInit(gpioPin, (GpioMode_t)pGpioPinctl[gpioPin].gpioMode, pupd);
	if (pGpioPinctl[gpioPin].posedgeHdl && pGpioPinctl[gpioPin].negedgeHdl) { //both raise and fall
		pinVal = HalGpioGet(gpioPin);
		type = pinVal ? GPIO_WKUP_NEGEDGE : GPIO_WKUP_POSEDGE;
	}
	else if (pGpioPinctl[gpioPin].posedgeHdl) //raise
	{
		type = GPIO_WKUP_POSEDGE;
	}
	else if (pGpioPinctl[gpioPin].negedgeHdl) //fall
	{
		type = GPIO_WKUP_NEGEDGE;
	}
	pGpioPinctl[gpioPin].wakeupPol = type;
	GpioInterruptEnable(gpioPin, type);
	return ERR_NONE;
}

/**
* @fn static ErrCode_t GpioInDisable(GpioPin_t gpioPin)
* @brief GPIO interrupt input disable。
* @param gpioPin: specifies the port bits.
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;*/
static ErrCode_t GpioInDisable(GpioPin_t gpioPin)
{
	GpioPinCtl_t* pGpioPinctl = &(gpioCtl.gpioPinCtl[0]);
	GpioPupd_t pupd;
	uint8_t index = (gpioPin % 10) * 3 + 1;
	pupd = (GpioPupd_t)((REG_GPIO_PULL(gpioPin) >> index) & 0x03);
	
	if(gpioPin >= NUMBER_OF_IRQ_PINS) {
		return ERR_NOT_SUPPORTED;
	}
	HalGpioPinInit(gpioPin, GPIO_MODE_IN, pupd);
	pGpioPinctl[gpioPin].wakeupPol = GPIO_WKUP_NONE;
	return GpioInterruptDisable(gpioPin);
}

/**
* @fn static void GpioPinInterruptHandler(GpioPin_t pin, GpioWkupType_t type)
* @brief GPIO interrupt handler。
* @param pin: specifies the port bits.
* @param type: interrupt signal type, reference GpioWkupType_t
* @return NONE.
*/
static void GpioPinInterruptHandler(GpioPin_t pin, GpioWkupType_t type)
{
	GpioPinCtl_t* pGpioPinctl = &(gpioCtl.gpioPinCtl[0]);
	if (pGpioPinctl[pin].posedgeHdl && (type == GPIO_WKUP_POSEDGE)) {
		pGpioPinctl[pin].posedgeHdl(pin, type);
	}
	else if (pGpioPinctl[pin].negedgeHdl && (type == GPIO_WKUP_NEGEDGE)) {
		pGpioPinctl[pin].negedgeHdl(pin, type);
	}
}

/**
* @fn static void GpioInWakeupTrigger(GpioPin_t pin)
* @brief GPIO wakeup trigger。
* @param pin: specifies the port bits.
* @return NONE.
*/
static void GpioInWakeupTrigger(GpioPin_t pin)
{
	uint8_t pinState = (uint8_t)HalGpioGet(pin);
	GpioWkupType_t type = pinState ? GPIO_WKUP_POSEDGE : GPIO_WKUP_NEGEDGE;
	if (gpioCtl.gpioPinCtl[pin].pinState != pinState) {
		GpioPinInterruptHandler(pin, type);
	}
}

/**
* @fn static void GpioSleepHandler(void)
* @brief GPIO sleep handler。
* @param NONE.
* @return NONE.
*/
static void GpioSleepHandler(void)
{
	int i;
	for (i = 0; i < NUMBER_OF_PINS; i++) {
		if(gpioCtl.gpioPinCtl[i].wakeupPol == GPIO_WKUP_POSEDGE || gpioCtl.gpioPinCtl[i].wakeupPol == GPIO_WKUP_NEGEDGE) {
			//config wakeup
			HalGpioWkupConfig((GpioPin_t)i, (GpioWkupType_t)gpioCtl.gpioPinCtl[i].wakeupPol);
			//prepare interrupt
			if (i < NUMBER_OF_PINS) {
				gpioCtl.gpioPinCtl[i].pinState = HalGpioGet((GpioPin_t)i);
			}
		}
	}
	gpioCtl.backupRegGpioPapb = REG_GPIO_PAPB;
}

/**
* @fn static void GpioWakeupHandler(void)
* @brief GPIO wakeup handler。
* @param NONE.
* @return NONE.
*/
static void GpioWakeupHandler(void)
{
	int i;
	NVIC_SetPriority((IRQn_Type)GPIO_IRQn, IRQ_PRIO_HAL);
	NVIC_EnableIRQ((IRQn_Type)GPIO_IRQn);
	
	REG_GPIO_PAPB = gpioCtl.backupRegGpioPapb;
	for (i = 0; i < NUMBER_OF_PINS; i++) {
		if (gpioCtl.gpioPinCtl[i].posedgeHdl || gpioCtl.gpioPinCtl[i].negedgeHdl) {
			//resume gpio irq
			GpioInEnable((GpioPin_t)i);

			//trigger gpio irq manually
			GpioInWakeupTrigger((GpioPin_t)i);
		}
	}
}

/**
* @fn void GPIOPin0To3Pin31To34Cmd (GpioPin_t gpioPin, FunctionalState_t newState)
* @brief Enables or disables the gpio0~3 and gpio31~34 as gpio function.
* @param[in] newState: Indicate the new gpio state.
* @return none.
*/
static void GPIOPin0To3Pin31To34Cmd (GpioPin_t gpioPin, FunctionalState_t newState)
{
	if (gpioPin < 4) {
		if (newState) {
			REG_GPIO_PAPB |= BIT(gpioPin);
		}
		else {
			REG_GPIO_PAPB &= ~BIT(gpioPin);
		}
	}
	else {
		if (newState) {
			REG_GPIO_PAPB |= BIT(gpioPin - 18);
		}
		else {
			REG_GPIO_PAPB &= ~BIT(gpioPin - 18);
		}
	}
}

/**
* @fn void __attribute__((used)) HalGpioIRQHandler(void)
* @brief GPIO interrupt handler.
* @param NONE.
* @return NONE.
*/
void __attribute__((used)) HalGpioIRQHandler(void)
{
	uint32 polarity = GPIOA->int_polarity;
	uint32 int_status = GPIOA->int_status;
	int i;
	GpioWkupType_t type;

	//clear interrupt
	GPIOA->porta_eoi = int_status;
	
	//process interrupt
	GpioPinCtl_t* pGpioPinCtl = &(gpioCtl.gpioPinCtl[0]);
	for (i = 0; i < NUMBER_OF_IRQ_PINS; i++) {
		if (int_status & (1ul << i)) {
			type = (polarity & BIT(i)) ? GPIO_WKUP_POSEDGE : GPIO_WKUP_NEGEDGE;
			GpioPinInterruptHandler((GpioPin_t)i, type);

			//reconfig interrupt
			if (pGpioPinCtl[i].posedgeHdl && pGpioPinCtl[i].negedgeHdl) { //both raise and fall
				type = (type == GPIO_WKUP_POSEDGE) ? GPIO_WKUP_NEGEDGE : GPIO_WKUP_POSEDGE;
				GpioInterruptEnable((GpioPin_t)i, type);
			}
			else if (pGpioPinCtl[i].posedgeHdl) { //raise
				GpioInterruptEnable((GpioPin_t)i, GPIO_WKUP_POSEDGE);
			}
			else if (pGpioPinCtl[i].negedgeHdl) { //fall
				GpioInterruptEnable((GpioPin_t)i, GPIO_WKUP_NEGEDGE);
			}
		}
	}
}

/**
* @fn void HalGpioSet(GpioPin_t gpioPin, BitAction_t bitVal)
* @brief Set and reset the selected data port bits.
* @param gpioPin: specifies the port bits.
* @param bitVal: specifies the value to be written to the selected bit.
* @return none.
*/
void HalGpioSet(GpioPin_t gpioPin, BitAction_t bitVal)
{
	GpioPupd_t pupd;
	//set GPIO output
	pupd = (bitVal == Bit_SET) ? GPIO_PUPD_UP : GPIO_PUPD_DOWN;
	if(HalGpioPinInit(gpioPin, GPIO_MODE_OUT, pupd)) {
		return;
	}
	//set GPIO value
    if (gpioPin <= P17) {
        if (bitVal == Bit_SET) {
            REG_GPIO_SWPORTA_DR |= (1 << gpioPin);  //Set Bit
        }
        else {
            REG_GPIO_SWPORTA_DR &= ~(1 << gpioPin);  //Reset Bit
        }
    }
    else {
        if (bitVal == Bit_SET) {
            REG_GPIO_SWPORTB_DR |= (1 << (gpioPin - 18));  //Set Bit
        }
        else {
            REG_GPIO_SWPORTB_DR &= ~(1 << (gpioPin - 18));  //Reset Bit
        }
    }
}


/**
* @fn bool HalGpioGet(GpioPin_t gpioPin)
* @brief Get the specified output or input data port bit.
* @param gpioPin: select the GPIO pin
* @return The output or input port pin value.RUE is high level, FALSE is low level
*/
bool HalGpioGet(GpioPin_t gpioPin)
{
    uint32_t bitstatus = 0x00;
    if (gpioPin <= P17) {
        if (REG_GPIO_SWPORTA_DDR & BIT(gpioPin)) {
            bitstatus = REG_GPIO_SWPORTA_DR;  //Output Data
        }
        else {
            bitstatus = REG_GPIO_EXT_PORTA;  //Input Data
        }
		return (bitstatus & BIT(gpioPin)) ? TRUE : FALSE;
    }
    else {
        if (REG_GPIO_SWPORTB_DDR & BIT(gpioPin - 18)) {
            bitstatus = REG_GPIO_SWPORTB_DR;
        }
        else {
            bitstatus = REG_GPIO_EXT_PORTB;
        }
		return (bitstatus & BIT(gpioPin - 18)) ? TRUE : FALSE;
    }
}
/**
* @fn ErrCode_t HalGpioPinInit(GpioPin_t gpioPin, GpioMode_t mode, GpioPupd_t pupd)
* @brief Initializes the GPIOx peripheral according to the specified parameters that include GPIO mode, pull-up or pull-down 
* @param gpioPin: select the GPIO pin
* @param mode: GPIO mode, reference to GpioMode_t
* @param pupd: pull-up or pull-down configuration
* @return error code.
*/
ErrCode_t HalGpioPinInit(GpioPin_t gpioPin, GpioMode_t mode, GpioPupd_t pupd)
{
    uint32_t temp;
    uint8_t index = (gpioPin % 10) * 3 + 1;
    uint32_t bit = ~(BIT(index) | BIT(index + 1));
	if(gpioPin == BOOT0 || gpioPin > GPIO_P34) {
		return ERR_INVALID_PARAM;
	}
	if (gpioPin <= GPIO_P03 || (gpioPin <= GPIO_P34 && gpioPin >= GPIO_P31)) {
		GPIOPin0To3Pin31To34Cmd(gpioPin, ENABLE);
	}
    /* Pull-up Pull down resistor configuration*/
    bit = REG_GPIO_PULL(gpioPin) & bit;
    temp = (pupd << index) | bit;
    REG_GPIO_PULL(gpioPin) = temp;

    /*-- GPIO Mode Configuration --*/
	if (mode == GPIO_MODE_IN) {
		REG_FMUX_EN_FUC(gpioPin) &= ~(1 << (gpioPin & 0x1f));//disable
		REG_GPIO_ANALOG_EN &= ~(1 << (gpioPin - 11));
		if (gpioPin <= P17) {
            REG_GPIO_SWPORTA_DDR &=  ~(1 << gpioPin);
		}
		else {
            REG_GPIO_SWPORTB_DDR &= ~(1 << (gpioPin - 18));
		}
	}
	else if(mode == GPIO_MODE_OUT) {
		REG_FMUX_EN_FUC(gpioPin) &= ~(1 << (gpioPin & 0x1f));//disable
		REG_GPIO_ANALOG_EN &= ~(1 << (gpioPin - 11));
		if (gpioPin <= P17) {
            REG_GPIO_SWPORTA_DDR |=  (1 << gpioPin);
		}
		else {
            REG_GPIO_SWPORTB_DDR |=  (1 << (gpioPin - 18));
		}
	}
    else if (mode == GPIO_MODE_FMUX) {
        REG_FMUX_EN_FUC(gpioPin) |= (1 << (gpioPin & 0x1f));//enable
		REG_GPIO_ANALOG_EN &= ~(1 << (gpioPin - 11));
    }
    else if (mode == GPIO_MODE_AF){
        REG_FMUX_EN_FUC(gpioPin) &= ~(1 << (gpioPin & 0x1f));//disable
		REG_GPIO_ANALOG_EN |= (1 << (gpioPin - 11));
    }
	gpioCtl.gpioPinCtl[gpioPin].gpioMode = mode;
	return ERR_NONE;
}
/**
* @fn ErrCode_t HalGpioPupdConfig(GpioPin_t gpioPin, GpioPupd_t pupd)
* @brief Config pull-up or pull-down parameter for GPIO
* @param[in] gpioPin: select the GPIO pin
* @param[in] pupd: pull-up or pull-down configuration
* @return error code.
*/
ErrCode_t HalGpioPupdConfig(GpioPin_t gpioPin, GpioPupd_t pupd)
{
	uint32_t temp;
    uint8_t index = (gpioPin % 10) * 3 + 1;
    uint32_t bit = ~(BIT(index) | BIT(index + 1));
	
	if(gpioPin > GPIO_P34) {
		return ERR_INVALID_PARAM;
	}
    /* Pull-up Pull down resistor configuration*/
    bit = REG_GPIO_PULL(gpioPin) & bit;
    temp = (pupd << index) | bit;
    REG_GPIO_PULL(gpioPin) = temp;
	return ERR_NONE;
}
/**
* @fn ErrCode_t HalGpioModeConfig(GpioPin_t gpioPin, GpioMode_t mode)
* @brief Config GPIO mode
* @param[in] gpioPin: select the GPIO pin
* @param[in] mode: GPIO mode, reference to GpioMode_t
* @return error code.
*/
ErrCode_t HalGpioModeConfig(GpioPin_t gpioPin, GpioMode_t mode)
{
	if(gpioPin == BOOT0 || gpioPin > GPIO_P34) {
		return ERR_INVALID_PARAM;
	}
	/*-- GPIO Mode Configuration --*/
	if (mode == GPIO_MODE_IN) {
		REG_FMUX_EN_FUC(gpioPin) &= ~(1 << (gpioPin & 0x1f));//disable
		REG_GPIO_ANALOG_EN &= ~(1 << (gpioPin - 11));
		if (gpioPin <= P17) {
            REG_GPIO_SWPORTA_DDR &=  ~(1 << gpioPin);
		}
		else {
            REG_GPIO_SWPORTB_DDR &= ~(1 << (gpioPin - 18));
		}
	}
	else if(mode == GPIO_MODE_OUT) {
		REG_FMUX_EN_FUC(gpioPin) &= ~(1 << (gpioPin & 0x1f));//disable
		REG_GPIO_ANALOG_EN &= ~(1 << (gpioPin - 11));
		if (gpioPin <= P17) {
            REG_GPIO_SWPORTA_DDR |=  (1 << gpioPin);
		}
		else {
            REG_GPIO_SWPORTB_DDR |=  (1 << (gpioPin - 18));
		}
	}
    else if (mode == GPIO_MODE_FMUX) {
        REG_FMUX_EN_FUC(gpioPin) |= (1 << (gpioPin & 0x1f));//enable
		REG_GPIO_ANALOG_EN &= ~(1 << (gpioPin - 11));
    }
    else if (mode == GPIO_MODE_AF){
        REG_FMUX_EN_FUC(gpioPin) &= ~(1 << (gpioPin & 0x1f));//disable
		REG_GPIO_ANALOG_EN |= (1 << (gpioPin - 11));
    }
	gpioCtl.gpioPinCtl[gpioPin].gpioMode = mode;
	return ERR_NONE;
}
/**
* @fn ErrCode_t HalGpioFmuxConfig(GpioPin_t gpioPin, GpioFmux_t fumx)
* @brief Config GPIO FMUX
* @param[in] gpioPin: select the GPIO pin
* @param[in] fumx: fmux function, reference to GpioFmux_t
* @return error code.
*/
ErrCode_t HalGpioFmuxConfig(GpioPin_t gpioPin, GpioFmux_t fumx)
{
	if(gpioPin == BOOT0 || gpioPin > GPIO_P34) {
		return ERR_INVALID_PARAM;
	}
	FMUX_FUNIO_SELECT(gpioPin, fumx);      //select fmux pin function,the type is spi/uart/iic and so on
	return ERR_NONE;
}
/**
* @fn ErrCode_t HalGpioWkupConfig(GpioPin_t gpioPin, GpioWkupType_t wkupType)
* @brief Config GPIO wakeup type
* @param[in] gpioPin: select the GPIO pin
* @param[in] wkupType: wakeup type, reference to GpioWkupType_t
* @return error code.
*/
ErrCode_t HalGpioWkupConfig(GpioPin_t gpioPin, GpioWkupType_t wkupType)
{
	uint8_t   index = (gpioPin % 10) * 3;
	uint32_t  bit = BIT(index);
	if(gpioPin == BOOT0 || gpioPin > GPIO_P34) {
		return ERR_INVALID_PARAM;
	}
	if(wkupType == GPIO_WKUP_NONE) {
		REG_GPIO_WAKEUP_EN(gpioPin) &= ~ (1 << (gpioPin & 0x1f));	//disable wakeup function
	}
	else {
		REG_GPIO_WAKEUP_EN(gpioPin) |= (1 << (gpioPin & 0x1f));		//enable wakeup function
		if(wkupType == GPIO_WKUP_POSEDGE) {
			REG_GPIO_WAKEUP_POL(gpioPin) &= ~bit;
		}
		else if(wkupType == GPIO_WKUP_NEGEDGE) {
			REG_GPIO_WAKEUP_POL(gpioPin) |= bit;
		}
	}
	gpioCtl.gpioPinCtl[gpioPin].wakeupPol = wkupType;
	return ERR_NONE;
}
/**
* @fn ErrCode_t HalGpioRegister(GpioPin_t pin, pfnGpioHdlCB_t posedgeHdl, pfnGpioHdlCB_t negedgeHdl)
* @brief register posedge handler and negedge handler for GPIO, it can contain posedgeHdl and negedgeHdl at the same time
* @param[in] gpioPin: select the GPIO pin
* @param[in] posedgeHdl: posedge handler
* @param[in] negedgeHdl: negedge handler
* @return error code.
*/
ErrCode_t HalGpioRegister(GpioPin_t pin, pfnGpioHdlCB_t posedgeHdl, pfnGpioHdlCB_t negedgeHdl)
{
	ErrCode_t ret;
	GpioPinCtl_t* pGpioPinCtl = &(gpioCtl.gpioPinCtl[0]);
	if(pin == BOOT0 || pin > GPIO_P34) {
		return ERR_NOT_SUPPORTED;
	}
	GpioInDisable(pin);
	pGpioPinCtl[pin].posedgeHdl = posedgeHdl;
	pGpioPinCtl[pin].negedgeHdl = negedgeHdl;
	ret = GpioInEnable(pin);
	if (ret != ERR_NONE) {
		GpioInDisable(pin);
	}
	return ret;

}
/**
* @fn ErrCode_t HalGpioUnregister(GpioPin_t pin)
* @brief unregister posedge handler and negedge handler for GPIO
* @param[in] gpioPin: select the GPIO pin
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;*/
ErrCode_t HalGpioUnregister(GpioPin_t pin)
{
	GpioPinCtl_t* pGpioPinCtl = &(gpioCtl.gpioPinCtl[0]);
	if (pin == BOOT0 || pin > GPIO_P34) {
		return ERR_NOT_SUPPORTED;
	}
	GpioInDisable(pin);
	pGpioPinCtl[pin].negedgeHdl = NULL;
	pGpioPinCtl[pin].posedgeHdl = NULL;
	return ERR_NONE;
}
/**
* @fn ErrCode_t HalGpioInit(void)
* @brief GPIO peripheral initialize
* @param NONE
* @return ErrCode_t:return ERR_INVALID_PARAM when the input parameter is incorrect;
					return ERR_NONE when the operation is complete;*/
ErrCode_t HalGpioInit(void)
{
	if (gpioCtl.state) {
		return ERR_INVALID_STATE;
	}

	osal_memset(&gpioCtl, 0, sizeof(gpioCtl));
	gpioCtl.state = TRUE;

	//disable all channel irq,unmask all channel
	GPIOA->inten = 0;
	GPIOA->intmask = 0;

	//disable all wakeup pin
	WAKEUP->io_wu_mask_31_0 = 0;
	WAKEUP->io_wu_mask_34_32 = 0;

	HalPwrmgrRegister(MOD_GPIO, GpioSleepHandler, GpioWakeupHandler);
	RegisterISR(GPIO_IRQn, HalGpioIRQHandler);
	
	NVIC_SetPriority((IRQn_Type)GPIO_IRQn, IRQ_PRIO_HAL);
	NVIC_EnableIRQ((IRQn_Type)GPIO_IRQn);

	return ERR_NONE;
}
