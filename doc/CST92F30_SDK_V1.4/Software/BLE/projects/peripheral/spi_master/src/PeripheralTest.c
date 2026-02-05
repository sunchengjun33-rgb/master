#include "PeripheralTest.h"
#include "OSAL.h"
#include "log.h"
#include "spi.h"
#include <stdio.h>


static uint8 peripheralTest_TaskID;   // Task ID for internal task/event processing

/**
* @fn void sample_spi_master_init()
* @brief Initialize spi master function
* @param NONE
* @return NONE.
*/
void sample_spi_master_init()
{
	SpiCfg_t cfg;
	cfg.spiCs = P31;
	cfg.spiSck = P32;
	cfg.spiMiso = P33;
	cfg.spiMosi = P34;
	cfg.spiRole = SPI_ROLE_MASTER;
	cfg.spiMode = SPI_MODE0;
	cfg.spiDataWidth = SPI_DATA_WIDTH_8BIT;
	cfg.spiWorkMode = SPI_WORK_MODE_INT;
	cfg.evtHdlCB = NULL;
	cfg.spiFrequency = 400000;
	cfg.spiSoftCS = FALSE;
	HalSpiInit(SPI0, &cfg);
	LOG("SPI Master Init\r\n");
}

/**
* @fn void sample_spi_master_start(void)
* @brief spi master sample function
* @param NONE
* @return NONE.
*/
void sample_spi_master_start(void)
{
    static uint8_t step = 0;
    char   *txBuf = "1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ+-*@";
    uint8_t  txBuffer[20] = {0};
    uint8_t  rxBuffer[20] = {0};
    switch(step%4){
        case 0:{
            osal_memset(txBuffer, 0, sizeof(txBuffer));
            sprintf((char*)txBuffer, "SLEN%d",40);
            HalSpiMasterTransfer(SPI0, (uint8_t *)txBuffer, NULL, osal_strlen((char*)txBuffer));
		}break;
		
        case 1:{
            HalSpiMasterTransfer(SPI0, (uint8_t *)txBuf, NULL,40);
            LOG("spi master send ok----------\n");
        }break;

        case 2:{
            osal_memset(rxBuffer, 0, sizeof(rxBuffer));
            osal_memset(txBuffer, 0, sizeof(txBuffer));
            sprintf((char*)txBuffer, "RLEN%d",16);
            HalSpiMasterTransfer(SPI0, (uint8_t *)txBuffer, NULL, osal_strlen((char*)txBuffer));
		}break;
		
        case 3:{
            HalSpiMasterTransfer(SPI0, NULL, rxBuffer, 16);
			while(HalSpiGetTransferComplete(SPI0) != ERR_NONE);
            LOG("%s(%d):%s\n", __func__, __LINE__, rxBuffer);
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
 *          It calls spi master sample initialization function and sets a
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
	sample_spi_master_init();
	VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 1002);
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
		sample_spi_master_start();
        if(++testNum < 20){
            VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 1002);
        }
		return ( events ^ USR_TEST_TIMER1_EVT );
    }  
	// Discard unknown events
    return 0;
}


