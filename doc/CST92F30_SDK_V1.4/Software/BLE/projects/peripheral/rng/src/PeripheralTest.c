/**************************************************************************************************
  Filename:       simpleBLEPeripheral.c
  Revised:        
  Revision:       

  Description:    This file contains the Simple BLE Peripheral sample application
                  

**************************************************************************************************/

/*********************************************************************
 * INCLUDES
 */

#include "OSAL.h"
#include "log.h"
#include "PeripheralTest.h"

#include "rng.h"

static uint8 peripheralTest_TaskID;   // Task ID for internal task/event processing

void sample_rng_init()
{	
	LOG("RNG Test\r\n");
}

void sample_rng_test()
{
    uint32_t dat;
	dat = HalRngGetValue();
	LOG("Random=%08x\r\n",dat);
}

void PeripheralTest_Init(uint8 task_id)
{
	peripheralTest_TaskID = task_id;
	
	sample_rng_init();
	VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 1000);
}

uint16 PeripheralTest_ProcessEvent( uint8 task_id, uint16 events )
{
	VOID task_id; // OSAL required parameter that isn't used in this function
	if(events & USR_TEST_TIMER1_EVT){
		sample_rng_test();
        VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 1000);
		return ( events ^ USR_TEST_TIMER1_EVT );
    }  
	// Discard unknown events
    return 0;
}
