#ifndef _RCC_H_
#define _RCC_H_
#include "types.h"
#include "cst92f30.h"

/*******************************RCC REGISTER********************************************************/
/*REGISTER ADDRESS */
#define ADDR_RCC_PMCTL0                 0x4000F014                //PMCTL0
#define ADDR_RCC_PMCTL1                 0x4000F018                //PMCTL1
#define ADDR_RCC_PMCTL2                 0x4000F01C                //PMCTL2
#define ADDR_RCC_PMCTL3                 0x4000F020                //PMCTL3

#define ADDR_RCC_RTCCTL                 0x4000F024                //RTC Control
#define ADDR_RCC_RTCCNT                 0x4000F028                //RTC Counter
#define ADDR_RCC_RTCCC0                 0x4000F02C                //comparevalue of comparator 0
#define ADDR_RCC_RTCCC1                 0x4000F030                //comparevalue of comparator 1
#define ADDR_RCC_RTCCC2                 0x4000F034                //comparevalue of comparator 2
#define ADDR_RCC_RTCFLAG                0x4000F038                //RTC Counter

//PCRM
#define ADDR_RCC_CLK_SEL                0x4000F03C                //RTC Clock Selection
#define ADDR_RCC_CLK_HF_CTL0            0x4000F040                //RTC Clock Control0 Register
#define ADDR_RCC_CLK_HF_CTL1            0x4000F044                //RTC Clock Control1 Register


#define ADDR_RCC_SW_RESET0              0x40000000                //SoftWare Reset0 Register
#define ADDR_RCC_SW_RESET1              0x40000004                //SoftWare Reset1 Register
#define ADDR_RCC_SW_CLK0                0x40000008                //SoftWare Clock0 Gate Register
#define ADDR_RCC_SW_RESET2              0x4000000C                //SoftWare Reset2 Register
#define ADDR_RCC_SW_RESET3              0x40000010                //SoftWare Reset3 Register
#define ADDR_RCC_SW_CLK1                0x40000014                //SoftWare Clock1 Gate Register
#define ADDR_RCC_APB_CLK                0x40000018                //APB Clock Divider
#define ADDR_RCC_APB_CLK_UPDATE         0x4000001C                //APB Clock Divider Enable

/* REGISTER */
#define  REG_RCC_PMCTL0                (*((volatile unsigned int *)(ADDR_RCC_PMCTL0        )))
#define  REG_RCC_PMCTL1                (*((volatile unsigned int *)(ADDR_RCC_PMCTL1        )))
#define  REG_RCC_PMCTL2                (*((volatile unsigned int *)(ADDR_RCC_PMCTL2        )))
#define  REG_RCC_PMCTL3                (*((volatile unsigned int *)(ADDR_RCC_PMCTL3        )))

#define  REG_RCC_RTCCTL                (*((volatile unsigned int *)(ADDR_RCC_RTCCTL        )))
#define  REG_RCC_RTCCNT                (*((volatile unsigned int *)(ADDR_RCC_RTCCNT        )))
#define  REG_RCC_RTCCC0                (*((volatile unsigned int *)(ADDR_RCC_RTCCC0        )))
#define  REG_RCC_RTCCC1                (*((volatile unsigned int *)(ADDR_RCC_RTCCC1        )))
#define  REG_RCC_RTCCC2                (*((volatile unsigned int *)(ADDR_RCC_RTCCC2        )))
#define  REG_RCC_RTCFLAG               (*((volatile unsigned int *)(ADDR_RCC_RTCFLAG       )))

#define  REG_RCC_CLK_SEL               (*((volatile unsigned int *)(ADDR_RCC_CLK_SEL       )))                //RTC Clock Selection
#define  REG_RCC_CLK_HF_CTL0           (*((volatile unsigned int *)(ADDR_RCC_CLK_HF_CTL0   )))                //RTC Clock Control0 Register
#define  REG_RCC_CLK_HF_CTL1           (*((volatile unsigned int *)(ADDR_RCC_CLK_HF_CTL1   )))                //RTC Clock Control1 Register

#define  REG_RCC_SW_RESET0             (*((volatile unsigned int *)(ADDR_RCC_SW_RESET0     )))
#define  REG_RCC_SW_RESET1             (*((volatile unsigned int *)(ADDR_RCC_SW_RESET1     )))
#define  REG_RCC_SW_CLK0               (*((volatile unsigned int *)(ADDR_RCC_SW_CLK0       )))
#define  REG_RCC_SW_RESET2             (*((volatile unsigned int *)(ADDR_RCC_SW_RESET2     )))
#define  REG_RCC_SW_RESET3             (*((volatile unsigned int *)(ADDR_RCC_SW_RESET3     )))
#define  REG_RCC_SW_CLK1               (*((volatile unsigned int *)(ADDR_RCC_SW_CLK1       )))
#define  REG_RCC_APB_CLK               (*((volatile unsigned int *)(ADDR_RCC_APB_CLK       )))
#define  REG_RCC_APB_CLK_UPDATE        (*((volatile unsigned int *)(ADDR_RCC_APB_CLK_UPDATE)))

#define  XTAL_TRIGGER_ENABLE()           REG_RCC_CLK_HF_CTL0 |= BIT(16)
#define  XTAL_TRIGGER_DISABLE()          REG_RCC_CLK_HF_CTL0 &= ~BIT(16)
#define  XTAL_OUTPUT_ENABLE()            REG_RCC_CLK_HF_CTL0 |= BIT(18)
#define  XTAL_OUTPUT_DISABLE()           REG_RCC_CLK_HF_CTL0 &= ~BIT(18)
#define  DLL_ENABLE()                    REG_RCC_CLK_HF_CTL1 |= BIT(7)
#define  DLL_DISABLE()                    REG_RCC_CLK_HF_CTL1 &= ~BIT(7)
#define  DLL32M_CLOCK_ENABLE()           REG_RCC_CLK_HF_CTL1 |= BIT(13)
#define  DLL32M_CLOCK_DISABLE()           REG_RCC_CLK_HF_CTL1 &= ~BIT(13)
#define  DLLn_CLOCK_ENABLE(n)            REG_RCC_CLK_HF_CTL1 |= BIT(n+11)
#define  DLLn_CLOCK_DISABLE(n)            REG_RCC_CLK_HF_CTL1 &= ~BIT(n+11)
#define  DBLE_CLOCK_ENABLE()             REG_RCC_CLK_HF_CTL1 |= BIT(21)
#define  DBLE_CLOCK_DISABLE()            REG_RCC_CLK_HF_CTL1 &= ~BIT(21)
#define  CLK_1P28M_ENABLE()              REG_RCC_CLK_SEL |= BIT(6)       //the source is 32M dll
#define  CLK_1P28M_DISABLE()             REG_RCC_CLK_SEL &= ~BIT(6)
#define  HCLK_DIV2_ENABLE()              REG_RCC_CLK_SEL |= BIT(15)      //use carefully
#define  HCLK_DIV2_DISABLE()             REG_RCC_CLK_SEL &= ~BIT(15)

#define  PCLK_DIV_STATUS()               REG_RCC_APB_CLK_UPDATE & 0x02

#define   CLAER_RTC_COUNT() 			REG_RCC_RTCCTL |= BIT(1)
#define   RUN_RTC()           			REG_RCC_RTCCTL |= BIT(0)
#define   STOP_RTC()          			REG_RCC_RTCCTL &= ~BIT(0)
/*
 * DINES
 ****************************************************************************************
 */

/*
 * ENUMERATION DEFINITIONS
 *****************************************************************************************
 */
typedef enum {
    MOD_NONE    = 0,
    MOD_WDT_RESET_EN =2,
  	MOD_DMA     =3,
  	MOD_AES     =4,
  	MOD_TIMER   =5,
  	MOD_WDT     =6,
  	MOD_COM     =7,
    MOD_UART    =8,
  	MOD_I2C0    =9,
  	MOD_I2C1    =10,
  	MOD_SPI0    =11,
  	MOD_SPI1    =12,
  	MOD_GPIO    =13,
  	MOD_I2S     =14,
  	MOD_QDEC    =15,
  	MOD_RNG     =16,
  	MOD_ADCC    =17,
  	MOD_PWM     =18,
  	MOD_SPIF    =19,
  	MOD_VOC     =20,
  	MOD_KSCAN   =31,
	MOD_RTC		=32,
    MOD_USR0    =33,
    MOD_USR1    =34,
    MOD_USR2    =35,
    MOD_USR3    =36,
    MOD_USR4    =37,
    MOD_USR5    =38,
    MOD_USR6    =39,
    MOD_USR8    =40,
}PeriphMod_t;

typedef enum {
    CLK32_XTAL = 0,
    CLK32_RC = 1,
} Clk32Src_t;

typedef enum {
    SYS_CLK_RC_32M      = 0,
    SYS_CLK_DLL_32M     = 1,
    SYS_CLK_XTAL_16M    = 2,
    SYS_CLK_DLL_48M     = 3,
	SYS_CLK_DLL_64M     = 4,
	SYS_CLK_DLL_96M     = 5,
	SYS_CLK_DBL_32M     = 6
}SysClkSrc_t;


/*
 * TYPE DEFINITIONS
 ****************************************************************************************
 */
typedef struct {
	PeriphMod_t mode;
	Clk32Src_t clk32src;
	SysClkSrc_t sysclksrc;
} RCCParam_t;

/*
 * FUNCTION DEFINITIONS
 ****************************************************************************************
 */
/**************************************************************************************
 * @fn          wdt_clk_sel
 *
 * @brief       This function process for low clock select; 0----RC 32k   1----XTAL 32k
 *
 * input parameters
 *
 * @param       enum LOWCLK_SEL clk:  0----RC 32k   1----XTAL 32k   
 *
 * output parameters
 *
 * @param       None.
 *
 * @return      None.
 **************************************************************************************/
static inline void wdt_clk_sel(Clk32Src_t clk){
	if(clk){
		BM_SET((volatile unsigned int  *)0x4000f03c,BIT(16));  //use xtal 32k
	}else{
		BM_CLR((volatile unsigned int  *)0x4000f03c,BIT(16));  //use rc 32k
	}
}

/*
 * FUNCTION DECLARATIONS
 ****************************************************************************************
 */
ErrCode_t HalRccPeriphReset(PeriphMod_t periphMod);
void HalRccChipReset (void);
ErrCode_t HalRccPeriphClockCmd (PeriphMod_t periphMod, FunctionalState_t newState);
ErrCode_t HalRccClk32kSrcConfig(Clk32Src_t src);
ErrCode_t HalRccSysClkSrcConfig(SysClkSrc_t src);
#endif /* end _RCC_H_ */
