#ifndef __KEY_H
#define __KEY_H
#include "types.h"
#include "cst92f30.h"
#include "gpio.h"
#include "osal.h"

/*
 * DEFINES
 ****************************************************************************************
 */
#define KEY_MAX_NUM 			8			//!< the maximum number of key

#define KEY_MSG_EVENT			0xF0		//!< key message event
#define KEY_SCAN_TIMER_EVT		0x4000		//!< key scan timer event, the timer interval is according to KEY_SCAN_UNIT_TIME
#define KEY_SCAN_UNIT_TIME		20			//!< key scan unit time, it's 20ms

#define KEY_DEBONCE_TIME		2			//!< key debonce time: 2*20=40ms
#define KEY_LONG_TIME			40			//!< key long press time: 40*20=800ms
#define KEY_HOLD_TIME			10			//!< key hold press time: 10*20=200ms

/*
 * ENUMERATION DEFINITIONS
 *****************************************************************************************
 */
typedef enum{
	LOW_LEVEL = 0x00,						//!< low level when key is idle
	HIGH_LEVEL = 0x01,						//!< high level when key is idle
}KeyIdleLevel_t;

/**
* @enum KeyState_t
* @brief key state
*/
typedef enum{
	KEY_STATE_IDLE = 0x00,					//!< key is in idle state. 
	KEY_STATE_DEBONCE_PRESS,				//!< key is in debonce state when press. 
	KEY_STATE_SHORT_PRESS,					//!< key is in short press state. it can send out message when key is in the state
	KEY_STATE_LONG_PRESS,					//!< key is in long press state. it can send out message when key is in the state
	KEY_STATE_HOLD_PRESS,					//!< key is in hold press state. it can send out message when key is in the state
	
	KEY_STATE_SHORT_UP,						//!< key is in short up state. it can send out message when key is in the state
	KEY_STATE_LONG_UP,						//!< key is in long up state. it can send out message when key is in the state
	KEY_STATE_UNKNOWN = 0xFF,				//!< key state is unknown.
}KeyState_t;

/**
* @enum KeyWorkMode_t
* @brief key work mode
*/
typedef enum {
	KEY_WORK_MODE_POLLING = 0,				//!< polling mode, when pin < P18, it can use int mode, otherwise it should use polling mode
	KEY_WORK_MODE_INT = 1,					//!< interrupt mode, the average current in this mode is lower than polling mode
}KeyWorkMode_t;

/**
* @enum KeyMsg_t
* @brief key message struct
*/
typedef struct {
	osal_event_hdr_t hdr;					//!< hdr.event is KEY_MSG_EVENT, hdr.status refernce KeyState_t
	GpioPin_t pin;							//!< key pin when key event is occure
}KeyMsg_t;

ErrCode_t HalKeyInit(uint8_t task_id, KeyWorkMode_t workMode);
ErrCode_t HalKeyAdd(GpioPin_t pin, KeyIdleLevel_t idleLevel);
ErrCode_t HalKeyDelete(GpioPin_t pin);
void HalKeyScanTimerEvtProcess(void);
KeyState_t HalKeyGetState(GpioPin_t pin);

#endif
