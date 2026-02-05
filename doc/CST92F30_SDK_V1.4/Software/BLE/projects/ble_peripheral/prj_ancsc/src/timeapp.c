/**************************************************************************************************
  Filename:       timeapp.c

  Description:    This file contains the time app sample application
                  for use with the CC2540 Bluetooth Low Energy Protocol Stack.

**************************************************************************************************/

/*********************************************************************
 * INCLUDES
 */

#include "bcomdef.h"
#include "OSAL.h"
#include "ll.h"
#include "linkdb.h"
#include "gatt.h"
#include "gapgattserver.h"
#include "gattservapp.h"
#include "peripheral.h"
#include "gapbondmgr.h"
#include "timeapp.h"
#include "battservice.h"

#include "log.h"

/*********************************************************************
 * MACROS
 */

// Length of bd addr as a string
#define B_ADDR_STR_LEN                        15

/*********************************************************************
 * CONSTANTS
 */

// Fast advertising interval in 625us units
#define DEFAULT_FAST_ADV_INTERVAL             32

// Duration of fast advertising duration in ms
#define DEFAULT_FAST_ADV_DURATION             30000

// Slow advertising interval in 625us units
#define DEFAULT_SLOW_ADV_INTERVAL             1600

// Duration of slow advertising duration in ms (set to 0 for continuous advertising)
#define DEFAULT_SLOW_ADV_DURATION             0

// Whether to enable automatic parameter update request when a connection is formed
#define DEFAULT_ENABLE_UPDATE_REQUEST         FALSE

// Minimum connection interval (units of 1.25ms) if automatic parameter update request is enabled
#define DEFAULT_DESIRED_MIN_CONN_INTERVAL     40

// Maximum connection interval (units of 1.25ms) if automatic parameter update request is enabled
#define DEFAULT_DESIRED_MAX_CONN_INTERVAL     80

// Slave latency to use if automatic parameter update request is enabled
#define DEFAULT_DESIRED_SLAVE_LATENCY         0

// Supervision timeout value (units of 10ms) if automatic parameter update request is enabled
#define DEFAULT_DESIRED_CONN_TIMEOUT          1000

// Default passcode
#define DEFAULT_PASSCODE                      19655

// Default GAP pairing mode
#define DEFAULT_PAIRING_MODE                  GAPBOND_PAIRING_MODE_INITIATE

// Default MITM mode (TRUE to require passcode or OOB when pairing)
#define DEFAULT_MITM_MODE                     TRUE

// Default bonding mode, TRUE to bond
#define DEFAULT_BONDING_MODE                  TRUE

// Default GAP bonding I/O capabilities
#define DEFAULT_IO_CAPABILITIES               GAPBOND_IO_CAP_DISPLAY_ONLY

// Delay to begin discovery from start of connection in ms
#define DEFAULT_DISCOVERY_DELAY               1000

// Clock display update period in ms; set to 60 sec or less since time is displayed in minutes
#define DEFAULT_CLOCK_UPDATE_PERIOD           10000

// Application states
enum
{
  BLE_STATE_IDLE,
  BLE_STATE_CONNECTED,
  BLE_STATE_DISCONNECTING
};

// Reference Time Update Service values for time update control point
#define REF_TIME_UPDATE_GET                   0x01    // Get Reference Update
#define REF_TIME_UPDATE_CANCEL                0x02    // Cancel Reference Update

// Ringer control point
#define RINGER_SILENT_MODE                    1       // Silent Mode
#define RINGER_MUTE_ONCE                      2       // Mute Once
#define RINGER_CANCEL_SILENT                  3       // Cancel Silent Mode

/*********************************************************************
 * TYPEDEFS
 */

/*********************************************************************
 * GLOBAL VARIABLES
 */

// Task ID
uint8 timeAppTaskId;

// Connection handle
uint16 timeAppConnHandle;

/*********************************************************************
 * EXTERNAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL FUNCTIONS
 */

/*********************************************************************
 * LOCAL VARIABLES
 */

static gaprole_States_t timeAppGapState = GAPROLE_INIT;

// Service discovery state
static uint8 timeAppDiscState = DISC_IDLE;

// Service discovery complete
static uint8 timeAppDiscoveryCmpl = FALSE;

// Characteristic configuration state
static uint8 timeAppConfigState = TIMEAPP_CONFIG_START;

// TRUE if pairing started
static uint8 timeAppPairingStarted = FALSE;

// TRUE if discovery postponed due to pairing
static uint8 timeAppDiscPostponed = FALSE;

// GAP Profile - Name attribute for SCAN RSP data
static uint8 timeAppScanData[] =
{
  // local name
  0x0e,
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
  'A',
  'N',
  'C',
  'S'
};

static uint8 timeAppAdvData[] =
{
  // flags
  0x02,
  GAP_ADTYPE_FLAGS,
  GAP_ADTYPE_FLAGS_GENERAL | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED,
  // service solicitation
  0x0D,
  GAP_ADTYPE_SERVICES_LIST_16BIT,
  LO_UINT16(CURRENT_TIME_SVC_UUID),
  HI_UINT16(CURRENT_TIME_SVC_UUID),
  LO_UINT16(REF_TIME_UPDATE_SVC_UUID),
  HI_UINT16(REF_TIME_UPDATE_SVC_UUID),
  LO_UINT16(DST_CHANGE_SVC_UUID),
  HI_UINT16(DST_CHANGE_SVC_UUID),
  LO_UINT16(NWA_SVC_UUID),
  HI_UINT16(NWA_SVC_UUID),
  LO_UINT16(ALERT_NOTIF_SVC_UUID),
  HI_UINT16(ALERT_NOTIF_SVC_UUID),
  LO_UINT16(BATT_SERVICE_UUID),
  HI_UINT16(BATT_SERVICE_UUID)
};

// Device name attribute value
static uint8 timeAppDeviceName[GAP_DEVICE_NAME_LEN] = "Chipsea  ANCS";

// Bonded state
static bool timeAppBonded = FALSE;

// Bonded peer address
static uint8 timeAppBondedAddr[B_ADDR_LEN];

// Reference time update value
//static uint8 timeAppRefUpdateVal = REF_TIME_UPDATE_GET;

// Alert notification control point command test values
/*static const uint8 timeAppAlertCmd[] =
{
  ALERT_NOTIF_ENABLE_NEW,
  ALERT_NOTIF_ENABLE_UNREAD,
  ALERT_NOTIF_NOTIFY_NEW,
  ALERT_NOTIF_NOTIFY_UNREAD,
  ALERT_NOTIF_DISABLE_NEW,
  ALERT_NOTIF_DISABLE_UNREAD
};*/

// Pointer to above command test values
//static uint8 const *pTimeAppAlertCmd = timeAppAlertCmd;

// Advertising user-cancelled state
static bool timeAppAdvCancelled = FALSE;

// Ringer control point test value
//static uint8 timeAppRingerCmd = RINGER_SILENT_MODE;
extern uint16 timeAppHdlCache[HDL_CACHE_LEN];

/*********************************************************************
 * LOCAL FUNCTIONS
 */
static void timeAppProcessGattMsg( gattMsgEvent_t *pMsg );
static void timeAppGapStateCB( gaprole_States_t newState );
static void timeAppPasscodeCB( uint8 *deviceAddr, uint16 connectionHandle,
                                        uint8 uiInputs, uint8 uiOutputs );
static void timeAppPairStateCB( uint16 connHandle, uint8 state, uint8 status );
static void timeApp_ProcessOSALMsg( osal_event_hdr_t *pMsg );
static void ProcessAncsMsg( gattMsgEvent_t *pMsg );
static uint8 unread_msg=0;
static uint8 unread_call=0;
static uint8 unread_call_count=0;

static char *bdAddr2Str( uint8 *pAddr );

/*********************************************************************
 * PROFILE CALLBACKS
 */

// GAP Role Callbacks
static gapRolesCBs_t timeAppPeripheralCB =
{
  timeAppGapStateCB,              // Profile State Change Callbacks
  NULL                            // When a valid RSSI is read from controller
};

// Bond Manager Callbacks
static const gapBondCBs_t timeAppBondCB =
{
  timeAppPasscodeCB,
  timeAppPairStateCB
};

/*********************************************************************
 * PUBLIC FUNCTIONS
 */

/*********************************************************************
 * @fn      TimeApp_Init
 *
 * @brief   Initialization function for the Time App App Task.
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
void TimeApp_Init( uint8 task_id )
{
  timeAppTaskId = task_id;
  LOG_INIT();
  //LOG("Apple ANCS Start init.\r\n");
  // Setup the GAP Peripheral Role Profile
  {
    uint8 advEnable = TRUE;
    uint16 advertOffTime = 0;
    uint8 updateRequest = DEFAULT_ENABLE_UPDATE_REQUEST;
    uint16 minInterval = DEFAULT_DESIRED_MIN_CONN_INTERVAL;
    uint16 maxInterval = DEFAULT_DESIRED_MAX_CONN_INTERVAL;
    uint16 slaveLatency = DEFAULT_DESIRED_SLAVE_LATENCY;
    uint16 connTimeout = DEFAULT_DESIRED_CONN_TIMEOUT;

    GAPRole_SetParameter( GAPROLE_ADVERT_ENABLED, sizeof( uint8 ), &advEnable );
    GAPRole_SetParameter( GAPROLE_ADVERT_OFF_TIME, sizeof( uint16 ), &advertOffTime );

    GAPRole_SetParameter( GAPROLE_PARAM_UPDATE_ENABLE, sizeof( uint8 ), &updateRequest );
    GAPRole_SetParameter( GAPROLE_MIN_CONN_INTERVAL, sizeof( uint16 ), &minInterval );
    GAPRole_SetParameter( GAPROLE_MAX_CONN_INTERVAL, sizeof( uint16 ), &maxInterval );
    GAPRole_SetParameter( GAPROLE_SLAVE_LATENCY, sizeof( uint16 ), &slaveLatency );
    GAPRole_SetParameter( GAPROLE_TIMEOUT_MULTIPLIER, sizeof( uint16 ), &connTimeout );

    GAPRole_SetParameter( GAPROLE_SCAN_RSP_DATA, sizeof ( timeAppScanData ), timeAppScanData );
    GAPRole_SetParameter( GAPROLE_ADVERT_DATA, sizeof( timeAppAdvData ), timeAppAdvData );
  }

  // Setup GAP
  GGS_SetParameter( GGS_DEVICE_NAME_ATT, GAP_DEVICE_NAME_LEN, timeAppDeviceName );

  // Setup the GAP Bond Manager
  {
    uint32 passkey = DEFAULT_PASSCODE;
    uint8 pairMode = DEFAULT_PAIRING_MODE;
    uint8 mitm = DEFAULT_MITM_MODE;
    uint8 ioCap = DEFAULT_IO_CAPABILITIES;
    uint8 bonding = DEFAULT_BONDING_MODE;
    GAPBondMgr_SetParameter( GAPBOND_DEFAULT_PASSCODE, sizeof( uint32 ), &passkey );
    GAPBondMgr_SetParameter( GAPBOND_PAIRING_MODE, sizeof( uint8 ), &pairMode );
    GAPBondMgr_SetParameter( GAPBOND_MITM_PROTECTION, sizeof( uint8 ), &mitm );
    GAPBondMgr_SetParameter( GAPBOND_IO_CAPABILITIES, sizeof( uint8 ), &ioCap );
    GAPBondMgr_SetParameter( GAPBOND_BONDING_ENABLED, sizeof( uint8 ), &bonding );
  }


  // Initialize GATT Client
  VOID GATT_InitClient();

  // Register to receive incoming ATT Indications/Notifications
  GATT_RegisterForInd( timeAppTaskId );

  // Initialize GATT attributes
  GGS_AddService( GATT_ALL_SERVICES );         // GAP
  GATTServApp_AddService( GATT_ALL_SERVICES ); // GATT attributes


  // Start clock update timer
  osal_start_timerEx( timeAppTaskId, CLOCK_UPDATE_EVT, DEFAULT_CLOCK_UPDATE_PERIOD );

  // Setup a delayed profile startup
  osal_set_event( timeAppTaskId, START_DEVICE_EVT );
}

/*********************************************************************
 * @fn      TimeApp_ProcessEvent
 *
 * @brief   Time App Application Task event processor.  This function
 *          is called to process all events for the task.  Events
 *          include timers, messages and any other user defined events.
 *
 * @param   task_id  - The OSAL assigned task ID.
 * @param   events - events to process.  This is a bit map and can
 *                   contain more than one event.
 *
 * @return  events not processed
 */
uint16 TimeApp_ProcessEvent( uint8 task_id, uint16 events )
{

  VOID task_id; // OSAL required parameter that isn't used in this function

  if ( events & SYS_EVENT_MSG )
  {
    uint8 *pMsg;

    if ( (pMsg = osal_msg_receive( timeAppTaskId )) != NULL )
    {
      timeApp_ProcessOSALMsg( (osal_event_hdr_t *)pMsg );

      // Release the OSAL message
      VOID osal_msg_deallocate( pMsg );
    }

    // return unprocessed events
    return ( events ^ SYS_EVENT_MSG );
  }

  if ( events & START_DEVICE_EVT )
  {
    // Start the Device
    VOID GAPRole_StartDevice( &timeAppPeripheralCB );

    // Register with bond manager after starting device
    GAPBondMgr_Register( (gapBondCBs_t *) &timeAppBondCB );

    return ( events ^ START_DEVICE_EVT );
  }

  if ( events & START_DISCOVERY_EVT )
  {
    if ( timeAppPairingStarted )
    {
      // Postpone discovery until pairing completes
      timeAppDiscPostponed = TRUE;
    }
    else
    {
      timeAppDiscState = timeAppDiscStart();
    }

    return ( events ^ START_DISCOVERY_EVT );
  }

  if ( events & START_INCOMMING_CALL_EVT )
  {
  	if(unread_call_count%2==1){
		LOG( "NEW Call!\r\n");

	}
	unread_call_count++;
	osal_start_timerEx( timeAppTaskId,START_INCOMMING_CALL_EVT , 500 );
    return ( events ^ START_INCOMMING_CALL_EVT );
  }
  if ( events & START_INCOMMING_MSG_EVT )
  {
	  LOG( "Unread MSG:%d\r\n", unread_msg);
    return ( events ^ START_INCOMMING_MSG_EVT );
  }
  if ( events & CLOCK_UPDATE_EVT )
  {
    //timeAppClockDisplay();

    // Restart clock tick timer
    osal_start_timerEx( timeAppTaskId, CLOCK_UPDATE_EVT, DEFAULT_CLOCK_UPDATE_PERIOD );

    return ( events ^ CLOCK_UPDATE_EVT );
  }
  if ( events & Set_notify_EVT )
  {
      uint8 status;
      attWriteReq_t req;
      req.handle = timeAppHdlCache[0x01];//HDL_ANCS_NTF_CCCD
      req.len = 2;
      req.value[0] = LO_UINT16(GATT_CLIENT_CFG_NOTIFY);
      req.value[1] = HI_UINT16(GATT_CLIENT_CFG_NOTIFY);
      req.sig = 0;
      req.cmd = 0;
      status = GATT_WriteCharValue( timeAppConnHandle, &req, timeAppTaskId );

      if ( status == SUCCESS ){
      LOG("Set Notify%d\r\n",req.handle);
      }


    return ( events ^ Set_notify_EVT );
  }

  // Discard unknown events
  return 0;
}

/*********************************************************************
 * @fn      timeApp_ProcessOSALMsg
 *
 * @brief   Process an incoming task message.
 *
 * @param   pMsg - message to process
 *
 * @return  none
 */
static void timeApp_ProcessOSALMsg( osal_event_hdr_t *pMsg )
{
  switch ( pMsg->event )
  {
    case GATT_MSG_EVENT:
      timeAppProcessGattMsg( (gattMsgEvent_t *) pMsg );
      break;

    default:
      break;
  }
}

static void ProcessAncsMsg( gattMsgEvent_t *pMsg )
{
	if(pMsg->msg.handleValueNoti.len != 8)
		return;
	//ANCS Notification Source,格式详情，请参考手册
	//EventID(1-byte)+ EventFlags(1-byte)+ CategoryID(1-byte)+ CategoryCount(1-byte)+ NotificationUID(4-byte)
	if(pMsg->msg.handleValueNoti.value[0]==0x00 && pMsg->msg.handleValueNoti.value[2]==0x01 /*calling*/){
		//new incomming call

		osal_start_timerEx( timeAppTaskId,START_INCOMMING_CALL_EVT , 100 );
	}
	if(pMsg->msg.handleValueNoti.value[0]==0x02 && pMsg->msg.handleValueNoti.value[2]==0x01 /*calling*/){
		//remove incomming call
		unread_call_count=0;
		LOG( "Remove Call:%d\r\n",unread_call);

		osal_stop_timerEx( timeAppTaskId,START_INCOMMING_CALL_EVT );
	}
	if(pMsg->msg.handleValueNoti.value[0]==0x00 && pMsg->msg.handleValueNoti.value[2]==0x02 /*calling*/){
		//miss call
		unread_call=pMsg->msg.handleValueNoti.value[3];
		LOG( "Miss Call:%d\r\n",unread_call);
		osal_stop_timerEx( timeAppTaskId,START_INCOMMING_CALL_EVT );
	}
	if(pMsg->msg.handleValueNoti.value[0]==0x02 && pMsg->msg.handleValueNoti.value[2]==0x02 /*calling*/){
		//remove miss call
		unread_call=pMsg->msg.handleValueNoti.value[3];
		LOG( "Remove miss Call:%d\r\n",unread_call);

	}
	if(pMsg->msg.handleValueNoti.value[0]==0x00 && pMsg->msg.handleValueNoti.value[2]==0x04 /*Social msg*/){
		//new msg
		unread_msg=pMsg->msg.handleValueNoti.value[3];
		LOG( "NEW MSG! Unread:%d\r\n", unread_msg);

		osal_start_timerEx( timeAppTaskId,START_INCOMMING_MSG_EVT , 5000 );
	}
	if(pMsg->msg.handleValueNoti.value[0]==0x02 && pMsg->msg.handleValueNoti.value[2]==0x04 ){
		//remove unread msg
		unread_msg=pMsg->msg.handleValueNoti.value[3];
		LOG( "Unread MSG:%d\r\n", unread_msg);
	}
}
/*********************************************************************
 * @fn      timeAppProcessGattMsg
 *
 * @brief   Process GATT messages
 *
 * @return  none
 */
static void timeAppProcessGattMsg( gattMsgEvent_t *pMsg )
{
  static int ix = 0;


  if ( pMsg->method == ATT_HANDLE_VALUE_NOTI || pMsg->method == ATT_HANDLE_VALUE_IND )
  {
    ProcessAncsMsg(pMsg);
    return;
  }
  if ( ( pMsg->method == ATT_WRITE_RSP ) ||
       ( ( pMsg->method == ATT_ERROR_RSP ) &&
         ( pMsg->msg.errorRsp.reqOpcode == ATT_WRITE_REQ ) ) )
  {

    if ( pMsg->method == ATT_ERROR_RSP == ATT_ERROR_RSP )
    {
      uint8 status = pMsg->msg.errorRsp.errCode;

      LOG( "Write Error%d\r\n", status);
    }
    return;
  }

  if ( pMsg->method == ATT_HANDLE_VALUE_NOTI ||
       pMsg->method == ATT_HANDLE_VALUE_IND )
  {
    timeAppIndGattMsg( pMsg );
  }
  else if ( ( pMsg->method == ATT_READ_RSP || pMsg->method == ATT_WRITE_RSP ) ||
            ( pMsg->method == ATT_ERROR_RSP &&
              ( pMsg->msg.errorRsp.reqOpcode == ATT_READ_REQ ||
                pMsg->msg.errorRsp.reqOpcode == ATT_WRITE_REQ ) ) )
  {
    timeAppConfigState = timeAppConfigGattMsg ( timeAppConfigState, pMsg );
    if ( timeAppConfigState == TIMEAPP_CONFIG_CMPL )
    {
      timeAppDiscoveryCmpl = TRUE;
    }
  }
  else
  {
    timeAppDiscState = timeAppDiscGattMsg( timeAppDiscState, pMsg );
    if ( timeAppDiscState == DISC_IDLE )
    {
      // Start characteristic configuration
      timeAppConfigState = timeAppConfigNext( TIMEAPP_CONFIG_START );
    }
  }

  ix++;
}

/*********************************************************************
 * @fn      timeAppDisconnected
 *
 * @brief   Handle disconnect.
 *
 * @return  none
 */
static void timeAppDisconnected( void )
{
  // Initialize state variables
  timeAppDiscState = DISC_IDLE;
  timeAppPairingStarted = FALSE;
  timeAppDiscPostponed = FALSE;
}

/*********************************************************************
 * @fn      timeAppGapStateCB
 *
 * @brief   Notification from the profile of a state change.
 *
 * @param   newState - new state
 *
 * @return  none
 */
static void timeAppGapStateCB( gaprole_States_t newState )
{
  // if connected
  if ( newState == GAPROLE_CONNECTED )
  {
    linkDBItem_t  *pItem;

    // Get connection handle
    GAPRole_GetParameter( GAPROLE_CONNHANDLE, &timeAppConnHandle );

    // Get peer bd address
    if ( (pItem = linkDB_Find( timeAppConnHandle )) != NULL)
    {
      // If connected to device without bond do service discovery
      if ( !osal_memcmp( pItem->addr, timeAppBondedAddr, B_ADDR_LEN ) )
      {
        timeAppDiscoveryCmpl = FALSE;
      }

      // Initiate service discovery if necessary
      if ( timeAppDiscoveryCmpl == FALSE )
      {
        osal_start_timerEx( timeAppTaskId, START_DISCOVERY_EVT, DEFAULT_DISCOVERY_DELAY );
      }
      // Perform configuration of characteristics on connection setup
      else
      {
        //timeAppConfigState = timeAppConfigNext( TIMEAPP_CONFIG_CONN_START );
      }

    }

    LOG( "Connected\r\n" );
    //LCD_WRITE_STRING( "", HAL_LCD_LINE_2 );
  }
  // if disconnected
  else if ( timeAppGapState == GAPROLE_CONNECTED &&
            newState != GAPROLE_CONNECTED )
  {
    uint8 advState = TRUE;

    timeAppDisconnected();

    if ( newState == GAPROLE_WAITING_AFTER_TIMEOUT )
    {
      // link loss timeout-- use fast advertising
      GAP_SetParamValue( TGAP_GEN_DISC_ADV_INT_MIN, DEFAULT_FAST_ADV_INTERVAL );
      GAP_SetParamValue( TGAP_GEN_DISC_ADV_INT_MAX, DEFAULT_FAST_ADV_INTERVAL );
      GAP_SetParamValue( TGAP_GEN_DISC_ADV_MIN, DEFAULT_FAST_ADV_DURATION );
    }
    else
    {
      // Else use slow advertising
      GAP_SetParamValue( TGAP_GEN_DISC_ADV_INT_MIN, DEFAULT_SLOW_ADV_INTERVAL );
      GAP_SetParamValue( TGAP_GEN_DISC_ADV_INT_MAX, DEFAULT_SLOW_ADV_INTERVAL );
      GAP_SetParamValue( TGAP_GEN_DISC_ADV_MIN, DEFAULT_SLOW_ADV_DURATION );
    }

    // Enable advertising
    GAPRole_SetParameter( GAPROLE_ADVERT_ENABLED, sizeof( uint8 ), &advState );

    LOG( "Disconnected\r\n" );
    //LCD_WRITE_STRING( "", HAL_LCD_LINE_2 );
  }
  // if advertising stopped
  else if ( timeAppGapState == GAPROLE_ADVERTISING &&
            newState == GAPROLE_WAITING )
  {
    // if advertising stopped by user
    if ( timeAppAdvCancelled )
    {
      timeAppAdvCancelled = FALSE;
    }
    // if fast advertising switch to slow
    else if ( GAP_GetParamValue( TGAP_GEN_DISC_ADV_INT_MIN ) == DEFAULT_FAST_ADV_INTERVAL )
    {
      uint8 advState = TRUE;

      GAP_SetParamValue( TGAP_GEN_DISC_ADV_INT_MIN, DEFAULT_SLOW_ADV_INTERVAL );
      GAP_SetParamValue( TGAP_GEN_DISC_ADV_INT_MAX, DEFAULT_SLOW_ADV_INTERVAL );
      GAP_SetParamValue( TGAP_GEN_DISC_ADV_MIN, DEFAULT_SLOW_ADV_DURATION );
      GAPRole_SetParameter( GAPROLE_ADVERT_ENABLED, sizeof( uint8 ), &advState );
    }
  }
  // if started
  else if ( newState == GAPROLE_STARTED )
  {


    uint8 bdAddr[B_ADDR_LEN];

    GAPRole_GetParameter( GAPROLE_BD_ADDR, &bdAddr );
    LOG( "Apple ANCS Demo\r\n");
    LOG( "%s\r\n",bdAddr2Str( bdAddr ) );


    // Initialize time clock after writing first two lines of LCD
    //timeAppClockInit();
  }

  timeAppGapState = newState;
}

/*********************************************************************
 * @fn      pairStateCB
 *
 * @brief   Pairing state callback.
 *
 * @return  none
 */
static void timeAppPairStateCB( uint16 connHandle, uint8 state, uint8 status )
{
  if ( state == GAPBOND_PAIRING_STATE_STARTED )
  {
    timeAppPairingStarted = TRUE;

    //LCD_WRITE_STRING( "Pairing started", HAL_LCD_LINE_1 );
  }
  else if ( state == GAPBOND_PAIRING_STATE_COMPLETE )
  {
    timeAppPairingStarted = FALSE;

    if ( status == SUCCESS )
    {
      linkDBItem_t  *pItem;

      if ( (pItem = linkDB_Find( timeAppConnHandle )) != NULL )
      {
        // Store bonding state of pairing
        timeAppBonded = ( (pItem->stateFlags & LINK_BOUND) == LINK_BOUND );

        if ( timeAppBonded )
        {
          osal_memcpy( timeAppBondedAddr, pItem->addr, B_ADDR_LEN );
        }
      }

      // If discovery was postponed start discovery
      if ( timeAppDiscPostponed && timeAppDiscoveryCmpl == FALSE )
      {
        timeAppDiscPostponed = FALSE;
        osal_set_event( timeAppTaskId, START_DISCOVERY_EVT );
      }

      //LCD_WRITE_STRING( "Pairing success", HAL_LCD_LINE_1 );
    }
    else
    {
      //LCD_WRITE_STRING_VALUE( "Pairing fail", status, 10, HAL_LCD_LINE_1 );
    }
  }
  else if ( state == GAPBOND_PAIRING_STATE_BONDED )
  {
    if ( status == SUCCESS )
    {
      //LCD_WRITE_STRING( "Bonding success", HAL_LCD_LINE_1 );

      osal_set_event(timeAppTaskId,START_DISCOVERY_EVT);
    }
  }
}

/*********************************************************************
 * @fn      timeAppPasscodeCB
 *
 * @brief   Passcode callback.
 *
 * @return  none
 */
static void timeAppPasscodeCB( uint8 *deviceAddr, uint16 connectionHandle,
                                        uint8 uiInputs, uint8 uiOutputs )
{


  uint32  passcode;
  //uint8   str[7];

  // Create random passcode
  //LL_Rand( ((uint8 *) &passcode), sizeof( uint32 ) );
  //passcode %= 1000000;
  passcode=1234;
  // Display passcode to user
  if ( uiOutputs != 0 )
  {

  }

  // Send passcode response
  GAPBondMgr_PasscodeRsp( connectionHandle, SUCCESS, passcode );

}

/*********************************************************************
 * @fn      bdAddr2Str
 *
 * @brief   Convert Bluetooth address to string
 *
 * @return  none
 */

static char *bdAddr2Str( uint8 *pAddr )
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
