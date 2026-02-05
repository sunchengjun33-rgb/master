/**************************************************************************************************
  Filename:       bpService.h
  Revised:        $Date $
  Revision:       $Revision $

  Description:    This file contains the BloodPressure service definitions and
                  prototypes.


**************************************************************************************************/

#ifndef BLOODPRESSURESERVICE_H
#define BLOODPRESSURESERVICE_H

#ifdef __cplusplus
extern "C"
{
#endif

/*********************************************************************
 * INCLUDES
 */

/*********************************************************************
 * CONSTANTS
 */
  
// BloodPressure Service Parameters
#define BLOODPRESSURE_MEAS                      0
#define BLOODPRESSURE_MEAS_CHAR_CFG             1
#define BLOODPRESSURE_IMEAS_CHAR_CFG            2
#define BLOODPRESSURE_TIMESTAMP                 3
#define BLOODPRESSURE_PULSE                     4
#define BLOODPRESSURE_INTERVAL                  5
  
// Length of measurements  
#define BLOODPRESSURE_TIMESTAMP_LEN             7 //length of timestamp  
#define BLOODPRESSURE_TIME_LEN                  7 //length of timestamp 
#define BLOODPRESSURE_INTERVAL_LEN              1  

// BloodPressure Service UUIDs
#define BLOODPRESSURE_SERV_UUID                 0x1810
#define BLOODPRESSURE_MEAS_UUID                 0x2A35 //bp measurement
#define BLOODPRESSURE_IMEAS_UUID                0x2A36 //intermediate
#define BLOODPRESSURE_FEATURE_UUID              0x2A49 //intermediate 
  
// Maximum length of blood pressure measurement characteristic
#define BLOODPRESSURE_MEAS_MAX                  (ATT_MTU_SIZE -5)

// Values for flags
#define BLOODPRESSURE_FLAGS_MMHG                0x00
#define BLOODPRESSURE_FLAGS_KPA                 0x01 
#define BLOODPRESSURE_FLAGS_TIMESTAMP           0x02
#define BLOODPRESSURE_FLAGS_PULSE               0x04 
#define BLOODPRESSURE_FLAGS_USER                0x08   
#define BLOODPRESSURE_FLAGS_STATUS              0x10
  
  
// Values for sensor location
#define BLOODPRESSURE_SITE_ARMPIT               0x01
#define BLOODPRESSURE_SITE_BODY                 0x02
#define BLOODPRESSURE_SITE_EAR                  0x03
#define BLOODPRESSURE_SITE_FINGER               0x04
#define BLOODPRESSURE_SITE_GASTRO               0x05
#define BLOODPRESSURE_SITE_MOUTH                0x06
#define BLOODPRESSURE_SITE_RECTUM               0x07
#define BLOODPRESSURE_SITE_TOE                  0x08
#define BLOODPRESSURE_SITE_TYMPNUM              0x09
   
// BloodPressure Service bit fields
#define BLOODPRESSURE_SERVICE                   0x00000001

// Callback events
#define BLOODPRESSURE_MEAS_NOTI_ENABLED         1
#define BLOODPRESSURE_MEAS_NOTI_DISABLED        2
#define BLOODPRESSURE_IMEAS_NOTI_ENABLED        3
#define BLOODPRESSURE_IMEAS_NOTI_DISABLED       4  
#define BLOODPRESSURE_TIME_SET                  5

/*********************************************************************
 * TYPEDEFS
 */

// BloodPressure Service callback function
typedef void (*bloodPressureServiceCB_t)(uint8 event);

/*********************************************************************
 * MACROS
 */

/*********************************************************************
 * Profile Callbacks
 */

/*********************************************************************
 * API FUNCTIONS 
 */

/*
 * BloodPressure_AddService- Initializes the BloodPressure service by registering
 *          GATT attributes with the GATT server.
 *
 * @param   services - services to add. This is a bit map and can
 *                     contain more than one service.
 */

extern bStatus_t BloodPressure_AddService( uint32 services );

/*
 * BloodPressure_Register - Register a callback function with the
 *          BloodPressure Service
 *
 * @param   pfnServiceCB - Callback function.
 */

extern void BloodPressure_Register( bloodPressureServiceCB_t pfnServiceCB );

/*
 * BloodPressure_SetParameter - Set a BloodPressure parameter.
 *
 *    param - Profile parameter ID
 *    len - length of data to right
 *    value - pointer to data to write.  This is dependent on
 *          the parameter ID and WILL be cast to the appropriate 
 *          data type (example: data type of uint16 will be cast to 
 *          uint16 pointer).
 */
extern bStatus_t BloodPressure_SetParameter( uint8 param, uint8 len, void *value );
  
/*
 * BloodPressure_GetParameter - Get a BloodPressure parameter.
 *
 *    param - Profile parameter ID
 *    value - pointer to data to write.  This is dependent on
 *          the parameter ID and WILL be cast to the appropriate 
 *          data type (example: data type of uint16 will be cast to 
 *          uint16 pointer).
 */
extern bStatus_t BloodPressure_GetParameter( uint8 param, void *value );

/*********************************************************************
 * @fn          BloodPressure_MeasIndicate
 *
 * @brief       Send a notification containing a blood pressure
 *              measurement.
 *
 * @param       connHandle - connection handle
 * @param       pNoti - pointer to notification structure
 *
 * @return      Success or Failure
 */
extern bStatus_t BloodPressure_MeasIndicate( uint16 connHandle, attHandleValueInd_t *pNoti, uint8 taskId );




/*********************************************************************
 * @fn          BloodPressure_IMeasNotify
 *
 * @brief       Send a notification containing a blood pressure
 *              measurement.
 *
 * @param       connHandle - connection handle
 * @param       pNoti - pointer to notification structure
 *
 * @return      Success or Failure
 */
extern bStatus_t BloodPressure_IMeasNotify( uint16 connHandle, attHandleValueNoti_t *pNoti, uint8 taskId );

/*********************************************************************
*********************************************************************/

#ifdef __cplusplus
}
#endif

#endif /* BLOODPRESSURESERVICE_H */
