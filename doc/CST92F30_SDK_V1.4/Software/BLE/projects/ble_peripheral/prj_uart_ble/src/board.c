#include "cst92f30.h"
#include "global_config.h"
#include "ll.h"
#include "pwrmgr.h"
#include "gpio.h"
#include "ll_debug.h"
#include "ll_hw_drv.h"
#include "rcc.h"
#include "uart.h"
#include "log.h"
#include "flash.h"
#include "cst92f30_it.h"
#include "cst92f30_btlib.h"
#include "usr_config.h"
#include "log.h"
#include "OSAL.h"
#include "flash.h"

volatile SysClkSrc_t g_system_clk = SYS_CLK_DLL_48M;

static void HalRfphyInit(void)
{
    //============config the txPower
    g_rfPhyTxPower  = DEFAULT_TX_POWER ;
    //============config BLE_PHY TYPE
    g_rfPhyPktFmt   = PKT_FMT_BLE1M;
    
    //============config RF Frequency Offset
    g_rfPhyFreqOffSet   =RF_PHY_FREQ_FOFF_00KHZ;

    hal_rom_code_init();
    
    //Quick Boot setting and 
     *(volatile uint32_t *) 0x4000f01c = 0x0000004;       //  3'b1xx: 62.5us.  control bits for main digital part reset wait time after power up charge pump. 

    //========= pull all io to gnd by default
    *(volatile uint32_t *) 0x4000f008 = 0x36db6db6;//P00 - P09 pull down
    *(volatile uint32_t *) 0x4000f00c = 0x36db6db6;//P10 - P19 pull down
    *(volatile uint32_t *) 0x4000f010 = 0x36db6db6;//P20 - P29 pull down
    *(volatile uint32_t *) 0x4000f014 = 0xb0c3edb6;//P30 - P34 pull donw

    DCDC_CONFIG_SETTING(0x0d);

    NVIC_SetPriority((IRQn_Type)BLE_IRQn, IRQ_PRIO_REALTIME);
    NVIC_SetPriority((IRQn_Type)TIM_IRQn, IRQ_PRIO_HIGH);
}

void printfFuncHex(const char *fun, int line, char *str, uint8_t *dat, int len)
{
	LOG("%s(%d):%s:", fun, line, str);
	for (int ii = 0; ii < len; ii++)
	{
		LOG("%02X ", dat[ii]);
	}
	LOG("\n");
}

void HalBoardInit(void)
{
    HalRfphyInit();
	HalRccSysClkSrcConfig(g_system_clk);
    HalRccClk32kSrcConfig(CLK32_XTAL);//CLK32_XTAL or CLK32_RC

	LOG_INIT();
	LOG("Power up\n");

            uint8_t tempDeviceId[4] = {0};
            osal_memset(tempDeviceId, 0, sizeof(tempDeviceId));
            HalFlashDeviceIdRead(tempDeviceId);
            printfFuncHex(__func__, __LINE__, "Device ID", tempDeviceId, 3);

            uint8_t tempUniqueId[17] = {0};
            osal_memset(tempUniqueId, 0, sizeof(tempUniqueId));
            HalFlashUniqueIdRead(tempUniqueId);
            printfFuncHex(__func__, __LINE__, "Unique ID", tempUniqueId, 16);
 	HalPwrmgrRetSRAMConfig(RET_SRAM0|RET_SRAM1);

    HalGpioInit();
	HalFlashInit();
}

