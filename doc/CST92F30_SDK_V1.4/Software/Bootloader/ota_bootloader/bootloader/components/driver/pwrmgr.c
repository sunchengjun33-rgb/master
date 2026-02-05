#include "cst92f30.h"
#include "app_config.h"
#include "gpio.h"
#include "pwrmgr.h"

#include "ll_sleep.h"

static uint32_t sramRet_config;

#if(CFG_SLEEP_MODE == PWR_MODE_NO_SLEEP)
static uint8_t mPwrMode = PWR_MODE_NO_SLEEP;
#elif(CFG_SLEEP_MODE == PWR_MODE_SLEEP)
static uint8_t mPwrMode = PWR_MODE_SLEEP;
#elif(CFG_SLEEP_MODE == PWR_MODE_PWROFF)
static uint8_t mPwrMode = PWR_MODE_PWROFF;
#elif(CFG_SLEEP_MODE == PWR_MODE_PWROFF_NO_SLEEP)
static uint8_t mPwrMode = PWR_MODE_PWROFF_NO_SLEEP;
#else
#error "CFG_SLEEP_MODE define incorrect"
#endif

/**
* @struct PwrmgrCtx_t
* @brief pwm control information
*/
typedef struct {
  PeriphMod_t   moudle_id;
  bool          lock;
  pfnHdlCB_t    sleep_handler;
  pfnHdlCB_t    wakeup_handler;
}PwrmgrCtx_t;

static PwrmgrCtx_t PwrmgrCtx[HAL_PWRMGR_TASK_MAX_NUM];


 /**
* @fn ErrCode_t HalPwrmgrInit(void)
* @brief Power manage initialization
* @param NONE.
* @return error code.
*/
ErrCode_t HalPwrmgrInit(void)
{
    osal_memset(&PwrmgrCtx,0,sizeof(PwrmgrCtx));
    switch(mPwrMode){
        case PWR_MODE_NO_SLEEP:
        case PWR_MODE_PWROFF_NO_SLEEP:
            disableSleep();
            break;
        case PWR_MODE_SLEEP:
            enableSleep();
            break;
        case PWR_MODE_PWROFF:
            break;
        default :
            break;
    }
    return ERR_NONE;
}

 /**
* @fn ErrCode_t HalPwrmgrLock(PeriphMod_t periphMod)
* @brief Power manage lock
* @param periphMod:peripheral mode
* @return error code.
*/
ErrCode_t HalPwrmgrLock(PeriphMod_t periphMod)
{
    uint8_t i;
    ErrCode_t ret = ERR_NOT_REGISTED;
    if(mPwrMode == PWR_MODE_NO_SLEEP || mPwrMode == PWR_MODE_PWROFF_NO_SLEEP) {
        disableSleep();
        return ERR_NONE;
    }
    HAL_ENTER_CRITICAL_SECTION();
    for(i = 0; i< HAL_PWRMGR_TASK_MAX_NUM; i++) {
        if(PwrmgrCtx[i].moudle_id == MOD_NONE) {
            break;
        }
        if(PwrmgrCtx[i].moudle_id == periphMod) {
            PwrmgrCtx[i].lock = TRUE;
            disableSleep();
            ret = ERR_NONE;
            break;
        }
    }
    HAL_EXIT_CRITICAL_SECTION();
    return ret;
}

 /**
* @fn ErrCode_t HalPwrmgrUnlock(PeriphMod_t periphMod)
* @brief Power manage unlock
* @param periphMod:peripheral mode
* @return error code.
*/
ErrCode_t HalPwrmgrUnlock(PeriphMod_t periphMod)
{
    uint8_t i, cnt = 0;
    if(mPwrMode == PWR_MODE_NO_SLEEP || mPwrMode == PWR_MODE_PWROFF_NO_SLEEP) {
        disableSleep();
        return ERR_NONE;
    }
    HAL_ENTER_CRITICAL_SECTION();
    for(i = 0; i< HAL_PWRMGR_TASK_MAX_NUM; i++) {
        if(PwrmgrCtx[i].moudle_id == MOD_NONE) {
            break;
        }
        if(PwrmgrCtx[i].moudle_id == periphMod){
            PwrmgrCtx[i].lock = FALSE;
        }
        if(PwrmgrCtx[i].lock) {
            cnt ++;
        }
    }
    if(cnt == 0) {
        enableSleep();
    }
    else {
        disableSleep();
    }
    HAL_EXIT_CRITICAL_SECTION();
    return ERR_NONE;
}

 /**
* @fn bool HalPwrmgrLockCheck(PeriphMod_t periphMod)
* @brief Power manage lock check
* @param periphMod:peripheral mode
* @return true or false.
*/
bool HalPwrmgrLockCheck(PeriphMod_t periphMod)
{
    uint8_t i;
    bool ret = FALSE;
    if(mPwrMode == PWR_MODE_NO_SLEEP || mPwrMode == PWR_MODE_PWROFF_NO_SLEEP) {
        return TRUE;
    }
    HAL_ENTER_CRITICAL_SECTION();
    for(i = 0; i< HAL_PWRMGR_TASK_MAX_NUM; i++) {
        if(PwrmgrCtx[i].moudle_id == MOD_NONE) {
            break;
        }
        if(PwrmgrCtx[i].moudle_id == periphMod) {
            if(PwrmgrCtx[i].lock == TRUE) {
                ret = TRUE;
            }
            break;
        }
    }
    HAL_EXIT_CRITICAL_SECTION();
    return ret;
}

 /**
* @fn ErrCode_t HalPwrmgrRegister(PeriphMod_t periphMod, pfnHdlCB_t sleepHandler, pfnHdlCB_t wakeupHandler)
* @brief Power manage register
* @param periphMod:peripheral mode
* @param sleepHandler:sleep handler callback function
* @param wakeupHandler:wakeup handler callback function
* @return error code.
*/
ErrCode_t HalPwrmgrRegister(PeriphMod_t periphMod, pfnHdlCB_t sleepHandler, pfnHdlCB_t wakeupHandler)
{
    uint8_t i;
    PwrmgrCtx_t *pctx = NULL;
    for(i = 0; i< HAL_PWRMGR_TASK_MAX_NUM; i++) {
        if(PwrmgrCtx[i].moudle_id == periphMod) {
            return ERR_INVALID_STATE;
        }
        if(PwrmgrCtx[i].moudle_id == MOD_NONE){
            pctx = &PwrmgrCtx[i];
            break;
        }
    }
    if(pctx == NULL) {
        return ERR_NO_MEM;
    }
    pctx->lock = FALSE;
    pctx->moudle_id = periphMod;
    pctx->sleep_handler = sleepHandler;
    pctx->wakeup_handler = wakeupHandler;
    return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwrmgrUnregister(PeriphMod_t periphMod)
* @brief Power manage unregister
* @param periphMod:peripheral mode
* @return error code.
*/
ErrCode_t HalPwrmgrUnregister(PeriphMod_t periphMod)
{
    uint8_t i;
    PwrmgrCtx_t *pctx = NULL;
    for(i = 0; i< HAL_PWRMGR_TASK_MAX_NUM; i++) {
        if(PwrmgrCtx[i].moudle_id == periphMod) {
            pctx = &PwrmgrCtx[i];
            break;
        }
        if(PwrmgrCtx[i].moudle_id == MOD_NONE) {
            return ERR_NOT_REGISTED;
        }
    }
    if(pctx == NULL) {
        return ERR_NOT_REGISTED;
    }
    HAL_ENTER_CRITICAL_SECTION();
    osal_memcpy(pctx, pctx+1, sizeof(PwrmgrCtx_t)*(HAL_PWRMGR_TASK_MAX_NUM-i-1));
    HAL_EXIT_CRITICAL_SECTION();
    return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwrmgrWakeupProc(void)
* @brief Power manage wakeup process
* @param NONE
* @return error code.
*/
ErrCode_t HalPwrmgrWakeupProc(void)
{
    uint8_t i;
    //HalSysClkSrcConfig(SYS_CLK_XTAL_16M);
    for(i = 0; i< HAL_PWRMGR_TASK_MAX_NUM; i++) {
        if(PwrmgrCtx[i].moudle_id == MOD_NONE){
            return ERR_NOT_REGISTED;
        }
        if(PwrmgrCtx[i].wakeup_handler)
        {
            PwrmgrCtx[i].wakeup_handler();
        }
    }
    return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwrmgrSleepProc(void)
* @brief Power manage sleep process
* @param NONE
* @return error code.
*/
ErrCode_t HalPwrmgrSleepProc(void)
{
    uint8_t i;
    for(i = 0; i< HAL_PWRMGR_TASK_MAX_NUM; i++){
        if(PwrmgrCtx[i].moudle_id == MOD_NONE){
            return ERR_NOT_REGISTED;
        }
        if(PwrmgrCtx[i].sleep_handler) {
            PwrmgrCtx[i].sleep_handler();
        }
    }
    return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwrmgrRetSRAMConfig(uint32_t sram)
* @brief This function process for enable retention sram
* @param retSram: RET_SRAMx bit map
* @return error code.
*/
ErrCode_t HalPwrmgrRetSRAMConfig(uint32_t retSram)
{
    if(retSram & 0xffffffe0)
    {
        sramRet_config = 0x00;
        return ERR_INVALID_PARAM;
    }
    sramRet_config = retSram;
    return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwrmgrRetSRAMClr(void)
* @brief This function process for clear retention sram
* @param NONE
* @return error code.
*/
ErrCode_t HalPwrmgrRetSRAMClr(void)
{
    subWriteReg(ADDR_RCC_PMCTL2,21,17,0);
    return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwrmgrRetSRAMSet(void)
* @brief This function process for set retention sram
* @param NONE
* @return error code.
*/
ErrCode_t HalPwrmgrRetSRAMSet(void)
{
    subWriteReg(ADDR_RCC_PMCTL2,21,17,sramRet_config);
    return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwrmgrLowCurrentLdoEnable(void)
* @brief This function enable the low current LDO
* @param NONE
* @return error code.
*/
ErrCode_t HalPwrmgrLowCurrentLdoEnable(void)
{
    subWriteReg(ADDR_RCC_PMCTL0,26,26, 1);
    return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwrmgrLowCurrentLdoDisable(void)
* @brief This function disable the low current LDO
* @param NONE
* @return error code.
*/
ErrCode_t HalPwrmgrLowCurrentLdoDisable(void)
{
    subWriteReg(ADDR_RCC_PMCTL0,26,26, 0);
    return ERR_NONE;
}

/**
* @fn ErrCode_t HalPwrmgrPoweroff(pwroff_cfg_t* pcfg, uint8_t wakeup_pin_num)
* @brief This function turn the power off
* @param NONE
* @return error code.
*/
ErrCode_t HalPwrmgrPoweroff(pwroff_cfg_t* pcfg, uint8_t wakeup_pin_num)
{ 

  subWriteReg(ADDR_RCC_PMCTL2,6,6,0x00);   //disable software control

  uint8_t i = 0;
  for(i = 0; i < wakeup_pin_num; i++){
    HalGpioWkupConfig(pcfg[i].pin, pcfg[i].type);
  }
  //system off
  write_reg(0x4000f000,0x5a5aa5a5);
	return ERR_NONE;
}

//void system_on_handler(GpioPin_t pin,uint32_t timer)
//{
//    bool system_on_flag=FALSE;
//	HalRccClk32kSrcConfig(CLK32_RC);
//    uint32_t start_clock_tick;
//    hal_gpio_pull_set(pin,PULL_DOWN);      //pull down the wake up pin
//    pwroff_cfg_t pwr_wkp_cfg[]={{pin,POSEDGE}};
//    delay_ms(10);
//    if(hal_gpio_read(pin)==1){
////      LOG("wkp");
//      uint8_t tick_per_ms = 32;
//      STOP_RTC;
//      CLAER_RTC_COUNT;
//      HAL_WAIT_CONDITION_TIMEOUT_WO_RETURN(FALSE,500);
//      RUN_RTC;       
//      start_clock_tick = clock_time_rtc();
////      HAL_WAIT_CONDITION(hal_gpio_read(P14)==0);
//      while(hal_gpio_read(pin)!=0){
//        if((clock_time_rtc()-start_clock_tick) >= (tick_per_ms*timer)){
//          system_on_flag=TRUE;
//          break;
//        }
//      }
//      if(system_on_flag==FALSE){
//          HalPwrmgrPoweroff(pwr_wkp_cfg,sizeof(pwr_wkp_cfg)/sizeof(pwr_wkp_cfg[0]));
//          while(1);
//      }
//    }else if(hal_gpio_read(pin)==0){
//      HalPwrmgrPoweroff(pwr_wkp_cfg,sizeof(pwr_wkp_cfg)/sizeof(pwr_wkp_cfg[0]));
//      while(1);
//    }	
//      

//}


