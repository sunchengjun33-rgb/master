#include "PeripheralTest.h"
#include "OSAL.h"
#include "log.h"
#include <stdio.h>
#include "OSAL_Clock.h"
#include "global_config.h"
#include "pwrmgr.h"
#include "rtc.h"

#define TRIGGER_PIN		P13
#define SOFT_RESET_PIN	P14

static uint8 peripheralTest_TaskID;   // Task ID for internal task/event processing

/**
* @fn void gpioNegedgeHandler(GpioPin_t pin, GpioWkupType_t type)
* @brief GPIO wakeup handler function.
* @param pin: specifies the port bits.
* @param type: interrupt signal type, reference GpioWkupType_t
* @return NONE.
*/
void gpioNegedgeHandler(GpioPin_t pin, GpioWkupType_t type)
{
    if(HalGpioGet(SOFT_RESET_PIN) == 0){
		HalPwrmgrLock(MOD_GPIO);
		VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 50);
		osal_set_event(peripheralTest_TaskID,USR_RESET_EVT);
    }
	else if(HalGpioGet(TRIGGER_PIN) == 0) {
		UTCTimeStruct rtcGetTime;
		HalPwrmgrLock(MOD_GPIO);
		VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 50);
		HalRtcGetTime(&rtcGetTime);		//this function should be called periodicly
		LOG("Current time: %d/%d/%d %d:%d:%d\r\n", rtcGetTime.year,rtcGetTime.month+1,rtcGetTime.day+1,rtcGetTime.hour,rtcGetTime.minutes,rtcGetTime.seconds);
	}
}
/**
* @fn void sample_gpioWakeupCheck(void)
* @brief GPIO wakeup check
* @param NONE
* @return NONE.
*/
void sample_gpioWakeupCheck(void)
{
    if(HalGpioGet(SOFT_RESET_PIN) == 0 || HalGpioGet(TRIGGER_PIN) == 0){
        HalPwrmgrLock(MOD_GPIO);
        VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 50);
    }
    else{
        HalPwrmgrUnlock(MOD_GPIO);
    }
}
/*********************************************************************
 * PUBLIC FUNCTIONS
 */

/*********************************************************************
 * @fn      SimpleBLEPeripheral_Init
 *
 * @brief   Initialization function for the Peripheral Test Task.
 *          It set a initialization value to rtc and sets a timer
 *          to call USR_TEST_TIMER1_EVT events.
 *
 * @param   task_id - the ID assigned by OSAL.  This ID will be
 *                    used to send messages and set timers.
 *
 * @return  none
 */
void PeripheralTest_Init(uint8 task_id)
{
	peripheralTest_TaskID = task_id;
	pGlobal_config[MAX_SLEEP_TIME] = 60000000;  //max sleep time is 60s 
    
	HalGpioPinInit(TRIGGER_PIN,GPIO_MODE_IN,GPIO_PUPD_UP);
    HalGpioWkupConfig(TRIGGER_PIN,GPIO_WKUP_NEGEDGE);
	HalGpioRegister(TRIGGER_PIN,NULL,gpioNegedgeHandler);
	
	HalGpioPinInit(SOFT_RESET_PIN,GPIO_MODE_IN,GPIO_PUPD_UP);
    HalGpioWkupConfig(SOFT_RESET_PIN,GPIO_WKUP_NEGEDGE);
	HalGpioRegister(SOFT_RESET_PIN,NULL,gpioNegedgeHandler);
	
	HalRtcInit();
}

/*********************************************************************
 * @fn      SimpleBLEPeripheral_ProcessEvent
 *
 * @brief   Peripheral Test Task event processor.  This function
 *          is called to process USR_TEST_TIMER1_EVT events for the task. 
 * @param   task_id  - The OSAL assigned task ID.
 * @param   events - events to process adc sample function.
 *
 * @return  events not processed
 */
uint16 PeripheralTest_ProcessEvent( uint8 task_id, uint16 events )
{
	VOID task_id; // OSAL required parameter that isn't used in this function
	if(events & USR_TEST_TIMER1_EVT){
		sample_gpioWakeupCheck();
		return ( events ^ USR_TEST_TIMER1_EVT );
    }  
	
	if(events & USR_RESET_EVT) {
		while(HalGpioGet(SOFT_RESET_PIN) == 0){
			delay_ms(10);
		}
		LOG("Reset\r\n");
		NVIC_SystemReset();
		return ( events ^ USR_RESET_EVT );
	}
	// Discard unknown events
    return 0;
}


