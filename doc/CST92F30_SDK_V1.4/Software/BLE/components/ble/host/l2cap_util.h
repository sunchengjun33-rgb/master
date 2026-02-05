#ifndef L2CAP_UTIL_H
#define L2CAP_UTIL_H

#ifdef __cplusplus
extern "C"
{
#endif

/*********************************************************************
 * INCLUDES
 */
#include "bcomdef.h"
#include "OSAL.h"

void l2cap_packet_reset(void);
void l2cap_packet_parse(uint8_t fragflg, uint8_t len, uint8_t *pdata);

#ifdef __cplusplus
}
#endif

#endif /* L2CAP_UTIL_H */
