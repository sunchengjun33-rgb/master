#include "PeripheralTest.h"
#include "OSAL.h"
#include "log.h"
#include <stdio.h>

#include "uart.h"
#include "gpio.h"
#include "pwrmgr.h"

#define UART_BUF_SIZE	0x200
#define WAKEUP_PIN		P31
typedef struct {
	uint16_t buf_wr;
	uint16_t buf_rd;
	uint8_t buf[UART_BUF_SIZE];
}UartBuf_t;

static uint8 peripheralTest_TaskID;   // Task ID for internal task/event processing
static UartBuf_t uartBuf;
/**
* @fn void gpioNegedgeHandler(GpioPin_t pin, GpioWkupType_t type)
* @brief BLE wakeup handler function.
* @param[in] pin: specifies the port bits.
* @param[in] type: interrupt signal type, reference GpioWkupType_t
* @return NONE.
*/
void gpioNegedgeHandler(GpioPin_t pin, GpioWkupType_t type)
{
	LOG("Wakeup\r\n");
    if(HalGpioGet(WAKEUP_PIN) == 0){
		HalPwrmgrLock(MOD_GPIO);
        VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 50);
    }
}

/**
* @fn void uartReceiveCallback(UartEvt_t *evt)
* @brief Uart receive callback function.
* @param evt:  uart event information.
* @return NONE.
*/
void uartReceiveCallback(UartEvt_t *evt)
{
	uint16_t i;
	for(i=0;i<evt->len;i++) {
		uartBuf.buf[(uartBuf.buf_wr+i)&(UART_BUF_SIZE-1)] = evt->data[i];
	}
	uartBuf.buf_wr += evt->len;
	osal_set_event(peripheralTest_TaskID,USR_UART_RCV_DATA);
}

/**
* @fn void sample_uart_init(void)
* @brief Initialize uart function
* @param NONE.
* @return NONE.
*/
void sample_uart_init(void)
{
	LOG("UART Test\r\n");
	osal_memset(&uartBuf, 0, sizeof(uartBuf));
    HalGpioPinInit(WAKEUP_PIN,GPIO_MODE_IN,GPIO_PUPD_UP);
    HalGpioWkupConfig(WAKEUP_PIN,GPIO_WKUP_NEGEDGE);
	HalGpioRegister(WAKEUP_PIN,NULL,gpioNegedgeHandler);
    HalUartRegister(uartReceiveCallback);
}

/**
* @fn void sample_gpioWakeupCheck(void)
* @brief GPIO wakeup check
* @param NONE
* @return NONE.
*/
void sample_gpioWakeupCheck(void)
{
    if(HalGpioGet(WAKEUP_PIN) == 0){
        HalPwrmgrLock(MOD_GPIO);
        VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 50);
    }
    else{
        HalPwrmgrUnlock(MOD_GPIO);
		LOG("Sleep\r\n");
    }
}

/*********************************************************************
 * PUBLIC FUNCTIONS
 */

/*********************************************************************
 * @fn      SimpleBLEPeripheral_Init
 *
 * @brief   Initialization function for the Peripheral Test Task.
 *          It calls uart sample initialization function and sets a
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
	sample_uart_init();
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
	
	if(events & USR_UART_RCV_DATA) {
		while(uartBuf.buf_rd != uartBuf.buf_wr) {
			HalUartSendByte(uartBuf.buf[(uartBuf.buf_rd++)&(UART_BUF_SIZE-1)]);
		}
		return ( events ^ USR_UART_RCV_DATA );
	}
	// Discard unknown events
    return 0;
}


