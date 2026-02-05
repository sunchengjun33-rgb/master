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
#include "OSAL_PwrMgr.h"
#include "gatt.h"
#include "hci.h"

#include "gapgattserver.h"
#include "gattservapp.h"
#include "devinfoservice.h"
#include "simpleGATTprofile.h"

#include "peripheral.h"
#include "gapbondmgr.h"

#include "simpleBLEPeripheral.h"
#include "log.h"
#include "global_config.h"
#include "bleuart_service.h"
#include <stdio.h>
#include "uart.h"
#include "gpio.h"
#include "pwrmgr.h"
#include "gatt_server.h"

/*********************************************************************
 * MACROS
 */

/*********************************************************************
 * CONSTANTS
 */

// How often to perform periodic event
#define SBP_PERIODIC_EVT_PERIOD                   5000

#define DEVINFO_SYSTEM_ID_LEN             8
#define DEVINFO_SYSTEM_ID                 0


#define DEFAULT_DISCOVERABLE_MODE             GAP_ADTYPE_FLAGS_GENERAL

// Minimum connection interval (units of 1.25ms, 80=100ms) if automatic parameter update request is enabled
#define DEFAULT_DESIRED_MIN_CONN_INTERVAL     16

// Maximum connection interval (units of 1.25ms, 800=1000ms) if automatic parameter update request is enabled
#define DEFAULT_DESIRED_MAX_CONN_INTERVAL     80

// Slave latency to use if automatic parameter update request is enabled
#define DEFAULT_DESIRED_SLAVE_LATENCY         0

// Supervision timeout value (units of 10ms, 1000=10s) if automatic parameter update request is enabled
#define DEFAULT_DESIRED_CONN_TIMEOUT          500

// Whether to enable automatic parameter update request when a connection is formed
#define DEFAULT_ENABLE_UPDATE_REQUEST         TRUE

// Connection Pause Peripheral time value (in seconds)
#define DEFAULT_CONN_PAUSE_PERIPHERAL         6

#define INVALID_CONNHANDLE                    0xFFFF

// Length of bd addr as a string
#define B_ADDR_STR_LEN                        15

#define UART_TX_TIMEOUT		1	
#define WAKEUP_PIN			P14
#define CONNECT_STATE_PIN	P15
#define UART_TX_BUF_SIZE	0x200
#define UART_RX_BUF_SIZE	0x200

/*********************************************************************
 * TYPEDEFS
 */
typedef struct {
	uint16_t buf_wr;
	uint16_t buf_rd;
	uint8_t buf[UART_RX_BUF_SIZE];
}UartRxBuf_t;

typedef struct {
	uint16_t buf_wr;
	uint16_t buf_rd;
	uint8_t buf[UART_TX_BUF_SIZE];
}UartTxBuf_t;

/*********************************************************************
 * GLOBAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL VARIABLES
 */
extern uint16 g_conn_param_foff;
extern uint8 g_conn_param_carrSens;
/*********************************************************************
 * EXTERNAL FUNCTIONS
 */

/*********************************************************************
 * LOCAL VARIABLES
 */

static UartRxBuf_t uartRxBuf;
static UartTxBuf_t uartTxBuf;
uint8 simpleBLEPeripheral_TaskID;   // Task ID for internal task/event processing
static gaprole_States_t gapProfileState = GAPROLE_INIT;
// GAP - SCAN RSP data (max size = 31 bytes)
static uint8 scanRspData[] =
{
    // complete name
    0x0e,   // length of this data
    GAP_ADTYPE_LOCAL_NAME_COMPLETE,
    'C',
    'h',
    'i',
    'p',
    's',
    'e',
    'a',
    0x20,
    0x20,
    'u',
    'a',
    'r',
    't'

};


// advert data for iBeacon
static uint8 advertData[] =
{
    0x02,   // length of this data
    GAP_ADTYPE_FLAGS,
    DEFAULT_DISCOVERABLE_MODE | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED,
    // connection interval range
    0x05,   // length of this data
    GAP_ADTYPE_SLAVE_CONN_INTERVAL_RANGE,
    LO_UINT16( DEFAULT_DESIRED_MIN_CONN_INTERVAL ),   // 100ms
    HI_UINT16( DEFAULT_DESIRED_MIN_CONN_INTERVAL ),
    LO_UINT16( DEFAULT_DESIRED_MAX_CONN_INTERVAL ),   // 1s
    HI_UINT16( DEFAULT_DESIRED_MAX_CONN_INTERVAL ),

    // Tx power level
    0x02,   // length of this data
    GAP_ADTYPE_POWER_LEVEL,
    0       // 0dBm

};

// GAP GATT Attributes
static uint8 attDeviceName[GAP_DEVICE_NAME_LEN] = "Chipsea uart";
uint16 gapConnHandle;

/*********************************************************************
 * LOCAL FUNCTIONS
 */
static void simpleBLEPeripheral_ProcessOSALMsg( osal_event_hdr_t *pMsg );
static void peripheralStateNotificationCB( gaprole_States_t newState );
static void peripheralStateReadRssiCB( int8 rssi  );
static uint16_t sample_uartTxProcess(void);
char *bdAddr2Str( uint8 *pAddr );

/*********************************************************************
 * PROFILE CALLBACKS
 */

// GAP Role Callbacks
static gapRolesCBs_t simpleBLEPeripheral_PeripheralCBs =
{
    peripheralStateNotificationCB,  // Profile State Change Callbacks
    peripheralStateReadRssiCB       // When a valid RSSI is read from controller (not used by application)
};



/*********************************************************************
 * PUBLIC FUNCTIONS
 */

void on_bleuartServiceEvt(bleuart_Evt_t* pev)
{
	uint16_t i;
	switch(pev->ev){
	case bleuart_EVT_TX_NOTI_DISABLED:
		break;
	case bleuart_EVT_TX_NOTI_ENABLED :
		//LOG("BUP_OSAL_EVT_NOTIFY_DATA\n");
		break;
	case bleuart_EVT_BLE_DATA_RECIEVED:
		for(i=0;i<pev->param;i++) {
			uartTxBuf.buf[(uartTxBuf.buf_wr+i)&(UART_TX_BUF_SIZE-1)] = ((uint8*)pev->data)[i];
		}
		uartTxBuf.buf_wr += pev->param;
		sample_uartTxProcess();
		//HalUartSendBuf( (uint8*)pev->data, (uint8)pev->param);
		break;
	default:
		break;
	}
}

static uint16_t sample_uartTxProcess(void)
{
	uint16_t len;
	while(uartTxBuf.buf_wr != uartTxBuf.buf_rd) {
		if(REG_UART_TFL < 16) {
			HalUartSendByte(uartTxBuf.buf[(uartTxBuf.buf_rd++)&(UART_TX_BUF_SIZE-1)]);
		}
		else {
			break;
		}
	}
	len = uartTxBuf.buf_wr - uartTxBuf.buf_rd;
	if(len > 0) {
		VOID osal_start_timerEx( simpleBLEPeripheral_TaskID, USR_UART_TX_DATA, UART_TX_TIMEOUT);
	}
	return len;
}

uint8_t send_times = 0;
uint16_t sample_uartRxProcess(void)
{
	bStatus_t ret;
	uint16_t len;
	uint8 i;
	attHandleValueNoti_t notify_data;
	while(uartRxBuf.buf_rd != uartRxBuf.buf_wr) {
		len = uartRxBuf.buf_wr - uartRxBuf.buf_rd;
		if( len > (ATT_GetCurrentMTUSize(gapConnHandle)-3) ) {
			len = ATT_GetCurrentMTUSize(gapConnHandle) - 3;
		}
		for(i=0;i<len;i++) {
			notify_data.value[i] = uartRxBuf.buf[(uartRxBuf.buf_rd+i)&(UART_RX_BUF_SIZE-1)];
		}
		notify_data.len = len;
		ret = bleuart_Notify(gapConnHandle, &notify_data, simpleBLEPeripheral_TaskID);
//		LOG("bleuart_Notify: %d, %d, %d, %d\n", ret,uartRxBuf.buf_rd, uartRxBuf.buf_wr, len);
		if(ret == SUCCESS){
            send_times = 0;
			uartRxBuf.buf_rd += len;
		}
		else {
            send_times++;
			break;
		}
	}
	len = uartRxBuf.buf_wr - uartRxBuf.buf_rd;
	if(send_times < 100)
    {
        if(len > 0)
        {
            VOID osal_start_timerEx( simpleBLEPeripheral_TaskID, USR_UART_RCV_DATA, 10);
        }
	}
    else
    {
        send_times = 0;
        uartRxBuf.buf_rd = uartRxBuf.buf_wr;
    }
	return len;
}

/**
* @fn void gpioNegedgeHandler(GpioPin_t pin, GpioWkupType_t type)
* @brief BLE wakeup handler function.
* @param[in] pin: specifies the port bits.
* @param[in] type: interrupt signal type, reference GpioWkupType_t
* @return NONE.
*/
void gpioNegedgeHandler(GpioPin_t pin, GpioWkupType_t type)
{
	//LOG("Wakeup\r\n");
    if(HalGpioGet(WAKEUP_PIN) == 0){
		HalPwrmgrLock(MOD_GPIO);
        VOID osal_start_timerEx( simpleBLEPeripheral_TaskID, USR_TEST_TIMER1_EVT, 50);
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
		uartRxBuf.buf[(uartRxBuf.buf_wr+i)&(UART_RX_BUF_SIZE-1)] = evt->data[i];
	}
	uartRxBuf.buf_wr += evt->len;
    osal_stop_timerEx(simpleBLEPeripheral_TaskID, USR_UART_RCV_DATA);
	osal_start_timerEx(simpleBLEPeripheral_TaskID, USR_UART_RCV_DATA, 50);
}

/**
* @fn void sample_uart_init(void)
* @brief Initialize uart function
* @param NONE.
* @return NONE.
*/
void sample_uart_init(void)
{
	osal_memset(&uartRxBuf, 0, sizeof(uartRxBuf));
	osal_memset(&uartTxBuf, 0, sizeof(uartTxBuf));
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
        VOID osal_start_timerEx( simpleBLEPeripheral_TaskID, USR_TEST_TIMER1_EVT, 50);
    }
    else{
        HalPwrmgrUnlock(MOD_GPIO);
		//LOG("Sleep\r\n");
    }
}


/*********************************************************************
 * @fn      SimpleBLEPeripheral_Init
 *
 * @brief   Initialization function for the Simple BLE Peripheral App Task.
 *          This is called during initialization and should contain
 *          any application specific initialization (ie. hardware
 *          initialization/setup, table initialization, power up
 *          notificaiton ... ).
 *
 * @param   task_id - the ID assigned by OSAL.  This ID should be
 *                    used to send messages and set timers.
 *
 * @return  none
 */
void SimpleBLEPeripheral_Init( uint8 task_id )
{
    simpleBLEPeripheral_TaskID = task_id;
    HalGpioPinInit(CONNECT_STATE_PIN, GPIO_MODE_OUT, GPIO_PUPD_UP);
    HalGpioSet(CONNECT_STATE_PIN,Bit_SET);

   sample_uart_init();
    // Setup the GAP
    VOID GAP_SetParamValue( TGAP_CONN_PAUSE_PERIPHERAL, DEFAULT_CONN_PAUSE_PERIPHERAL );

    // Setup the GAP Peripheral Role Profile
    {
        // device starts advertising upon initialization
        uint8 initial_advertising_enable = TRUE;

        uint8 enable_update_request = DEFAULT_ENABLE_UPDATE_REQUEST;
        uint8 advChnMap = GAP_ADVCHAN_37 | GAP_ADVCHAN_38 | GAP_ADVCHAN_39;

        // By setting this to zero, the device will go into the waiting state after
        // being discoverable for 30.72 second, and will not being advertising again
        // until the enabler is set back to TRUE
        uint16 gapRole_AdvertOffTime = 0;

        uint16 desired_min_interval = DEFAULT_DESIRED_MIN_CONN_INTERVAL;
        uint16 desired_max_interval = DEFAULT_DESIRED_MAX_CONN_INTERVAL;
        uint16 desired_slave_latency = DEFAULT_DESIRED_SLAVE_LATENCY;
        uint16 desired_conn_timeout = DEFAULT_DESIRED_CONN_TIMEOUT;

        uint8 peerPublicAddr[] = {
			0x01,
			0x02,
			0x03,
			0x04,
			0x05,
			0x06
		};
		
        uint8 advType =LL_ADV_CONNECTABLE_UNDIRECTED_EVT;// LL_ADV_NONCONNECTABLE_UNDIRECTED_EVT;//LL_ADV_SCANNABLE_UNDIRECTED_EVT;//LL_ADV_CONNECTABLE_LDC_DIRECTED_EVT;//;    // it seems a  bug to set GAP_ADTYPE_ADV_NONCONN_IND = 0x03
        GAPRole_SetParameter( GAPROLE_ADV_EVENT_TYPE, sizeof( uint8 ), &advType );

        GAPRole_SetParameter(GAPROLE_ADV_DIRECT_ADDR, sizeof(peerPublicAddr), peerPublicAddr);
        // set adv channel map
        GAPRole_SetParameter(GAPROLE_ADV_CHANNEL_MAP, sizeof(uint8), &advChnMap);

        // Set the GAP Role Parameters
        GAPRole_SetParameter( GAPROLE_ADVERT_ENABLED, sizeof( uint8 ), &initial_advertising_enable );
        GAPRole_SetParameter( GAPROLE_ADVERT_OFF_TIME, sizeof( uint16 ), &gapRole_AdvertOffTime );

        GAPRole_SetParameter( GAPROLE_SCAN_RSP_DATA, sizeof ( scanRspData ), scanRspData );
        GAPRole_SetParameter( GAPROLE_ADVERT_DATA, sizeof( advertData ), advertData );

        GAPRole_SetParameter( GAPROLE_PARAM_UPDATE_ENABLE, sizeof( uint8 ), &enable_update_request );
        GAPRole_SetParameter( GAPROLE_MIN_CONN_INTERVAL, sizeof( uint16 ), &desired_min_interval );
        GAPRole_SetParameter( GAPROLE_MAX_CONN_INTERVAL, sizeof( uint16 ), &desired_max_interval );
        GAPRole_SetParameter( GAPROLE_SLAVE_LATENCY, sizeof( uint16 ), &desired_slave_latency );
        GAPRole_SetParameter( GAPROLE_TIMEOUT_MULTIPLIER, sizeof( uint16 ), &desired_conn_timeout );
    }

    // Set the GAP Characteristics
    GGS_SetParameter( GGS_DEVICE_NAME_ATT, GAP_DEVICE_NAME_LEN, attDeviceName );

    // Set advertising interval
    {
        uint16 advInt = 800;//1600;   // actual time = advInt * 625us

        GAP_SetParamValue( TGAP_LIM_DISC_ADV_INT_MIN, advInt );
        GAP_SetParamValue( TGAP_LIM_DISC_ADV_INT_MAX, advInt );
        GAP_SetParamValue( TGAP_GEN_DISC_ADV_INT_MIN, advInt );
        GAP_SetParamValue( TGAP_GEN_DISC_ADV_INT_MAX, advInt );
    }

    // Initialize GATT attributes
    GGS_AddService( GATT_ALL_SERVICES );            // GAP
    GATTServApp_AddService( GATT_ALL_SERVICES );    // GATT attributes
    DevInfo_AddService();                           // Device Information Service

    // Setup a delayed profile startup
    osal_set_event( simpleBLEPeripheral_TaskID, SBP_START_DEVICE_EVT );
    bleuart_AddService(on_bleuartServiceEvt);

    // start a 60second timer for enter non conn state
    //VOID osal_start_timerEx( simpleBLEPeripheral_TaskID, SBP_ENTER_NOCONN_EVT, 60 * 1000);
}

/*********************************************************************
 * @fn      SimpleBLEPeripheral_ProcessEvent
 *
 * @brief   Simple BLE Peripheral Application Task event processor.  This function
 *          is called to process all events for the task.  Events
 *          include timers, messages and any other user defined events.
 *
 * @param   task_id  - The OSAL assigned task ID.
 * @param   events - events to process.  This is a bit map and can
 *                   contain more than one event.
 *
 * @return  events not processed
 */
uint16 SimpleBLEPeripheral_ProcessEvent( uint8 task_id, uint16 events )
{
    VOID task_id; // OSAL required parameter that isn't used in this function

    if ( events & SYS_EVENT_MSG )
    {
        uint8 *pMsg;

        if ( (pMsg = osal_msg_receive( simpleBLEPeripheral_TaskID )) != NULL )
        {
            simpleBLEPeripheral_ProcessOSALMsg( (osal_event_hdr_t *)pMsg );

            // Release the OSAL message
            VOID osal_msg_deallocate( pMsg );
        }

        // return unprocessed events
        return (events ^ SYS_EVENT_MSG);
    }

    if ( events & SBP_START_DEVICE_EVT )
    {
        // Start the Device
        VOID GAPRole_StartDevice( &simpleBLEPeripheral_PeripheralCBs );

        // Start Bond Manager
        //  VOID GAPBondMgr_Register( &simpleBLEPeripheral_BondMgrCBs );

        // Set timer for first periodic event
        osal_start_timerEx( simpleBLEPeripheral_TaskID, SBP_PERIODIC_EVT, SBP_PERIODIC_EVT_PERIOD );

        return ( events ^ SBP_START_DEVICE_EVT );
    }
    // enable adv
    if ( events & SBP_RESET_ADV_EVT )
    {
        uint8 initial_advertising_enable = TRUE;

        GAPRole_SetParameter( GAPROLE_ADVERT_ENABLED, sizeof( uint8 ), &initial_advertising_enable );

        return ( events ^ SBP_RESET_ADV_EVT );
    }

    // notifity
    if ( events & SBP_PERIODIC_EVT )
    {
        return ( events ^ SBP_PERIODIC_EVT );
    }
	
	if(events & USR_TEST_TIMER1_EVT){
        sample_gpioWakeupCheck();
		return ( events ^ USR_TEST_TIMER1_EVT );
    }  
	
	if(events & USR_UART_RCV_DATA) {
		sample_uartRxProcess();
		return ( events ^ USR_UART_RCV_DATA );
	}
	
	if(events & USR_BLE_SEND_TIMER) {
		sample_uartRxProcess();
		return ( events ^ USR_BLE_SEND_TIMER );
	}
	
	if(events & USR_UART_TX_DATA) {
		sample_uartTxProcess();
		return ( events ^ USR_UART_TX_DATA );
	}
    
    // Discard unknown events
    return 0;
}

/*********************************************************************
 * @fn      simpleBLEPeripheral_ProcessOSALMsg
 *
 * @brief   Process an incoming task message.
 *
 * @param   pMsg - message to process
 *
 * @return  none
 */
static void simpleBLEPeripheral_ProcessOSALMsg( osal_event_hdr_t *pMsg )
{
    switch ( pMsg->event )
    {
    default:
        // do nothing
        break;
    }
}
/*********************************************************************
 * @fn      peripheralStateReadRssiCB
 *
 * @brief   Notification from the profile of a state change.
 *
 * @param   newState - new state
 *
 * @return  none
 */
static void peripheralStateReadRssiCB( int8  rssi )
{

}

/*********************************************************************
 * @fn      peripheralStateNotificationCB
 *
 * @brief   Notification from the profile of a state change.
 *
 * @param   newState - new state
 *
 * @return  none
 */
static void peripheralStateNotificationCB( gaprole_States_t newState )
{
    switch ( newState )
    {
        case GAPROLE_STARTED:
        {
            uint8 ownAddress[B_ADDR_LEN];
            uint8 systemId[DEVINFO_SYSTEM_ID_LEN];

            GAPRole_GetParameter(GAPROLE_BD_ADDR, ownAddress);

            // use 6 bytes of device address for 8 bytes of system ID value
            systemId[0] = ownAddress[0];
            systemId[1] = ownAddress[1];
            systemId[2] = ownAddress[2];

            // set middle bytes to zero
            systemId[4] = 0x00;
            systemId[3] = 0x00;

            // shift three bytes up
            systemId[7] = ownAddress[5];
            systemId[6] = ownAddress[4];
            systemId[5] = ownAddress[3];

            DevInfo_SetParameter(DEVINFO_SYSTEM_ID, DEVINFO_SYSTEM_ID_LEN, systemId);
        }
            break;

        case GAPROLE_ADVERTISING:
            HalGpioPinInit(CONNECT_STATE_PIN, GPIO_MODE_OUT, GPIO_PUPD_UP);
            HalGpioSet(CONNECT_STATE_PIN,Bit_SET);

            break;

        case GAPROLE_CONNECTED:
            GAPRole_GetParameter( GAPROLE_CONNHANDLE, &gapConnHandle );
            HalGpioPinInit(CONNECT_STATE_PIN, GPIO_MODE_OUT, GPIO_PUPD_DOWN);
            HalGpioSet(CONNECT_STATE_PIN,Bit_RESET);
            break;

        case GAPROLE_CONNECTED_ADV:
            break;
        case GAPROLE_WAITING:
            HalGpioPinInit(CONNECT_STATE_PIN, GPIO_MODE_OUT, GPIO_PUPD_UP);
            HalGpioSet(CONNECT_STATE_PIN,Bit_SET);
            break;

        case GAPROLE_WAITING_AFTER_TIMEOUT:
            break;

        case GAPROLE_ERROR:
            break;

        default:
            break;
    }
    gapProfileState = newState;

    VOID gapProfileState;
}


/*********************************************************************
* @fn      bdAddr2Str
*
* @brief   Convert Bluetooth address to string. Only needed when
*          LCD display is used.
*
* @return  none
*/
char *bdAddr2Str( uint8 *pAddr )
{
  uint8       i;
  char        hex[] = "0123456789ABCDEF";
  static char str[B_ADDR_STR_LEN];
  char        *pStr = str;

  *pStr++ = '0';
  *pStr++ = 'x';

  // Start from end of addr
  pAddr += B_ADDR_LEN;

  for ( i = B_ADDR_LEN; i > 0; i-- )
  {
    *pStr++ = hex[*--pAddr >> 4];
    *pStr++ = hex[*pAddr & 0x0F];
  }

  *pStr = 0;

  return str;
}


/*********************************************************************
*********************************************************************/
