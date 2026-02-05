#include "PeripheralTest.h"
#include "OSAL.h"
#include "log.h"
#include "wdt.h"

static uint8 peripheralTest_TaskID;   // Task ID for internal task/event processing

void sample_wdt_init( void )
{
	HalWdtInit(ENABLE, WDT_RSP_MODE_NO_INT, NULL);
	LOG("WDT Init\r\n");
	while(1) {
		//delay_ms(1500);
		delay_ms(2500);		//modify the delay parameter, you can test wdt. wdt timeout is 2.04 second.
		HalWdtFeed();
	}
	
}

void PeripheralTest_Init(uint8 task_id)
{
	peripheralTest_TaskID = task_id;
	sample_wdt_init();
	VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 2500);
}

uint16 PeripheralTest_ProcessEvent( uint8 task_id, uint16 events )
{
	VOID task_id; // OSAL required parameter that isn't used in this function
	if(events & USR_TEST_TIMER1_EVT){
		VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 2500);
		return ( events ^ USR_TEST_TIMER1_EVT );
    }  
	// Discard unknown events
    return 0;
}


