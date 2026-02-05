#include "PeripheralTest.h"
#include "OSAL.h"
#include "log.h"
#include "pwm.h"

#define TOP_VALUE 1000

static uint8 peripheralTest_TaskID;   // Task ID for internal task/event processing

/**
* @fn void sample_pwm_init()
* @brief Initialize pwm function
* @param NONE
* @return NONE.
*/
void sample_pwm_init()
{
	PwmCfg_t cfg;
	cfg.pwmClk = PWM_CLK_DIV_NO;
	cfg.pwmPolarity = PWM_POLARITY_FALLING;
	cfg.pwmMode = PWM_MODE_UP;
	cfg.pwmTopVal = TOP_VALUE;
	cfg.pwmCmpVal = TOP_VALUE >> 3;
	cfg.pwmEnable = PWM_DISABLE;

	cfg.pwmPin = P14;
	HalPwmInit(PWM_CH_0, &cfg);
	cfg.pwmPin = P15;
	HalPwmInit(PWM_CH_1, &cfg);
	cfg.pwmPin = P13;
	HalPwmInit(PWM_CH_2, &cfg);
	cfg.pwmPin = P31;
	HalPwmInit(PWM_CH_3, &cfg);
	cfg.pwmPin = P32;
	HalPwmInit(PWM_CH_4, &cfg);
	cfg.pwmPin = P33;
	HalPwmInit(PWM_CH_5, &cfg);
}


/**
* @fn void sample_pwm_start()
* @brief pwm sample function
* @param NONE
* @return NONE.
*/
void sample_pwm_start()
{
	static uint8_t step = 0;
	switch(step%10){
		case 0:{
			HalPwmChannelEnable(PWM_CH_0, PWM_ENABLE);
			HalPwmChannelEnable(PWM_CH_1, PWM_ENABLE);
			HalPwmChannelEnable(PWM_CH_2, PWM_ENABLE);
			HalPwmChannelEnable(PWM_CH_3, PWM_ENABLE);
			HalPwmChannelEnable(PWM_CH_4, PWM_ENABLE);
			HalPwmChannelEnable(PWM_CH_5, PWM_ENABLE);
			HalPwmModuleEnable(PWM_ENABLE);
		}break;
		case 1:{
			HalPwmChannelEnable(PWM_CH_3, PWM_DISABLE);
			HalPwmChannelEnable(PWM_CH_4, PWM_DISABLE);
			HalPwmChannelEnable(PWM_CH_5, PWM_DISABLE);
		}break;
		case 2:{
			HalPwmChannelEnable(PWM_CH_3, PWM_ENABLE);
			HalPwmChannelEnable(PWM_CH_4, PWM_ENABLE);
			HalPwmChannelEnable(PWM_CH_5, PWM_ENABLE);
		}break;
		case 3:{
			HalPwmModuleEnable(PWM_DISABLE);
		}break;
		case 4:{
			HalPwmModuleEnable(PWM_ENABLE);
		}break;
		case 5:{
			HalPwmModuleEnable(PWM_DISABLE);
			HalPwmChannelEnable(PWM_CH_0, PWM_DISABLE);
			HalPwmChannelEnable(PWM_CH_1, PWM_DISABLE);
			HalPwmChannelEnable(PWM_CH_2, PWM_DISABLE);
			HalPwmChannelEnable(PWM_CH_3, PWM_DISABLE);
			HalPwmChannelEnable(PWM_CH_4, PWM_DISABLE);
			HalPwmChannelEnable(PWM_CH_5, PWM_DISABLE);
		}break;
	}
	step++;
}


/*********************************************************************
 * PUBLIC FUNCTIONS
 */

/*********************************************************************
 * @fn      SimpleBLEPeripheral_Init
 *
 * @brief   Initialization function for the Peripheral Test Task.
 *          It calls pwm sample initialization function and sets a
 *          timer to call USR_TEST_TIMER1_EVT events.
 *
 * @param   task_id - the ID assigned by OSAL.  This ID will be
 *                    used to send messages and set timers.
 *
 * @return  none
 */
void PeripheralTest_Init(uint8 task_id)
{
	peripheralTest_TaskID = task_id;
	sample_pwm_init();
	VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 502);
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
        static uint8_t testNum = 0;
		sample_pwm_start();
        if(++testNum < 20){
            VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 502);
        }
		return ( events ^ USR_TEST_TIMER1_EVT );
    }  
	// Discard unknown events
    return 0;
}


