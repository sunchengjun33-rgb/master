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
#include "OSAL_Clock.h"

#include "gatt.h"
#include "hci.h"

#include "gapgattserver.h"
#include "gattservapp.h"
#include "devinfoservice.h"
#include "simpleGATTprofile.h"

#include "peripheral.h"
#include "gapbondmgr.h"

#include "simpleBLEPeripheral.h"
#include "bpservice.h"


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
#define DEFAULT_DESIRED_MIN_CONN_INTERVAL     80

// Maximum connection interval (units of 1.25ms, 800=1000ms) if automatic parameter update request is enabled
#define DEFAULT_DESIRED_MAX_CONN_INTERVAL     800

// Slave latency to use if automatic parameter update request is enabled
#define DEFAULT_DESIRED_SLAVE_LATENCY         0

// Supervision timeout value (units of 10ms, 1000=10s) if automatic parameter update request is enabled
#define DEFAULT_DESIRED_CONN_TIMEOUT          1000

// Whether to enable automatic parameter update request when a connection is formed
#define DEFAULT_ENABLE_UPDATE_REQUEST         TRUE

// Connection Pause Peripheral time value (in seconds)
#define DEFAULT_CONN_PAUSE_PERIPHERAL         6

#define INVALID_CONNHANDLE                    0xFFFF

// Length of bd addr as a string
#define B_ADDR_STR_LEN                        15

/*********************************************************************
 * TYPEDEFS
 */

/*********************************************************************
 * GLOBAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL FUNCTIONS
 */

/*********************************************************************
 * LOCAL VARIABLES
 */
static uint8 simpleBLEPeripheral_TaskID;   // Task ID for internal task/event processing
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
    'b',
    'l',
    'p',
    's',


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


// advert data for iBeacon
static uint8 advertData[] =
{
    0x02,   // length of this data
    GAP_ADTYPE_FLAGS,
    DEFAULT_DISCOVERABLE_MODE | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED,
    0x03,   // length of this data
    GAP_ADTYPE_16BIT_MORE,
    LO_UINT16( BLOODPRESSURE_SERV_UUID ),
    HI_UINT16( BLOODPRESSURE_SERV_UUID )

};

// GAP GATT Attributes
static uint8 attDeviceName[GAP_DEVICE_NAME_LEN] = "Chipsea blps";

// BloodPressure measurement value stored in this structure
static attHandleValueInd_t  bloodPressureMeas;
static attHandleValueNoti_t bloodPressureIMeas;
static uint16 bpSystolic = 120; //mmg
static uint16 bpDiastolic = 80; //mmg
static uint16 bpMAP = 90; //70-110mmg
static uint16 bpPulseRate = 60; //pulseRate
static uint8  bpUserId = 1;
static uint16 bpMeasStatus = 0;




// flags for simulated measurements
static const uint8 bloodPressureFlags[7] =
{
  BLOODPRESSURE_FLAGS_MMHG | BLOODPRESSURE_FLAGS_TIMESTAMP |BLOODPRESSURE_FLAGS_PULSE| BLOODPRESSURE_FLAGS_USER | BLOODPRESSURE_FLAGS_STATUS,
  BLOODPRESSURE_FLAGS_MMHG | BLOODPRESSURE_FLAGS_TIMESTAMP,
  BLOODPRESSURE_FLAGS_MMHG,
  BLOODPRESSURE_FLAGS_KPA,
  BLOODPRESSURE_FLAGS_KPA | BLOODPRESSURE_FLAGS_TIMESTAMP,
  BLOODPRESSURE_FLAGS_KPA | BLOODPRESSURE_FLAGS_TIMESTAMP | BLOODPRESSURE_FLAGS_PULSE,
  0x00
};
  // Connection handle
  uint16 gapConnHandle;
  // initial value of flags
  static uint8 bloodPressureFlagsIdx = 0;

  // cuff count, when we reach max, send final BP meas
  static uint8 cuffCount = 0;

  static attHandleValueInd_t bpStoreMeas[10];
  static uint8 bpStoreStartIndex =0;
  static uint8 bpStoreIndex = 0;

/*********************************************************************
 * LOCAL FUNCTIONS
 */
static void simpleBLEPeripheral_ProcessOSALMsg( osal_event_hdr_t *pMsg );
static void peripheralStateNotificationCB( gaprole_States_t newState );
static void simpleProfileChangeCB( uint8 paramID );
//static void updateAdvData(void);
static void bpServiceCB(uint8 event);
static void cuffMeas(void);
static void bpFinalMeas(void);
static void bpStoreIndications(attHandleValueInd_t* pInd);
static void bpSendStoredMeas(void);

/*********************************************************************
 * PROFILE CALLBACKS
 */

// GAP Role Callbacks
static gapRolesCBs_t simpleBLEPeripheral_PeripheralCBs =
{
    peripheralStateNotificationCB,  // Profile State Change Callbacks
    NULL                            // When a valid RSSI is read from controller (not used by application)
};


// Simple GATT Profile Callbacks
static simpleProfileCBs_t simpleBLEPeripheral_SimpleProfileCBs =
{
    simpleProfileChangeCB    // Charactersitic value change callback
};
/*********************************************************************
 * PUBLIC FUNCTIONS
 */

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
        uint16 advInt = 1600;   // actual time = advInt * 625us

        GAP_SetParamValue( TGAP_LIM_DISC_ADV_INT_MIN, advInt );
        GAP_SetParamValue( TGAP_LIM_DISC_ADV_INT_MAX, advInt );
        GAP_SetParamValue( TGAP_GEN_DISC_ADV_INT_MIN, advInt );
        GAP_SetParamValue( TGAP_GEN_DISC_ADV_INT_MAX, advInt );
    }

    // Initialize GATT attributes
    GGS_AddService( GATT_ALL_SERVICES );            // GAP
    GATTServApp_AddService( GATT_ALL_SERVICES );    // GATT attributes
    //DevInfo_AddService();                           // Device Information Service
    //SimpleProfile_AddService( GATT_ALL_SERVICES );  // Simple GATT Profile
    BloodPressure_AddService( GATT_ALL_SERVICES);
    BloodPressure_Register (bpServiceCB );

    // Setup the SimpleProfile Characteristic Values
    /*{
        uint8  uuid_setting[IBEACON_UUID_LEN] = {
          0xFD,
          0xA5,
          0x06,
          0x93,
          0xA4,
          0xE2,
          0x4F,
          0xB1,
          0xAF,
          0xCF,
          0xC6,
          0xEB,
          0x07,
          0x64,
          0x78,
          0x25
        };
        uint16 major = 0x2774;
        uint16 minor = 0x6bed;
        uint8 power = 0x0f;
        uint8 reset = 0x0;

        SimpleProfile_SetParameter( SIMPLEPROFILE_CHAR1, IBEACON_UUID_LEN, uuid_setting);
        SimpleProfile_SetParameter( SIMPLEPROFILE_CHAR2, sizeof ( uint16 ), &major );
        SimpleProfile_SetParameter( SIMPLEPROFILE_CHAR3, sizeof ( uint16 ), &minor );
        SimpleProfile_SetParameter( SIMPLEPROFILE_CHAR4, sizeof ( uint8 ), &power );
        SimpleProfile_SetParameter( SIMPLEPROFILE_CHAR5, sizeof ( uint8 ), &reset );
    }*/

    // Register callback with SimpleGATTprofile
    VOID SimpleProfile_RegisterAppCBs( &simpleBLEPeripheral_SimpleProfileCBs );

    // Setup a delayed profile startup
    osal_set_event( simpleBLEPeripheral_TaskID, SBP_START_DEVICE_EVT );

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

    // change to no conn adv
    if ( events & SBP_ENTER_NOCONN_EVT )
    {
        //updateAdvData();


        return ( events ^ SBP_ENTER_NOCONN_EVT );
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
        /*notifyBuf[0]++;
        uint32_t tmp_sp = __get_MSP();
        notifyBuf[4]=tmp_sp&0xff;
        notifyBuf[3]=(tmp_sp>>8)&0xff;
        notifyBuf[2]=(tmp_sp>>16)&0xff;
        notifyBuf[1]=(tmp_sp>>24)&0xff;

        if(notifyInterval>0)
        {
            simpleProfile_Notify(SIMPLEPROFILE_CHAR6,20,notifyBuf);
            osal_start_timerEx( simpleBLEPeripheral_TaskID, SBP_PERIODIC_EVT, notifyInterval );
        }*/

        return ( events ^ SBP_PERIODIC_EVT );
    }
    if ( events & BP_TIMER_CUFF_EVT )
    {
      // Perform a Cutoff Measurement
      cuffMeas();

      cuffCount++;

      // If cuff count not met, keep sending cuff measurements
      if(cuffCount < 10)
      {
        // Start interval timer to send BP, just for simulation
        osal_start_timerEx( simpleBLEPeripheral_TaskID, BP_TIMER_CUFF_EVT, 1000 );

      }
      // Get ready to send final measurement
      else
      {
        // Start timer to send final BP meas
        osal_start_timerEx( simpleBLEPeripheral_TaskID, TIMER_BPMEAS_EVT, 1000 );
      }

    }
    if ( events & TIMER_BPMEAS_EVT )
    {
      // Perform final measurement
      bpFinalMeas();

      return (events ^ TIMER_BPMEAS_EVT);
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
            break;

        case GAPROLE_CONNECTED:
            GAPRole_GetParameter( GAPROLE_CONNHANDLE, &gapConnHandle );

            break;

        case GAPROLE_CONNECTED_ADV:
            break;
        case GAPROLE_WAITING:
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
 * @fn      simpleProfileChangeCB
 *
 * @brief   Callback from SimpleBLEProfile indicating a value change
 *
 * @param   paramID - parameter ID of the value that was changed.
 *
 * @return  none
 */
static void simpleProfileChangeCB( uint8 paramID )
{


  switch( paramID )
  {

    default:
      // not process other attribute change
      break;
  }
}


/*********************************************************************
 * @fn      updateAdvData
 *
 * @brief   update adv data and change the adv type
 *
 * @param   none
 *
 * @return  none
 */
/*static void updateAdvData(void)
{
    uint8  new_uuid[IBEACON_UUID_LEN];
    uint16  major;
    uint16  minor;
    uint8   power;

    // 1. get the new setting from GATT attributes
    SimpleProfile_GetParameter( SIMPLEPROFILE_CHAR1, new_uuid );
    SimpleProfile_GetParameter( SIMPLEPROFILE_CHAR2, &major );
    SimpleProfile_GetParameter( SIMPLEPROFILE_CHAR3, &minor );
    SimpleProfile_GetParameter( SIMPLEPROFILE_CHAR4, &power );

    // 2. update adv data storage
    //set UUID
    VOID osal_memcpy(&advertData[9], new_uuid, IBEACON_UUID_LEN);
    // set major
    advertData[25] = LO_UINT16( major );
    advertData[26] = HI_UINT16( major );
    // set minor
    advertData[27] = LO_UINT16( minor );
    advertData[28] = HI_UINT16( minor );
    // set power
    advertData[29] = power;

    // 3. disconnect all connection
    GAPRole_TerminateConnection();

    // 4. close advert
    uint8 initial_advertising_enable = FALSE;
    GAPRole_SetParameter( GAPROLE_ADVERT_ENABLED, sizeof( uint8 ), &initial_advertising_enable );

    // 5. update adv data
    // 5.1 update adv type
    uint8 advType = GAP_ADTYPE_ADV_NONCONN_IND;
    GAPRole_SetParameter( GAPROLE_ADV_EVENT_TYPE, sizeof( uint8 ), &advType );

    // 5.2 update advert broadcast
    GAPRole_SetParameter( GAPROLE_ADVERT_DATA, sizeof( advertData ), advertData );

    // 5.3 set TxPower
    g_rfPhyTxPower = power;
    rf_phy_set_txPower(power);

    // 6. set reset advertisement event, note that GAP/LL will process close adv event in advance
    osal_set_event(simpleBLEPeripheral_TaskID, SBP_RESET_ADV_EVT);
}*/


/*********************************************************************
*********************************************************************/
static void bpServiceCB(uint8 event)
{


  switch (event)
  {
      case BLOODPRESSURE_IMEAS_NOTI_ENABLED:
        osal_start_timerEx( simpleBLEPeripheral_TaskID, BP_TIMER_CUFF_EVT, 1000 );
        break;

      default:
        break;
  }
}
static void cuffMeas(void)
{

  // att value notification structure
  uint8 *p = bloodPressureIMeas.value;

  //flags
  uint8 flags = BLOODPRESSURE_FLAGS_MMHG |BLOODPRESSURE_FLAGS_PULSE | BLOODPRESSURE_FLAGS_USER| BLOODPRESSURE_FLAGS_STATUS;

  // flags 1 byte long
  *p++ = flags;

  //bloodpressure components
  // IEEE The 16–bit value contains a 4-bit exponent to base 10,
  // followed by a 12-bit mantissa. Each is in twoscomplementform.
  *p++ = bpSystolic;  //120 = 0x0078  SFloat little endian = 0x7800
  *p++;
  *p++ = 0xFF;   //not used in cuff  IEEE NaN =0x07FF
  *p++ = 0x07;
  *p++ = 0xFF;   //not used in cuff IEEE NaN =0x07FF
  *p++ = 0x07;

  if(bpPulseRate==90)
    bpPulseRate=60;
  else
    bpPulseRate++;

  if(flags & BLOODPRESSURE_FLAGS_PULSE)
  {
    *p++ =  bpPulseRate;
    *p++;
  }

  if(flags & BLOODPRESSURE_FLAGS_USER)
  {
    *p++ =  bpUserId;
  }

  if(flags & BLOODPRESSURE_FLAGS_STATUS)
  {
    *p++ =  bpMeasStatus;
    *p++;
  }

  bloodPressureIMeas.len = (uint8) (p - bloodPressureIMeas.value);

  //cuff measurements are not stored, only sent
  BloodPressure_IMeasNotify( gapConnHandle, &bloodPressureIMeas,simpleBLEPeripheral_TaskID);

}
static void bpFinalMeas(void)
{

  // att value notification structure
  uint8 *p = bloodPressureMeas.value;

  //flags
  uint8 flags = bloodPressureFlags[bloodPressureFlagsIdx];

  // flags 1 byte long
  *p++ = flags;

  //bloodpressure components
  *p++ = bpSystolic;
  *p++;
  *p++ = bpDiastolic;
  *p++;
  *p++ = bpMAP;
  *p++;

  //timestamp
  if (flags & BLOODPRESSURE_FLAGS_TIMESTAMP)
  {

    UTCTimeStruct time;

    // Get time structure from OSAL
    osal_ConvertUTCTime( &time, osal_getClock() );

    *p++ = 0x07;
    *p++ = 0xdb;
    *p++=time.month;
    *p++=time.day;
    *p++=time.hour;
    *p++=time.minutes;
    *p++=time.seconds;
  }

  if(flags & BLOODPRESSURE_FLAGS_PULSE)
  {
    *p++ =  bpPulseRate;
    *p++;
  }

    if(flags & BLOODPRESSURE_FLAGS_USER)
  {
    *p++ =  bpUserId;
  }

    if(flags & BLOODPRESSURE_FLAGS_STATUS)
  {
    *p++ =  bpMeasStatus;
    *p++;
  }

  bloodPressureMeas.len = (uint8) (p - bloodPressureMeas.value);

  //store measurment
  bpStoreIndications(&bloodPressureMeas);

  //send stored measurements
  bpSendStoredMeas();

}



/*********************************************************************
 * @fn      bpStoreIndications
 *
 * @brief   Queue indications
 *
 * @return  none
 */
static void bpStoreIndications(attHandleValueInd_t* pInd)
{

    //store measurement
    osal_memcpy(&bpStoreMeas[bpStoreIndex],pInd, ATT_MTU_SIZE);

    //store index
    bpStoreIndex = bpStoreIndex +1;
    if(bpStoreIndex > 4)
    {
      bpStoreIndex = 0;
    }

    if(bpStoreIndex == bpStoreStartIndex)
    {
      bpStoreStartIndex = bpStoreStartIndex +1;
      if(bpStoreStartIndex > 4)
      {
        bpStoreStartIndex = 0;
      }
    }
}


/*********************************************************************
 * @fn      bpSendStoredMeas
 *
 * @brief   Send a stored measurement indication. An incoming indication
 *          confirmation will trigger the next pending stored measurement.
 *
 * @return  none
 */
static void bpSendStoredMeas(void)
{
    bStatus_t status;

  //we connected to this peer before so send any stored measurements
  if(bpStoreStartIndex != bpStoreIndex )
    {
     //send Measurement - can fail if not connected or CCC not enabled
     status  = BloodPressure_MeasIndicate( gapConnHandle, &bpStoreMeas[bpStoreStartIndex],simpleBLEPeripheral_TaskID);

     // if sucess increment the counters, the indication confirmation will trigger
     // the next indication if there are more pending.
     if(status == SUCCESS)
     {
        bpStoreStartIndex = bpStoreStartIndex +1;

        // wrap around buffer
        if(bpStoreStartIndex > 4)
        {
          bpStoreStartIndex = 0;
        }
     }
   }
}


