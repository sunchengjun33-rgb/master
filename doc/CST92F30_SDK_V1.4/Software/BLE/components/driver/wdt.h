#ifndef __WDT__H__
#define __WDT__H__

#include "types.h"
#include "gpio.h"
#include "common.h"
#include "types.h"
#include "hal_mcu.h"
#include "rcc.h"
#include "log.h"
#include "OSAL.h"
#include "pwrmgr.h"
#include "cst92f30_btlib.h"

#define ADDR_WDT_CR			0x40022000
#define ADDR_WDT_TORR		0x40022004
#define ADDR_WDT_CCVR		0x40022008
#define ADDR_WDT_CRR		0x4002200C
#define ADDR_WDT_STAT		0x40022010
#define ADDR_WDT_EOI		0x40022014

#define REG_WDT_CR 			(*((volatile unsigned int *)(ADDR_WDT_CR)))
#define REG_WDT_TORR		(*((volatile unsigned int *)(ADDR_WDT_TORR)))
#define REG_WDT_CCVR		(*((volatile unsigned int *)(ADDR_WDT_CCVR)))
#define REG_WDT_CRR			(*((volatile unsigned int *)(ADDR_WDT_CRR)))
#define REG_WDT_STAT		(*((volatile unsigned int *)(ADDR_WDT_STAT)))
#define REG_WDT_EOI			(*((volatile unsigned int *)(ADDR_WDT_EOI)))


/**
* @enum WdtRspMode_t
* @brief wdt response mode struct
*/
typedef enum
{
	WDT_RSP_MODE_NO_INT = 0,		//when timeout,generate a system reset.timeout:about 2s(32.768Khz,0xffff~0,once + Reset pulse length(pclk))
	WDT_RSP_MODE_INT	= 1, 		//when timeout, first generate an interrupt and if it is not cleared by the time a second timeout occurs,
									//then generate a system reset.timeout:about 4s(32.768Khz,0xffff~0,twice + Reset pulse length(pclk))
} WdtRspMode_t;

ErrCode_t HalWdtInit(FunctionalState_t newState, WdtRspMode_t mode, pfnHdlCB_t irqHdlCallback);
void HalWdtFeed(void);

#endif
