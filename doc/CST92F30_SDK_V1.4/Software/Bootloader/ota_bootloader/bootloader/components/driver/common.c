#include "types.h"
#include "rcc.h"
#include "pwrmgr.h"
#include "common.h"
#include "cst92f30.h"
#include "cst92f30_it.h"
#include "cst92f30_btlib.h"

void delay_RTCCount(uint32_t time_RTC)
{
	uint32_t startTick, curTick, deltaTick;
	startTick = clock_time_rtc();
	deltaTick = 0;
	while(deltaTick < time_RTC) {
		curTick = clock_time_rtc();
		deltaTick = RTC_DELTA(curTick,startTick);
	}
}

void delay_ms(uint32_t time_ms)
{
    delay_RTCCount((time_ms<<15)/1000);
}


void delay_us(uint32_t time_us)
{
    uint32_t startTick, curTick, deltaTick;
	startTick = TIM3->CurrentCount;		//time unit is 0.25us
	deltaTick = 0;
	while(deltaTick < time_us*4) {
		curTick = TIM3->CurrentCount;
		deltaTick = TIME_DELTA(curTick,startTick);
	}
}


/**
* @fn void subWriteReg(uint32_t addr,uint8_t hOff,uint8_t lOff,uint32_t value)
* @brief This function process for write register with sub bit
* @param addr: register address 
* @param hOff: high bit offset
* @param lOff: low bit offset
* @param value: write value
* @return NONE.
*/
void subWriteReg(uint32_t addr,uint8_t hOff,uint8_t lOff,uint32_t value)
{
	uint32_t temp=read_reg(addr);
	uint32_t temp2=0xffffffff;
	uint32_t temp3=value << lOff;
	for(uint8_t i=lOff;i<=hOff;i++){
		temp2 &= ~BIT(i);
	}
	temp = temp & temp2;
	temp = temp |temp3;
	write_reg(addr,temp);
}

static void HalRfWakeupHandler(void){
  NVIC_SetPriority((IRQn_Type)BLE_IRQn, IRQ_PRIO_REALTIME);
  NVIC_SetPriority((IRQn_Type)TIM_IRQn, IRQ_PRIO_HIGH);
}


/**
* @fn void HalSystemInit(void)
* @brief This function process for system initial,you can select diff source,such as RC_32M XTAL_16M and so on
* @param NONE 
* @return NONE.
*/
void HalSystemInit(void){
    init_config();
    RegisterISR(HardFault_IRQn,HardFault_Handler);
    RegisterISR(TIM_IRQn,TIM1To4_IRQHandler);
    
    HalPwrmgrInit();
    HalPwrmgrRegister(MOD_USR0, NULL, HalRfWakeupHandler);
}





