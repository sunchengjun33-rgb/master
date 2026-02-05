#include "types.h"
#include "cst92f30.h"
#include "cst92f30_it.h"
#include "rcc.h"
#include "gpio.h"
#include "global_config.h"
#include "cst92f30_btlib.h"


 /**
* @fn ErrCode_t HalRccPeriphReset(PeriphMod_t periphMod)
* @brief Reset Peripheral clock.
* @param periphMod: peripheral mode select
* @return error code.
*/
ErrCode_t HalRccPeriphReset(PeriphMod_t periphMod)
{
    if ((periphMod <= MOD_WDT_RESET_EN) || (periphMod >= MOD_VOC)) {
        return ERR_INVALID_PARAM;
    }
    REG_RCC_SW_RESET0 &= ~(1<<periphMod);
	REG_RCC_SW_RESET0 |= (1<<periphMod);
    return ERR_NONE;
}

 /**
* @fn void HalRccChipReset(void)
* @brief Reset chip.
* @param none
* @return none.
*/
void HalRccChipReset(void)
{
    REG_RCC_SW_RESET3 = 0;
}

 /**
* @fn ErrCode_t HalRccPeriphClockCmd(PeriphMod_t periphMod, FunctionalState_t newState)
* @brief Reset Peripheral clock.
* @param periphMod: peripheral mode select
* @param newState: Indicate the new state.
* @return error code.
*/
ErrCode_t HalRccPeriphClockCmd(PeriphMod_t periphMod, FunctionalState_t newState)
{
    if ((periphMod <= MOD_WDT_RESET_EN) || (periphMod >= MOD_VOC)) {
        return ERR_INVALID_PARAM;
    }
    if (newState == ENABLE) {
        REG_RCC_SW_CLK0 |= 1<<periphMod;
    }
    else {
        REG_RCC_SW_CLK0 &= ~(1<<periphMod);
    }
    return ERR_NONE;
}

 /**
* @fn ErrCode_t HalRccClk32kSrcConfig(Clk32Src_t src)
* @brief config clock source.
* @param src: select clock source
* @param newState: Indicate the new state.
* @return error code.
*/
ErrCode_t HalRccClk32kSrcConfig(Clk32Src_t src)
{
	if(src == CLK32_RC)
    {
        subWriteReg(ADDR_RCC_PMCTL0,31,27,0x05);
        subWriteReg(ADDR_RCC_PMCTL2,16,7,0x3fb);   //software control 32k_clk
        subWriteReg(ADDR_RCC_PMCTL2,6,6 ,0x01);    //enable software control
        
        pGlobal_config[LL_SWITCH]|=RC32_TRACKINK_ALLOW|LL_RC32K_SEL;

        //disable smart windwo for stable conectivity not higher power consumption
        //pGlobal_config[LL_SMART_WINDOW_COEF_ALPHA]=0;
    }
    else if(src == CLK32_XTAL)
    {
        // P16 P17 for 32K XTAL input
		HalGpioPupdConfig(P16, GPIO_PUPD_NOPULL);
		HalGpioPupdConfig(P17, GPIO_PUPD_NOPULL);

        subWriteReg(ADDR_RCC_PMCTL2,9,8,0x03);   //software control 32k_clk
        subWriteReg(ADDR_RCC_PMCTL2,6,6,0x00);   //disable software control

        subWriteReg(ADDR_RCC_PMCTL0,31,27,0x16);
        pGlobal_config[LL_SWITCH]&=0xffffffee;
    }
    return ERR_NONE;
}

/**
* @fn void HalRccSysClkSrcConfig(SysClkSrc_t src)
* @brief Initializes system clock.
* @param src: system clock select.SYS_CLK_RC_32M rc32M
*                                 SYS_CLK_DLL_32M dll32M
*                                 SYS_CLK_XTAL_16M xtal16M
*                                 SYS_CLK_DLL_48M dll48M
*                                 SYS_CLK_DBL_32M dbl32M
* @return none.
*/
ErrCode_t HalRccSysClkSrcConfig(SysClkSrc_t src)
{
	uint16_t delay=300;
    uint32_t hclkValue,pclkValue;
    if (src > SYS_CLK_DBL_32M) {
        return ERR_INVALID_PARAM;
    }

    switch (src) {
        case SYS_CLK_RC_32M:
            hclkValue = 32000000;
        break;
        case SYS_CLK_DLL_32M:
            XTAL_OUTPUT_ENABLE();
            DBLE_CLOCK_DISABLE();      //disable double 32M clock,we are now use 32M clock,should enable bit<13>
            DLL32M_CLOCK_ENABLE();
            DLL_ENABLE();
            hclkValue = 32000000;
        break;
        case SYS_CLK_XTAL_16M:
            XTAL_OUTPUT_ENABLE();
            hclkValue = 16000000;
        break;
        case SYS_CLK_DLL_48M:
		case SYS_CLK_DLL_64M:
		case SYS_CLK_DLL_96M:
            XTAL_OUTPUT_ENABLE();
            DLLn_CLOCK_ENABLE(src);
            DLL_ENABLE();
			if(src == SYS_CLK_DLL_48M) {
				hclkValue = 48000000;
			}
			else if(src == SYS_CLK_DLL_64M) {
				hclkValue = 64000000;
			}
			else {
				hclkValue = 96000000;
			}
		break;
        case SYS_CLK_DBL_32M:
            DBLE_CLOCK_ENABLE();
            DLL32M_CLOCK_DISABLE();
            DLL_DISABLE();
        break;
        default :
        break;
    }
    HalSetHclkValue(hclkValue);
    //delay_us(100);
	while (delay--){};
    subWriteReg(ADDR_RCC_CLK_SEL,3,0,src);

    if(PCLK_DIV_STATUS()){
        uint32_t divider=(REG_RCC_APB_CLK>>4)&0xff;
        pclkValue = hclkValue/(divider+1);
    }else{
        pclkValue = hclkValue;
    }
    HalSetPclkValue(pclkValue);
    return ERR_NONE;
}
