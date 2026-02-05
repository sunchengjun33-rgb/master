/**************************************************************************************************
  Filename:       gatt_server.h
  Revised:         
  Revision:        

  Description:    This file contains the gatt server definitions.


 **************************************************************************************************/

#ifndef GATT_SERVER_H
#define GATT_SERVER_H

#ifdef __cplusplus
extern "C"
{
#endif

/*********************************************************************
 * INCLUDES
 */
#include "bcomdef.h"
#include "OSAL.h"
#include "att.h"


bStatus_t GATT_Notification(uint16 connHandle, attHandleValueNoti_t *pNoti, uint8 authenticated);
bStatus_t GATT_Indication(uint16 connHandle, attHandleValueInd_t *pNoti, uint8 authenticated, uint8 taskId);
void l2capPocessFragmentTxData(uint16 connHandle);
void ATT_SetMTUSizeMax(uint16 connHandle, uint16 mtuSize);
uint16 ATT_GetMTUSizeMax(uint16 connHandle);
uint16 ATT_GetCurrentMTUSize(uint16 connHandle);
void ATT_UpdateMTUSize(uint16 connHandle, uint8 mtuSize);

/*********************************************************************
*********************************************************************/

#ifdef __cplusplus
}
#endif

#endif /* GATT_SERVER_H */
