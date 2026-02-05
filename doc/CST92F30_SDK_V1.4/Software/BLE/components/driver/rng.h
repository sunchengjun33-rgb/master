#ifndef __RNG__H__
#define __RNG__H__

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

#define ADDR_RNG_DAT 		0x4000C000
#define ADDR_RNG_CR 		0x4000C004
#define ADDR_RNG_FLAG 		0x4000C008

#define REG_RNG_DAT 	(*((volatile unsigned int *)(ADDR_RNG_DAT)))
#define REG_RNG_CR 		(*((volatile unsigned int *)(ADDR_RNG_CR)))
#define REG_RNG_FLAG 	(*((volatile unsigned int *)(ADDR_RNG_FLAG)))

uint32_t HalRngGetValue(void);

#endif
