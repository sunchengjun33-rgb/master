#include "cst92f30.h"
#include "app_config.h"
#include "rtc.h"
#include "pwrmgr.h"
#include "log.h"
#include "OSAL_Clock.h"

/**
* @struct RtcCtl_t
* @brief RTC control information
*/
typedef struct {
	uint64_t prevUpdateBase;
	uint32_t prevUpdateTicks;
}RtcCtl_t;

static RtcCtl_t rtcCtl;

/**
* @fn static void HalRtcUpdate(void)
* @brief Update RTC time. this function or HalRtcGetTime(UTCTimeStruct *getTime) function should be called periodically, the periodic time < 512s, recommend 60s  
* @param none.
* @return none
*/
static void HalRtcUpdate(void)
{
	uint32_t tick;
	tick = clock_time_rtc();
	if(tick < rtcCtl.prevUpdateTicks) {
		rtcCtl.prevUpdateBase += RTC_CNT_RANGE;
	}
	rtcCtl.prevUpdateTicks = tick;
	REG_RTC_CC2 = (((rtcCtl.prevUpdateBase + rtcCtl.prevUpdateTicks)/RTC_CLK_FREQ)>>8)&0xffffff;
}
/**
* @fn void HalRtcGetTime(UTCTimeStruct *getTime)
* @brief Get RTC time. this function or HalRtcUpdate(void) function should be called periodically, the periodic time < 512s, recommend 60s  
* @param getTime: current time output value.
* @return none
*/
void HalRtcGetTime(UTCTimeStruct *getTime)
{
	uint64_t tickSum;
	uint32_t time;
	HalRtcUpdate();
	tickSum = rtcCtl.prevUpdateTicks + rtcCtl.prevUpdateBase;
	time = tickSum/RTC_CLK_FREQ;
	osal_ConvertUTCTime(getTime, time);
}
/**
* @fn void HalRtcSetTime(UTCTimeStruct *setTime)
* @brief Set RTC time. 
* @param setTime: time set value.
* @return none
*/
void HalRtcSetTime(UTCTimeStruct *setTime)
{
	uint64_t base;
	uint32_t tick;
	tick = clock_time_rtc();
	base = (uint64_t)osal_ConvertUTCSecs(setTime) * RTC_CLK_FREQ;
	rtcCtl.prevUpdateBase = base - tick;
	rtcCtl.prevUpdateTicks = tick;
	REG_RTC_CC2 = (((rtcCtl.prevUpdateBase + rtcCtl.prevUpdateTicks)/RTC_CLK_FREQ)>>8)&0xffffff;
}

/**
* @fn void HalRtcInit(void)
* @brief RTC Init. 
* @param none.
* @return none.
*/
void HalRtcInit(void)
{
	uint32_t rtcValue;
	UTCTimeStruct setTime;
	//REG_RCC_PMCTL1 |= (3<<17);
	rtcValue = REG_RTC_CC2 & 0xffffff;
	if(rtcValue == 0) {	//RTC don't be initized, init RTC
		//set time:2019.1.1 00:00:00
		setTime.year = 2019;
		setTime.month = 0;
		setTime.day = 0;
		setTime.hour = 0;
		setTime.minutes = 0;
		setTime.seconds = 0;
		
		HalRtcSetTime(&setTime);
		LOG("InitTime: %d/%d/%d %d:%d:%d\r\n", setTime.year,setTime.month+1,setTime.day+1,setTime.hour,setTime.minutes,setTime.seconds);
	}
	else {	//system reset
		rtcCtl.prevUpdateBase = (uint64_t)(rtcValue<<8)*RTC_CLK_FREQ;
		rtcCtl.prevUpdateTicks = 0;
		LOG("Recover Time\r\n");
	}
	HalPwrmgrRegister(MOD_RTC,NULL,HalRtcUpdate);
}

