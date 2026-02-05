#include "cst92f30.h"
#include "app_config.h"
#include "gpio.h"
#include "pwrmgr.h"
#include "log.h"
#include "key.h"

/**
* @enum KeyCfg_t
* @brief key configure struct
*/
typedef struct {
	GpioPin_t pin;							//!< key pin
	KeyIdleLevel_t idleLevel;				//!< the GPIO level when key is idle
	uint8_t enable;							//!< key is enable
}KeyCfg_t;

/**
* @enum KeyCtl_t
* @brief key control struct
*/
typedef struct {
	bool    	enable;
	uint8_t 	keyNum;
	bool		keyScanFlag;
	KeyWorkMode_t workMode;
	KeyCfg_t	cfg[KEY_MAX_NUM];
	KeyState_t  state[KEY_MAX_NUM];
	bool		keyGpioState[KEY_MAX_NUM];
	uint32_t 	keyStableTime[KEY_MAX_NUM];
}KeyCtl_t;

static uint8 key_TaskID;	//task id for key process
static KeyCtl_t keyCtl;

/**
* @fn static void HalKeyInterruptHandler(GpioPin_t pin, GpioWkupType_t type)
* @brief key interrupt handler
* @param[in] pin: specifies the port bits.
* @param[in] type: interrupt signal type, reference GpioWkupType_t
* @return none.
*/
static void HalKeyInterruptHandler(GpioPin_t pin, GpioWkupType_t type)
{
	HalGpioUnregister(pin);
	if(keyCtl.keyScanFlag == FALSE) {
		osal_start_timerEx(key_TaskID, KEY_SCAN_TIMER_EVT, KEY_SCAN_UNIT_TIME);
		keyCtl.keyScanFlag = TRUE;
	}
}
/**
* @fn ErrCode_t HalKeyInit(uint8_t task_id, KeyWorkMode_t workMode)
* @brief key initialize
* @param[in] task_id: task id for key process
* @param[in] workMode: key work mode, polling mode or interrupt mode, reference KeyWorkMode_t
* @return error code.
*/
ErrCode_t HalKeyInit(uint8_t task_id, KeyWorkMode_t workMode)
{
	if (keyCtl.enable) {
        return ERR_BUSY;
    }
	key_TaskID = task_id;
	osal_memset(&keyCtl, 0, sizeof(keyCtl));
	keyCtl.enable = TRUE;
	keyCtl.workMode = workMode;
	HalGpioInit();
	return ERR_NONE;
}
/**
* @fn ErrCode_t HalKeyAdd(GpioPin_t pin, KeyIdleLevel_t idleLevel)
* @brief add key
* @param[in] pin: key gpio pin
* @param[in] idleLevel: gpio level when key is idle. 
* @return error code.
*/
ErrCode_t HalKeyAdd(GpioPin_t pin, KeyIdleLevel_t idleLevel)
{
	uint8_t i;
	for(i=0;i<KEY_MAX_NUM;i++) {
		if(keyCtl.cfg[i].enable == FALSE) {
			break;
		}
	}
	if(i >= KEY_MAX_NUM) {
		return ERR_NO_MEM;
	}
	if(keyCtl.keyNum == 0) {	//don't have key 
		if(keyCtl.workMode == KEY_WORK_MODE_POLLING) {
			osal_start_timerEx(key_TaskID, KEY_SCAN_TIMER_EVT, KEY_SCAN_UNIT_TIME);
			keyCtl.keyScanFlag = TRUE;
		}
		else {
			keyCtl.keyScanFlag = FALSE;
		}
	}
	keyCtl.cfg[i].pin = pin;
	keyCtl.cfg[i].idleLevel = idleLevel;
	keyCtl.cfg[i].enable = TRUE;
	keyCtl.state[i] = KEY_STATE_IDLE;
	keyCtl.keyNum++;
	//init GPIO
	if(idleLevel == LOW_LEVEL) {
		HalGpioPinInit(pin,GPIO_MODE_IN,GPIO_PUPD_DOWN);
		HalGpioWkupConfig(pin,GPIO_WKUP_POSEDGE);
		if(keyCtl.workMode == KEY_WORK_MODE_INT && pin < NUMBER_OF_IRQ_PINS) {
			HalGpioRegister(pin,HalKeyInterruptHandler,NULL);
		}
	}
	else {
		HalGpioPinInit(pin,GPIO_MODE_IN,GPIO_PUPD_UP_STRONG);
		HalGpioWkupConfig(pin,GPIO_WKUP_NEGEDGE);
		if(keyCtl.workMode == KEY_WORK_MODE_INT && pin < NUMBER_OF_IRQ_PINS) {
			HalGpioRegister(pin,NULL,HalKeyInterruptHandler);
		}
	}
	return ERR_NONE;
}
/**
* @fn ErrCode_t HalKeyDelete(GpioPin_t pin)
* @brief delete key
* @param[in] pin: key gpio pin
* @return error code.
*/
ErrCode_t HalKeyDelete(GpioPin_t pin)
{
	uint8_t i;
	for(i=0;i<KEY_MAX_NUM;i++) {
		if(keyCtl.cfg[i].pin == pin && keyCtl.cfg[i].enable) {
			break;
		}
	} 
	if(i<KEY_MAX_NUM) {	//find the key
		keyCtl.cfg[i].enable = FALSE;
		keyCtl.keyNum--;
		//init GPIO
		HalGpioWkupConfig(pin,GPIO_WKUP_NONE);
		HalGpioUnregister(pin);
		return ERR_NONE;
	}
	return ERR_NOT_FOUND;
}
/**
* @fn void HalKeyScanTimerEvtProcess(void)
* @brief key scan process, it should be call when KEY_SCAN_TIMER_EVT event is occure
* @param[in] none.
* @return none.
*/
void HalKeyScanTimerEvtProcess(void)
{
	uint8_t i;
	bool state;
	KeyMsg_t *msg;
	uint8_t pressCnt = 0;
	for(i=0;i<keyCtl.keyNum;i++) {
		if(keyCtl.cfg[i].enable == FALSE) {	//key is disable
			continue;
		}
		state = HalGpioGet(keyCtl.cfg[i].pin);
		if(state == keyCtl.cfg[i].idleLevel || state != keyCtl.keyGpioState[i]) {
			//LOG(" %d,%d ",state,keyCtl.keyGpioState[i]);
			if(state != keyCtl.keyGpioState[i]) {
				pressCnt++;
			}
			if(keyCtl.keyStableTime[i] >= KEY_LONG_TIME) {	//long up
				keyCtl.state[i] = KEY_STATE_LONG_UP;
				msg = (KeyMsg_t *)osal_msg_allocate( (uint16)(sizeof ( KeyMsg_t )) );
				if(msg) {
					msg->hdr.event = KEY_MSG_EVENT;
					msg->hdr.status = keyCtl.state[i];
					msg->pin = keyCtl.cfg[i].pin;
					osal_msg_send(key_TaskID, (uint8_t *)msg);
				}
			}
			else if(keyCtl.keyStableTime[i] >= KEY_DEBONCE_TIME) {	//short up
				pressCnt++;
				keyCtl.state[i] = KEY_STATE_SHORT_UP;
				msg = (KeyMsg_t *)osal_msg_allocate( (uint16)(sizeof ( KeyMsg_t )) );
				if(msg) {
					msg->hdr.event = KEY_MSG_EVENT;
					msg->hdr.status = keyCtl.state[i];
					msg->pin = keyCtl.cfg[i].pin;
					osal_msg_send(key_TaskID, (uint8_t *)msg);
				}
			}
			keyCtl.keyStableTime[i] = 0;
			keyCtl.keyGpioState[i] = state;
			keyCtl.state[i] = KEY_STATE_IDLE;
		}
		else {	//key press
			keyCtl.keyStableTime[i]++;
			pressCnt++;
			if(keyCtl.keyStableTime[i] == KEY_DEBONCE_TIME) {	//key is press
				keyCtl.state[i] = KEY_STATE_SHORT_PRESS;
				msg = (KeyMsg_t *)osal_msg_allocate( (uint16)(sizeof ( KeyMsg_t )) );
				if(msg) {
					msg->hdr.event = KEY_MSG_EVENT;
					msg->hdr.status = keyCtl.state[i];
					msg->pin = keyCtl.cfg[i].pin;
					osal_msg_send(key_TaskID, (uint8_t *)msg);
				}
			}
			else if(keyCtl.keyStableTime[i] == KEY_LONG_TIME) {	//key is long press
				keyCtl.state[i] = KEY_STATE_LONG_PRESS;
				msg = (KeyMsg_t *)osal_msg_allocate( (uint16)(sizeof ( KeyMsg_t )) );
				if(msg) {
					msg->hdr.event = KEY_MSG_EVENT;
					msg->hdr.status = keyCtl.state[i];
					msg->pin = keyCtl.cfg[i].pin;
					osal_msg_send(key_TaskID, (uint8_t *)msg);
				}
			}
			else if(keyCtl.keyStableTime[i] == (KEY_LONG_TIME+KEY_HOLD_TIME)) {	//key is hold press
				keyCtl.keyStableTime[i] = KEY_LONG_TIME;
				keyCtl.state[i] = KEY_STATE_HOLD_PRESS;
				msg = (KeyMsg_t *)osal_msg_allocate( (uint16)(sizeof ( KeyMsg_t )) );
				if(msg) {
					msg->hdr.event = KEY_MSG_EVENT;
					msg->hdr.status = keyCtl.state[i];
					msg->pin = keyCtl.cfg[i].pin;
					osal_msg_send(key_TaskID, (uint8_t *)msg);
				}
			}
			else if(keyCtl.keyStableTime[i] < KEY_DEBONCE_TIME) {
				keyCtl.state[i] = KEY_STATE_DEBONCE_PRESS;
			}
		}
	}
	if(pressCnt == 0 && keyCtl.workMode == KEY_WORK_MODE_INT) {	//in interrupt mode, don't have key press, active GPIO interrupt
		for(i=0;i<keyCtl.keyNum;i++) {
			if(keyCtl.cfg[i].pin < NUMBER_OF_IRQ_PINS) {
				if(keyCtl.cfg[i].idleLevel == LOW_LEVEL) {
					HalGpioRegister(keyCtl.cfg[i].pin,HalKeyInterruptHandler,NULL);
				}
				else {
					HalGpioRegister(keyCtl.cfg[i].pin,NULL,HalKeyInterruptHandler);
				}
			}
		}
		keyCtl.keyScanFlag = FALSE;
		//LOG("Scan disable,%d\r\n",keyCtl.keyGpioState[0]);
	}
	else {
		osal_start_timerEx(key_TaskID, KEY_SCAN_TIMER_EVT, KEY_SCAN_UNIT_TIME);
	}
}
/**
* @fn KeyState_t HalKeyGetState(GpioPin_t pin)
* @brief get current key state
* @param[in] pin: key pin.
* @return key state, reference KeyState_t.
*/
KeyState_t HalKeyGetState(GpioPin_t pin)
{
	uint8_t i;
	for(i=0;i<KEY_MAX_NUM;i++) {
		if(keyCtl.cfg[i].pin == pin && keyCtl.cfg[i].enable) {
			break;
		}
	} 
	if(i<KEY_MAX_NUM) {	//find the key
		return keyCtl.state[i];
	}
	return KEY_STATE_UNKNOWN;
}
