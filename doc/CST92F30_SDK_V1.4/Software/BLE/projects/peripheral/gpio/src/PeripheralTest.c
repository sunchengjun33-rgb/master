#include "PeripheralTest.h"
#include "OSAL.h"
#include "log.h"
#include "gpio.h"
#include "pwrmgr.h"
#include "key.h"

static uint8 peripheralTest_TaskID;   // Task ID for internal task/event processing

/**
* @fn void sample_gpio_init(void)
* @brief Initialize gpio function
* @param NONE.
* @return NONE.
*/
void sample_gpio_init(void)
{
	HalKeyInit(peripheralTest_TaskID, KEY_WORK_MODE_INT);
	HalKeyAdd(P14,HIGH_LEVEL);
	HalKeyAdd(P13,HIGH_LEVEL);
	HalGpioPinInit(P15,GPIO_MODE_OUT,GPIO_PUPD_DOWN);
	HalGpioSet(P15,Bit_RESET);
}


/**
* @fn void PeripheralTest_Init(uint8 task_id)
* @brief Initialization function for the Peripheral Test Task.
*		 It calls gpio sample initialization function and sets a
*		 timer to call USR_TEST_TIMER1_EVT events.
* @param task_id: the ID assigned by OSAL.  This ID will be
*                 used to send messages and set timers.
* @return  none
*/
void PeripheralTest_Init(uint8 task_id)
{
	peripheralTest_TaskID = task_id;

	sample_gpio_init();

	VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 1002);
}

/**
* @fn static void PeripheralTest_ProcessOSALMsg( osal_event_hdr_t *pMsg )
* @brief Process an incoming task message.
* @param pMsg - message to process.
* @return NONE.
*/
static void PeripheralTest_ProcessOSALMsg( osal_event_hdr_t *pMsg )
{
    switch ( pMsg->event )
    {  
		case KEY_MSG_EVENT:
			if(pMsg->status != KEY_STATE_UNKNOWN) {
				KeyMsg_t *msg = (KeyMsg_t *)pMsg;
				if(msg->hdr.status == KEY_STATE_SHORT_PRESS) {
					LOG("P%d",msg->pin);
				}
				else if(msg->hdr.status == KEY_STATE_LONG_PRESS) {
					LOG("L");
				}
				else if(msg->hdr.status == KEY_STATE_HOLD_PRESS) {
					LOG("H");
				}
				else if(msg->hdr.status == KEY_STATE_SHORT_UP) {
					LOG(" Up\r\n");
					if(HalGpioGet(P15)) {
						LOG("LED Off\r\n");
						HalPwrmgrUnlock(MOD_GPIO);	//when GPIO output low, there are not current for LED, so it can unlock the cpu to enter sleep
						HalGpioSet(P15,Bit_RESET);
					}
					else {
						LOG("LED On\r\n");
						HalPwrmgrLock(MOD_GPIO);	//when GPIO output high, there are strong current for LED, so should lock the cpu to avoid to enter sleep
						HalGpioSet(P15,Bit_SET);
					}
				}
				else if(msg->hdr.status == KEY_STATE_LONG_UP) {
					LOG(" LongUp\r\n");
				}
			}
			break;
		default:
			// do nothing
			break;
    }
}

/**
* @fn uint16 PeripheralTest_ProcessEvent( uint8 task_id, uint16 events )
* @brief Peripheral Test Task event processor.  This function
		 is called to process USR_TEST_TIMER1_EVT events for the task.
* @param task_id:The OSAL assigned task ID.
* @param events:events to process adc sample function.
* @return NONE.
*/
uint16 PeripheralTest_ProcessEvent( uint8 task_id, uint16 events )
{
	VOID task_id; // OSAL required parameter that isn't used in this function
	if ( events & SYS_EVENT_MSG )
    {
        uint8 *pMsg;

        if ( (pMsg = osal_msg_receive( peripheralTest_TaskID )) != NULL )
        {
            PeripheralTest_ProcessOSALMsg( (osal_event_hdr_t *)pMsg );

            // Release the OSAL message
            VOID osal_msg_deallocate( pMsg );
        }

        // return unprocessed events
        return (events ^ SYS_EVENT_MSG);
    }
	if(events & KEY_SCAN_TIMER_EVT){
		HalKeyScanTimerEvtProcess();
		//LOG("+");
		return ( events ^ KEY_SCAN_TIMER_EVT );
	}
	
	if(events & USR_TEST_TIMER1_EVT){
		VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 1002);
		return ( events ^ USR_TEST_TIMER1_EVT );
    }  
	// Discard unknown events
    return 0;
}


