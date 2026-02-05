#include "PeripheralTest.h"
#include "OSAL.h"
#include "log.h"
#include "flash.h"


static uint8 peripheralTest_TaskID;   // Task ID for internal task/event processing

/**
* @fn void printfFuncHex(const char *fun, int line, char *str, uint8_t *dat, int len)
* @brief print input data in hex
* @param fun: print function name
* @param line: Print line number 
* @param str: print data in string
* @param dat: print data in hex
* @param len: length of data
* @return NONE.
*/
void printfFuncHex(const char *fun, int line, char *str, uint8_t *dat, int len)
{
	LOG("%s(%d):%s:", fun, line, str);
	for (int ii = 0; ii < len; ii++)
	{
		LOG("%02X ", dat[ii]);
	}
	LOG("\n");
}


/**
* @fn void printfFuncChar(const char *fun, int line, char *str, uint8_t *dat, int len)
* @brief print input data in char
* @param fun: print function name
* @param line: Print line number 
* @param str: print data in string
* @param dat: print data in hex
* @param len: length of data
* @return NONE.
*/
void printfFuncChar(const char *fun, int line, char *str, uint8_t *dat, int len)
{
	LOG("%s(%d):%s:", fun, line, str);
	for (int ii = 0; ii < len; ii++)
	{
		LOG("%c", dat[ii]);
	}
	LOG("\n");
}

/**
* @fn void sample_flash_start(void)
* @brief flash sample function
* @param NONE
* @return NONE.
*/
void sample_flash_start(void)
{
	char *str = "1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ++++1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ----1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ****1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ%%%%1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ####1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ@@@@1234567890abcdef";
    uint8_t tempStr[257] = {0};
    
    static char step = 0;
    switch (step%10){
        case 1:{
            uint8_t tempDeviceId[4] = {0};
            osal_memset(tempDeviceId, 0, sizeof(tempDeviceId));
            HalFlashDeviceIdRead(tempDeviceId);
            printfFuncHex(__func__, __LINE__, "Device ID", tempDeviceId, 3);
        }break;
        case 2:{
            uint8_t tempUniqueId[17] = {0};
            osal_memset(tempUniqueId, 0, sizeof(tempUniqueId));
            HalFlashUniqueIdRead(tempUniqueId);
            printfFuncHex(__func__, __LINE__, "Unique ID", tempUniqueId, 16);
        }break;
        case 3:{
            HalFlashErase(0x00005);
            HalFlashErase(0x00006);
            osal_memset(tempStr, 0, sizeof(tempStr));
            HalFlashRead(0x00005F80, tempStr, osal_strlen(str));
            printfFuncHex(__func__, __LINE__, "READ After Erase", tempStr, osal_strlen(str));
        }break;
        case 4:{
            HalFlashWrite(0x00005F80, (uint8_t *)str, (osal_strlen(str) / 2));
            HalFlashWrite(0x00006000, (uint8_t *)(str + (osal_strlen(str) / 2)), (osal_strlen(str) / 2));
            osal_memset(tempStr, 0, sizeof(tempStr));
            HalFlashRead(0x00005F80, tempStr, osal_strlen(str));
            printfFuncChar(__func__, __LINE__, "READ After Write", tempStr, osal_strlen(str));
        }break;
        case 5:{
            HalFlashErase(0x00005);
            HalFlashErase(0x00006);
            osal_memset(tempStr, 0, sizeof(tempStr));
            HalFlashRead(0x00005F80, tempStr, osal_strlen(str));
            printfFuncHex(__func__, __LINE__, "READ After Erase", tempStr, osal_strlen(str));
        }break;
        case 6:{
            LOG("%s(%d):%s:%d\n", __func__, __LINE__, "erase sector 0", HalFlashErase(0));
        }break;
        case 7:{
            LOG("%s(%d):%s:%d\n", __func__, __LINE__, "Write overflow", HalFlashWrite(0x00005F80, (uint8_t *)str, osal_strlen(str)));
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
 *          It sets a timer to call USR_TEST_TIMER1_EVT events.
 *
 * @param   task_id - the ID assigned by OSAL.  This ID will be
 *                    used to send messages and set timers.
 *
 * @return  none
 */
void PeripheralTest_Init(uint8 task_id)
{
	peripheralTest_TaskID = task_id;

	VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 502);
}


/*********************************************************************
 * @fn      SimpleBLEPeripheral_ProcessEvent
 *
 * @brief   Peripheral Test Task event processor.  This function
 *          is called to process USR_TEST_TIMER1_EVT events for the task. 
 * @param   task_id  - The OSAL assigned task ID.
 * @param   events - events to process flash sample function.
 *
 * @return  events not processed
 */
uint16 PeripheralTest_ProcessEvent( uint8 task_id, uint16 events )
{
	VOID task_id; // OSAL required parameter that isn't used in this function
	
	if(events & USR_TEST_TIMER1_EVT){
        static uint8_t testNum = 0;
		sample_flash_start();
        if(++testNum < 20){
            VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 502);
        }
		return ( events ^ USR_TEST_TIMER1_EVT );
    }  
	// Discard unknown events
    return 0;
}


