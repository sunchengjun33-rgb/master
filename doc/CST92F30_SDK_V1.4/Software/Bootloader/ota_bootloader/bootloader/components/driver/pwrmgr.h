#ifndef __PWRMGR_H
#define __PWRMGR_H
#include "types.h"
#include "cst92f30.h"
#include "hal_mcu.h"
#include "rcc.h"
#include "common.h"
#include "gpio.h"

/*
 * DEFINES
 ****************************************************************************************
 */
#define PWR_MODE_NO_SLEEP 	     1
#define PWR_MODE_SLEEP			 2
#define PWR_MODE_PWROFF			 3
#define PWR_MODE_PWROFF_NO_SLEEP 4

#define HAL_PWRMGR_TASK_MAX_NUM 10

#define   RET_SRAM0         BIT(0)  /*32K, 0x1fff0000~0x1fff7fff*/
#define   RET_SRAM1         BIT(1)  /*32K, 0x1fff8000~0x1fffffff*/
#define   RET_SRAM2         BIT(2)  /*64K, 0x20000000~0x2000ffff*/
#define   RET_SRAM3         BIT(3)  /*8K,  0x20010000~0x20011fff*/
#define   RET_SRAM4         BIT(4)  /*2K,  0x20012000~0x200127ff*/
/*
 * ENUMERATION DEFINITIONS
 *****************************************************************************************
 */


/*
 * TYPE DEFINITIONS
 ****************************************************************************************
 */
typedef struct{
  GpioPin_t pin;
  GpioWkupType_t type;
}pwroff_cfg_t;


/*
 * FUNCTION DECLARATIONS
 ****************************************************************************************
 */
ErrCode_t HalPwrmgrInit(void);
ErrCode_t HalPwrmgrLock(PeriphMod_t periphMod);
ErrCode_t HalPwrmgrUnlock(PeriphMod_t periphMod);
bool HalPwrmgrLockCheck (PeriphMod_t periphMod);
ErrCode_t HalPwrmgrRegister(PeriphMod_t periphMod, pfnHdlCB_t sleepHandler, pfnHdlCB_t wakeupHandler);
ErrCode_t HalPwrmgrUnregister(PeriphMod_t periphMod);
ErrCode_t HalPwrmgrWakeupProc (void);
ErrCode_t HalPwrmgrSleepProc(void);
ErrCode_t HalPwrmgrRetSRAMConfig(uint32_t retSram);
ErrCode_t HalPwrmgrRetSRAMClr(void);
ErrCode_t HalPwrmgrRetSRAMSet(void);
ErrCode_t HalPwrmgrLowCurrentLdoEnable(void);
ErrCode_t HalPwrmgrLowCurrentLdoDisable(void);


ErrCode_t HalPwrmgrPoweroff(pwroff_cfg_t* pcfg, uint8_t wakeup_pin_num);
#endif /* end _PWRMGR_H_ */

