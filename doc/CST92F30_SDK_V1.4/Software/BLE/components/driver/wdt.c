#include "cst92f30.h"
#include "app_config.h"
#include "gpio.h"
#include "pwrmgr.h"
#include "log.h"
#include "wdt.h"

typedef struct {
	bool    		enable;
	WdtRspMode_t	mode;
	pfnHdlCB_t 		handleCB;
}WdtCtl_t;

WdtCtl_t wdtCtl;

/**
* @fn static void __attribute__((used)) HalWdtIRQHandler(void)
* @brief WDT interrupt handler funtion. wdt clock source is 32KHz low speed clock, WDT timeout is about 2.04s (65535/32000 = 2.04).
* @param[in] none
* @return none.
*/
static void __attribute__((used)) HalWdtIRQHandler(void)
{
	//volatile uint32_t a;
	//a = WDT->EOI;			//it will clear interrupt flag
	//WDT->CRR = 0x76;     	//feed watchdog, it will clear counter and interrupt flag
	if(wdtCtl.handleCB) {
		wdtCtl.handleCB();
	}
}

/**
* @fn static void HalWdtHwInit(void)
* @brief the wdt hardware initilization
* @param[in] none
* @return none.
*/
static void HalWdtHwInit(void)
{
	volatile uint32_t temp;

	if(wdtCtl.mode == WDT_RSP_MODE_INT)
	{
		HalRccPeriphClockCmd(MOD_WDT, ENABLE);
		temp = WDT->EOI;	//clear interrupt flag
		WDT->CRR = 0x76;	//feed watchdog
		WDT->TORR = 0x00;
		WDT->CR = 0x1F;

		PCR->RESET2 |= 0x4;	//reset wdt
		NVIC_SetPriority((IRQn_Type)WDT_IRQn, IRQ_PRIO_HAL);
		NVIC_EnableIRQ((IRQn_Type)WDT_IRQn);
	}
	else if(wdtCtl.mode == WDT_RSP_MODE_NO_INT)
	{
		HalRccPeriphClockCmd(MOD_WDT, ENABLE);
		temp = WDT->EOI;	//clear interrupt flag
		WDT->CRR = 0x76;	//feed watchdog
		WDT->TORR = 0x00;
		WDT->CR = 0x1D;

		PCR->RESET2 |= 0x4;	//reset wdt
		NVIC_DisableIRQ((IRQn_Type)WDT_IRQn);
	}
}	
/**
* @fn static void HalWdtWakeupCallback(void)
* @brief the wdt wakeup process callback function
* @param[in] none
* @return none.
*/
static void HalWdtWakeupCallback(void)
{
	HalWdtHwInit();
}
/**
* @fn ErrCode_t HalWdtInit(FunctionalState_t newState, WdtRspMode_t mode, pfnHdlCB_t irqHdlCallback)
* @brief wdt initialize
* @param[in] newState: ENABLE or DISABLE
* @param[in] mode: WDT_RSP_MODE_NO_INT or WDT_RSP_MODE_INT
* @param[in] irqHdlCallback: interrupt handle callback
* @return error code.
*/
ErrCode_t HalWdtInit(FunctionalState_t newState, WdtRspMode_t mode, pfnHdlCB_t irqHdlCallback)
{
	wdtCtl.mode = mode;
	wdtCtl.handleCB = irqHdlCallback;
	if(newState == ENABLE) {
		wdtCtl.enable = true;
		HalPwrmgrRegister(MOD_WDT, NULL, HalWdtWakeupCallback);
		RegisterISR(WDT_IRQn, HalWdtIRQHandler);
		HalWdtHwInit();
	}
	else {
		wdtCtl.enable = false;
		HalPwrmgrUnregister(MOD_WDT);
		DeregisterISR(WDT_IRQn);
	}
	return ERR_NONE;
}
/**
* @fn void HalWdtFeed(void)
* @brief wdt feed
* @param[in] none
* @return none.
*/
void HalWdtFeed(void)
{
	WDT->CRR = 0x76;
}


