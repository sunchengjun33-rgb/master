#include "PeripheralTest.h"
#include "OSAL.h"
#include "log.h"
#include <stdio.h>
#include "spi.h"

static uint8 peripheralTest_TaskID;   // Task ID for internal task/event processing

/**
* @fn int str2int(const char *str)
* @brief change string type data to int type data
* @param str: input string type data
* @return output int type data.
*/
int str2int(const char *str)
{
	int temp = 0;
	const char *ptr = str;
	if (*str == '-' || *str == '+')
	{
		str++;
	}
	while (*str != 0)
	{
		if ((*str < '0') || (*str > '9'))
		{
			break;
		}
		temp = temp * 10 + (*str - '0');
		str++;
	}
	if (*ptr == '-')
	{
		temp = -temp;
	}
	return temp;
}

char    *slaveTxBuf = "1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ+-*@";
uint32_t slaveTxLen = 0;

uint8_t  slaveRxBuf[64] = {0};
uint32_t slaveRxLen = 0;
uint32_t slaveRxNum = 0;
uint8_t slaveRxEnable = 0;

/**
* @fn void UserSpiHandle(SpiEvt_t *pevt)
* @brief spi slave recvice callback function.
* @param pevt:  spi transfer data
* @return NONE.
*/
void UserSpiHandle(SpiEvt_t *pevt)
{
	uint8_t i;
    static uint8_t sendNum = 0;
	switch (pevt->type)
	{
        case SPI_EVT_TYPE_SLAVE_RX_DATA:
			for(i=0;i<pevt->len;i++) {
				slaveRxBuf[slaveRxLen+i] = pevt->data[i];
			}
			slaveRxLen += pevt->len;
			if(slaveRxLen >=6 && osal_memcmp(slaveRxBuf, "RLEN", osal_strlen("RLEN"))) {
				slaveTxLen = str2int((char *)(slaveRxBuf + (osal_strlen("RLEN"))));
				LOG("Rx:%d",slaveTxLen);
				HalSpiSlaveTxPrepare(SPI0,(uint8_t *)slaveTxBuf, slaveTxLen);
				if(++sendNum >= 5){
					VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 2002);
				}
				slaveRxLen = 0;
				osal_memset(slaveRxBuf,0,sizeof(slaveRxBuf));
				slaveRxEnable = 0;
			}
			else if(slaveRxLen >=6 && osal_memcmp(slaveRxBuf, "SLEN", osal_strlen("SLEN"))) {
				slaveRxLen = str2int((char *)(slaveRxBuf + (osal_strlen("SLEN"))));
				osal_memset(slaveRxBuf,0,sizeof(slaveRxBuf));
				LOG("Tx:%d",slaveRxLen);
				slaveRxNum = slaveRxLen;
				slaveRxLen = 0;
				slaveRxEnable = 1;
				HalSpiRxFIFOThresholdConfig(SPI0,7);
			}
			else if(slaveRxEnable){
				if(slaveRxLen >= slaveRxNum){
					HalSpiRxFIFOThresholdConfig(SPI0,0);
					LOG("spi slave :dataLen:%d,data:%s\n",slaveRxLen,slaveRxBuf);
					slaveRxEnable = 0;
					slaveRxLen = 0;
					osal_memset(slaveRxBuf,0,sizeof(slaveRxBuf));
				}
			}
			else if(slaveRxLen >7) {
				slaveRxLen = 0;
				osal_memset(slaveRxBuf,0,sizeof(slaveRxBuf));
			}
			break;
		default:
			break;
	}
}

/**
* @fn void sample_spi_salve_init()
* @brief Initialize spi slave function
* @param NONE
* @return NONE.
*/
void sample_spi_slave_init()
{
	SpiCfg_t cfg;

	cfg.spiCs = P31;
	cfg.spiSck = P32;
	cfg.spiMiso = P33;
	cfg.spiMosi = P34;
	cfg.spiRole = SPI_ROLE_SLAVE;
	cfg.spiMode = SPI_MODE0;
	cfg.spiDataWidth = SPI_DATA_WIDTH_8BIT;
	cfg.evtHdlCB = UserSpiHandle;
	cfg.spiFrequency = 400000;
	HalSpiInit(SPI0, &cfg);
	HalSpiSlaveTransferCmd(SPI0, ENABLE);
	LOG("SPI Slave Init\r\n");
}

/*********************************************************************
 * PUBLIC FUNCTIONS
 */

/*********************************************************************
 * @fn      SimpleBLEPeripheral_Init
 *
 * @brief   Initialization function for the Peripheral Test Task.
 *          It calls spi slave sample initialization function.
 *
 * @param   task_id - the ID assigned by OSAL.  This ID will be
 *                    used to send messages and set timers.
 *
 * @return  none
 */
void PeripheralTest_Init(uint8 task_id)
{
	peripheralTest_TaskID = task_id;
	sample_spi_slave_init();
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
        HalSpiSlaveTransferCmd(SPI0, DISABLE);
		return ( events ^ USR_TEST_TIMER1_EVT );
    }  
	// Discard unknown events
    return 0;
}


