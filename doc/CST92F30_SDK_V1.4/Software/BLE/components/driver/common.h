#ifndef __COMMON__H__
#define __COMMON__H__
#include "types.h"
#include "rcc.h"

#define TIMER3_PERIOD        	(4000000) // timer3 frequency is 4MHz, when count to 1s, the count will be clear
#define TIME_DELTA(x,y)         ( (x<=y) ? y-x : TIMER3_PERIOD-x+y )
#define RTC_PERIOD				(0x01000000)
#define RTC_DELTA(x,y)			( (x>=y) ? x-y : RTC_PERIOD-y+x )

void delay_RTCCount(uint32_t time_RTC);
void delay_ms(uint32_t time_ms);
void delay_us(uint32_t time_us);

void subWriteReg(uint32_t addr,uint8_t hOff,uint8_t lOff,uint32_t value);
void HalSystemInit(void);
#endif
