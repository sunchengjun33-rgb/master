/**************************************************************************************************
  Filename:       simpleEddystoneBeacon.h

  Description:    This file contains the Simple Eddystone Beacon sample application
                  definitions and prototypes.

**************************************************************************************************/

#ifndef SIMPLEEDDYSTONEBEACON_H
#define SIMPLEEDDYSTONEBEACON_H

#ifdef __cplusplus
extern "C"
{
#endif

/*********************************************************************
 * INCLUDES
 */

/*********************************************************************
*  EXTERNAL VARIABLES
*/

/*********************************************************************
 * CONSTANTS
 */

// Simple BLE Eddystone beacon Task Events
#define SEB_START_DEVICE_EVT                           0x0001
#define SEB_RESTART_ADV_EVT                            0x0002    
#define SEB_ADV_COMPLETE_EVT                           0x0004
#define SEB_ENTER_NON_CONN_ADV_EVT                     0x0008    

    
/*********************************************************************
 * MACROS
 */

/*********************************************************************
 * FUNCTIONS
 */
  
/*
 * Task creation function for the Simple Eddystone Beacon.
 */
//extern void SimpleEddystoneBeacon_createTask(void);
extern void SimpleEddystoneBeacon_init(uint8 task_id);
extern uint16 SimpleEddystoneBeacon_processEvent( uint8 task_id, uint16 events );
/*********************************************************************
*********************************************************************/

#ifdef __cplusplus
}
#endif

#endif /* SIMPLEEDDYSTONEBEACON_H */
