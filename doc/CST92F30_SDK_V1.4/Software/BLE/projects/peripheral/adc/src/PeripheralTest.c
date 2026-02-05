#include "PeripheralTest.h"
#include "OSAL.h"
#include "log.h"
#include "adc.h"


static uint8 peripheralTest_TaskID;   // Task ID for internal task/event processing
static uint16_t adcAverageValue;
/**
* @fn static void adc_evt(adcEvent_t *pev)
* @brief print adc channle and value
* @param pev: adc value information
* @return NONE.
*/
static void adc_evt(AdcEvt_t *pevt)
{
	uint8_t i;
	uint32_t adc_sum = 0;
	for (i = 0; i < pevt->size; i++)
	{
		adc_sum += (pevt->adcValue[i] & 0xfff);
	}
	adcAverageValue= adc_sum/pevt->size;
}

/**
* @fn void sample_adc_init()
* @brief Initialize adc function
* @param NONE
* @return NONE.
*/
void sample_adc_init()
{
	AdcCfg_t cfg;
	HalAdcInit();
	
	//P11,P12 is single mode, attenuation mode(0 < Vin < VDD, Rin = 18.28Kohm)
	cfg.isContinue = FALSE;
	cfg.isDifferential = FALSE;
	cfg.isHighResolution = FALSE;
	cfg.evtHdlCB = adc_evt;
	HalAdcChannelConfig(ADC_CH1P_P12, &cfg);
	HalAdcChannelConfig(ADC_CH1N_P11, &cfg);
	
	//P13,P14 is single mode, bypass mode(0 < Vin < 1V, Rin > 1Mohm)
	cfg.isContinue = FALSE;
	cfg.isDifferential = FALSE;
	cfg.isHighResolution = TRUE;
	cfg.evtHdlCB = adc_evt;
	HalAdcChannelConfig(ADC_CH2P_P14, &cfg);
	HalAdcChannelConfig(ADC_CH2N_P13, &cfg);
	
	//P15,P20 is differential mode, attenuation mode(0 < Vin < VDD, Rin = 18.28Kohm)
	cfg.isContinue = FALSE;
	cfg.isDifferential = TRUE;
	cfg.isHighResolution = FALSE;
	cfg.evtHdlCB = adc_evt;
	HalAdcChannelConfig(ADC_CH3DIFF, &cfg);
	
	LOG("ADC Init OK\n");
}

/**
* @fn void sample_adc_conversion()
* @brief adc sample function
* @param NONE
* @return NONE.
*/
void sample_adc_conversion()
{
	AdcCfg_t cfg;
	uint16_t adcValue;
	int32_t voltage;
	static uint8_t index = 0;
	//P11,P12 is single mode, attenuation mode(0 < Vin < VDD, Rin = 18.28Kohm)
	cfg.isContinue = FALSE;
	cfg.isDifferential = FALSE;
	cfg.isHighResolution = FALSE;
	cfg.evtHdlCB = adc_evt;
	
	
	switch(index%10){
		case 0:{
			HalAdcChannelSelect(ADC_CH1N_P11);
			adcValue = HalAdcPollingGetValue();
			voltage = HalAdcCalcVoltage(ADC_CH1N_P11, adcValue, FALSE, FALSE);
			LOG("P11 single attenuation polling mode ");
			LOG("adcVlue=0x%x, voltage=%d mV\n", adcValue, voltage);
		}break;
		case 1:{
			HalAdcChannelSelect(ADC_CH1P_P12);
			adcValue = HalAdcPollingGetValue();
			voltage = HalAdcCalcVoltage(ADC_CH1P_P12, adcValue, FALSE, FALSE);
			LOG("P12 single attenuation polling mode ");
			LOG("adcVlue=0x%x, voltage=%d mV\n", adcValue, voltage);
		}break;
		case 2:{
			HalAdcChannelSelect(ADC_CH2N_P13);
			adcValue = HalAdcPollingGetValue();
			voltage = HalAdcCalcVoltage(ADC_CH2N_P13, adcValue, TRUE, FALSE);
			LOG("P13 single bypass polling mode ");
			LOG("adcVlue=0x%x, voltage=%d mV\n", adcValue, voltage);
		}break;
		case 3:{
			HalAdcChannelSelect(ADC_CH2P_P14);
			adcValue = HalAdcPollingGetValue();
			voltage = HalAdcCalcVoltage(ADC_CH2P_P14, adcValue, TRUE, FALSE);
			LOG("P14 single bypass polling mode ");
			LOG("adcVlue=0x%x, voltage=%d mV\n", adcValue, voltage);
		}break;
		case 4:{
			HalAdcChannelSelect(ADC_CH3DIFF);
			adcValue = HalAdcPollingGetValue();
			voltage = HalAdcCalcVoltage(ADC_CH3DIFF, adcValue, FALSE, TRUE);
			LOG("P20/P15 differential attenuation polling mode ");
			LOG("adcVlue=0x%x, voltage=%d mV\n", adcValue, voltage);
		}break;
		
		
		
		case 5:{
			HalAdcChannelSelect(ADC_CH1N_P11);
			HalAdcStartConversion();
			while(HalGetAdcConvStatus());
			voltage = HalAdcCalcVoltage(ADC_CH1N_P11, adcAverageValue, FALSE, FALSE);
			LOG("P11 single attenuation int mode ");
			LOG("adcVlue=0x%x, voltage=%d mV\n", adcAverageValue, voltage);
		}break;
		case 6:{
			HalAdcChannelSelect(ADC_CH1P_P12);
			HalAdcStartConversion();
			while(HalGetAdcConvStatus());
			voltage = HalAdcCalcVoltage(ADC_CH1P_P12, adcAverageValue, FALSE, FALSE);
			LOG("P12 single attenuation int mode ");
			LOG("adcVlue=0x%x, voltage=%d mV\n", adcAverageValue, voltage);
		}break;
		case 7:{
			HalAdcChannelSelect(ADC_CH2N_P13);
			HalAdcStartConversion();
			while(HalGetAdcConvStatus());
			voltage = HalAdcCalcVoltage(ADC_CH2N_P13, adcAverageValue, TRUE, FALSE);
			LOG("P13 single bypass int mode ");
			LOG("adcVlue=0x%x, voltage=%d mV\n", adcAverageValue, voltage);
		}break;
		case 8:{
			HalAdcChannelSelect(ADC_CH2P_P14);
			HalAdcStartConversion();
			while(HalGetAdcConvStatus());
			voltage = HalAdcCalcVoltage(ADC_CH2P_P14, adcAverageValue, TRUE, FALSE);
			LOG("P14 single bypass int mode ");
			LOG("adcVlue=0x%x, voltage=%d mV\n", adcAverageValue, voltage);
		}break;
		case 9:{
			HalAdcChannelSelect(ADC_CH3DIFF);
			HalAdcStartConversion();
			while(HalGetAdcConvStatus());
			voltage = HalAdcCalcVoltage(ADC_CH3DIFF, adcAverageValue, FALSE, TRUE);
			LOG("P20/P15 differential int polling mode ");
			LOG("adcVlue=0x%x, voltage=%d mV\n", adcAverageValue, voltage);
		}break;
	}
	index++;
}


/*********************************************************************
 * PUBLIC FUNCTIONS
 */

/*********************************************************************
 * @fn      SimpleBLEPeripheral_Init
 *
 * @brief   Initialization function for the Peripheral Test Task.
 *          It calls adc sample initialization function and sets a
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
    sample_adc_init();	//init adc
	VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 500);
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
		sample_adc_conversion();
		VOID osal_start_timerEx( peripheralTest_TaskID, USR_TEST_TIMER1_EVT, 500);
		return ( events ^ USR_TEST_TIMER1_EVT );
    }  
	// Discard unknown events
    return 0;
}


