#ifndef __PERIPHERALTEST_H
#define __PERIPHERALTEST_H

#include "types.h"

#define USR_TEST_TIMER1_EVT                        	   0x0001

void PeripheralTest_Init(uint8 task_id);
uint16 PeripheralTest_ProcessEvent( uint8 task_id, uint16 events );


#endif
