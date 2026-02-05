#ifndef __RTC_H
#define __RTC_H

#include "types.h"
#include "cst92f30.h"
#include "OSAL_Clock.h"

#define REG_RTC_CC2                (*((volatile unsigned int *)(0x4000f034)))

#define RTC_CNT_RANGE 	0x1000000	//rtc counter is 24bits
#define RTC_CLK_FREQ	32768		//rtc clock frequency is 32.768KHz

void HalRtcGetTime(UTCTimeStruct *getTime);		//HalRtcUpdate or HalRtcGetTime function should be called periodically, the periodic time < 512s, recommend 60s
void HalRtcSetTime(UTCTimeStruct *setTime);
void HalRtcInit(void);

#endif

