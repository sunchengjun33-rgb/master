/**
  ******************************************************************************
  * @file    system_cst92f3x.c
  * @version V1.00
  * @date    2018.7.26
  * @brief   CMSIS Cortex-M0 Device System Source File for
  *          Chipsea CST92F3x Device Series
  * @details 
  * @note
  *
  ******************************************************************************
  */
    
#ifndef __CST92F3X_H
#define __CST92F3X_H

#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */
#include "types.h"

/* Exported constants --------------------------------------------------------*/     
/**
 * @brief CST92F30 Interrupt Number Definition
 */
#define __CM0_REV                 0 /*!< Core Revision r0p0                            */
#define __MPU_PRESENT             0 /*!< STM32F0xx do not provide MPU                  */
#define __NVIC_PRIO_BITS          2 /*!< STM32F0xx uses 2 Bits for the Priority Levels */
#define __Vendor_SysTickConfig    0 /*!< Set to 1 if different SysTick Config is used  */
  
/* Exported types ------------------------------------------------------------*/
/** 
  * @brief Interrupt Number Definition
  */
typedef enum IRQn
{
    /******  Cortex-M0 Processor Exceptions Numbers ***************************************************/

    /* ToDo: use this Cortex interrupt numbers if your device is a CORTEX-M0 device             */
    NonMaskableInt_IRQn             = -14,      /*!<  2 Non Maskable Interrupt                  */
    HardFault_IRQn                  = -13,      /*!<  3 Hard Fault Interrupt                    */
    SVCall_IRQn                     = -5,       /*!< 11 SV Call Interrupt                       */
    PendSV_IRQn                     = -2,       /*!< 14 Pend SV Interrupt                       */
    SysTick_IRQn                    = -1,       /*!< 15 System Tick Interrupt                   */

    /******  Device Specific Interrupt Numbers ********************************************************/
    /* ToDo: add here your device specific external interrupt numbers
         according the interrupt handlers defined in startup_Device.s   */
    TIM_IRQn                        = 2,        /*!<  2 M0 Timer Interrupt                      */
    WDT_IRQn                        = 3,        /*!<  3 M0 WDT Interrupt                        */
    BLE_IRQn                        = 4,        /*!<  4 BLE Interrupt                           */
    KSCAN_IRQn                      = 5,        /*!<  5 Keyscan Interrupt                       */
    RTC_IRQn                        = 6,        /*!<  6 RTC Interrupt                           */
    UART_IRQn                       = 11,       /*!<  11 UART Interrupt                         */
    I2C0_IRQn                       = 12,       /*!<  12 I2C0 Interrupt                         */
    I2C1_IRQn                       = 13,       /*!<  13 I2C1 Interrupt                         */
    SPI0_IRQn                       = 14,       /*!<  14 SPI0 Interrupt                         */
    SPI1_IRQn                       = 15,       /*!<  15 SPI1 Interrupt                         */
    GPIO_IRQn                       = 16,       /*!<  16 GPIO Interrupt                         */
    I2S_IRQn                        = 17,       /*!<  17 I2S Interrupt                          */
    SPIF_IRQn                       = 18,       /*!<  18 SPIF Interrupt                         */
    DMAC_INTR_IRQn                  = 19,       /*!<  19 DMAC_INTR Interrupt                    */
    DMAC_INTTC_IRQn                 = 20,       /*!<  20 DMAC_INTTC Interrupt                   */
    DMAC_INTERR_IRQn                = 21,       /*!<  21 DMAC_INTERR Interrupt                  */
    AES_IRQn                        = 28,       /*!<  28 AES Interrupt                          */
    ADC_IRQn                        = 29,       /*!<  29 ADC Interrupt                          */
    QDEC_IRQn                       = 30,       /*!<  30 QDEC Interrupt                         */
    RNG_IRQn                        = 31,       /*!<  31 RNG Interrupt                          */
} IRQn_Type;

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "core_cm0.h"
#include "system_cst92f30.h"

  
/* Exported types ------------------------------------------------------------*/
#if defined ( __CC_ARM   )
#pragma anon_unions
#endif
/** 
  * @brief WDT
  */
typedef struct
{
    __IO uint8_t  CR;   //0x0
         uint8_t  RESERVED0[3];
    __IO uint32_t TORR;  //0x4
    __O  uint32_t CCVR;  //0x8
    __IO uint32_t CRR;    //0xc
         uint8_t  STAT;   //0x10
         uint8_t  reserverd1[3];
    __IO uint8_t  EOI;    //0x14
         uint8_t  reserverd2[3];	
} WDT_TypeDef;

/** 
  * @brief General Purpose IO
  */
typedef struct
{
    __IO uint32_t swporta_dr;                              //0x00
    __IO uint32_t swporta_ddr;                             //0x04
    __IO uint32_t swporta_ctl;                             //0x08
    __IO uint32_t swportb_dr;                              //0x0c
    __IO uint32_t swportb_ddr;                             //0x10
    __IO uint32_t swportb_ctl;                             //0x14
	     uint32_t reserved8[6];                            //0x18-0x2c portC&D
    __IO uint32_t inten;		                           //0x30
    __IO uint32_t intmask;                                 //0x34
    __IO uint32_t inttype_level;                           //0x38
    __IO uint32_t int_polarity;                            //0x3c
    __I  uint32_t int_status;                              //0x40
    __IO uint32_t raw_instatus;                            //0x44
    __IO uint32_t debounce;                                //0x48
    __O  uint32_t porta_eoi;                               //0x4c
    __I  uint32_t ext_porta;                               //0x50
    __I  uint32_t ext_portb;                               //0x54
	     uint32_t reserved9[2];                            //0x58 0x5c
    __IO uint32_t ls_sync;                                 //0x60
    __I  uint32_t id_code;                                 //0x64
	     uint32_t reserved10[1];                           //0x68
    __I  uint32_t ver_id_code;                             //0x6c
    __I  uint32_t config_reg2;                             //0x70
    __I  uint32_t config_reg1;                             //0x74	
} GPIO_TypeDef;

/** 
  * @brief PCR
  */
typedef struct
{
	__IO uint32_t  RESET;   //0x0
	__IO uint32_t  RESET1;   //0x4
	__IO uint32_t  CLKG;   //0x8
	__IO uint32_t RESET2;   //0xc
	__IO uint32_t RESET3;   //0x10
	__IO uint32_t CLKG1;   //0x14
	__IO uint32_t APB_CLK;   //0x18
	__IO uint32_t APB_CLK_U;   //0x1c
	
} PCR_TypeDef;

/** 
  * @brief Timer
  */
typedef struct
{
    __IO uint32_t LoadCount;  //0x0
	__IO uint32_t CurrentCount;  //0x4
	__IO uint32_t ControlReg;  //0x8
	__IO uint32_t EOI;  //0xc
	__IO uint32_t status;   //0x10
	
} TIM_TypeDef;

/** 
  * @brief Timer sys
  */
typedef struct
{
    __IO uint32_t IntStatus;
	__IO uint32_t EOI;
	__IO uint32_t unMaskIntStatus;
	__IO uint32_t version;
} TIM_SYS_TypeDef;

/** 
  * @brief UART
  */
typedef struct
{
	union
	{
		__I  uint8_t  RBR;
		__IO  uint8_t  THR;
		__IO uint8_t  DLL;
		uint32_t RESERVED0;    //0x0
	};
	union
	{
		__IO uint8_t  DLH;
		__IO uint32_t IER;   //0x4
	};
	union
	{
		__I  uint32_t IIR;   //0x8
		__IO  uint8_t  FCR;
	};
	__IO uint8_t  LCR;   //0xc
	uint8_t  RESERVED1[3];//Reserved
	__IO uint32_t MCR; //0x10
	
	__I  uint8_t  LSR;  //0x14
	uint8_t  RESERVED2[3];//Reserved
	__IO uint32_t MSR;   //0x18
	
	__IO uint8_t  SCR;   //0x1c
	uint8_t  RESERVED3[3];//Reserved
	
	__IO uint32_t LPDLL;  //0x20
	
	__IO uint32_t LPDLH;  //0x24
	
	__IO uint32_t  recerved[2];
	
	union
    {		
		__IO uint32_t SRBR[16];  // 0x30~60xc
		__IO uint32_t STHR[16];		
	};
	__IO uint32_t  FAR;  //0x70
	
	__IO uint32_t  TFR;  //0x74
	
	__IO uint32_t  RFW;  // 0x78
	
	__IO uint32_t  USR;  // 0x7c
	
	__IO uint32_t  TFL;
	
	__IO uint32_t  RFL;
	
	__IO uint32_t  SRR;
	
	__IO uint32_t  SRTS;
	
	__IO uint32_t  SBCR;
	
	__IO uint32_t  SDMAM;
	
	__IO uint32_t  SFE;
	
	__IO uint32_t  SRT;
	
	__IO uint32_t  STET;  //0xa0
	
	__IO uint32_t  HTX;
	
	__IO uint32_t  DMASA;  //0xa8
	
	__IO uint32_t  reserved[18];
	
	__IO uint32_t  CPR;  //0xf4
	
	__IO uint32_t  UCV;
	
	__IO uint32_t  CTR;

} UART_TypeDef;

/** 
  * @brief I2C
  */
typedef struct
{
    __IO uint32_t  IC_CON; 
    __IO uint32_t  IC_TAR;
    __IO uint32_t  IC_SAR;
    __IO uint32_t  IC_HS_MADDR;
    __IO uint32_t  IC_DATA_CMD; //0x10
    __IO uint32_t  IC_SS_SCL_HCNT;
    __IO uint32_t  IC_SS_SCL_LCNT;
    __IO uint32_t  IC_FS_SCL_HCNT;
    __IO uint32_t  IC_FS_SCL_LCNT; //0x20
    __IO uint32_t  IC_HS_SCL_HCNT;   
    __IO uint32_t  IC_HS_SCL_LCNT;
    __IO uint32_t  IC_INTR_STAT;
    __IO uint32_t  IC_INTR_MASK;  //0x30
    __IO uint32_t  IC_RAW_INTR_STAT;
    __IO uint32_t  IC_RX_TL;   
    __IO uint32_t  IC_TX_TL;
    __IO uint32_t  IC_CLR_INTR;  //0x40
    __IO uint32_t  IC_CLR_UNDER;
    __IO uint32_t  IC_CLR_RX_OVER;
    __IO uint32_t  IC_CLR_TX_OVER;  
    __IO uint32_t  IC_CLR_RD_REQ;  //0x50
    __IO uint32_t  IC_CLR_TX_ABRT;
    __IO uint32_t  IC_CLR_RX_DONE;
    __IO uint32_t  IC_CLR_ACTIVITY;
    __IO uint32_t  IC_CLR_STOP_DET;  //0x60  
    __IO uint32_t  IC_CLR_START_DET;
    __IO uint32_t  IC_CLR_GEN_CALL;
    __IO uint32_t  IC_ENABLE;
    __IO uint32_t  IC_STATUS;  //0x70
    __IO uint32_t  IC_TXFLR;  
    __IO uint32_t  IC_RXFLR;
    __IO uint32_t  IC_SDA_HOLD;
    __IO uint32_t  IC_TX_ABRT_SOURCE;  //0x80
    __IO uint32_t  IC_SLV_DATA_NACK_ONLY;
    __IO uint32_t  IC_DMA_CR;  
    __IO uint32_t  IC_DMA_TDLR;
    __IO uint32_t  IC_DMA_RDLR; //0x90
    __IO uint32_t  IC_SDA_SETUP;
    __IO uint32_t  IC_ACK_GENERAL_CALL;
    __IO uint32_t  IC_ENABLE_STATUS;
    __IO uint32_t  IC_FS_SPKLEN;  //0xa0
    __IO uint32_t  IC_HS_SPKLEN;
   	
} I2C_TypeDef;


/** 
  * @brief I2S block
  */
typedef struct
{
    __IO uint32_t IER;
    __IO uint32_t IRER;
    __IO  uint32_t ITER;
    __IO  uint32_t CER;
    __IO  uint32_t CCR;
    __IO uint32_t RXFFR;
    __IO uint32_t TXFFR;
	
} I2S_BLOCK_TypeDef;

/** 
  * @brief I2S
  */
typedef struct
{
	union{
        __IO uint32_t LRBR;       //0x20
        __IO uint32_t LTHR;       //0x20
	};                            
	union{                        
        __IO uint32_t RRBR;       // 0x24
        __IO uint32_t RTHR;       //0x24
	};
    __IO uint32_t RER;            //0x28
    __IO uint32_t TER;            //0x2c
    __IO uint32_t RCR;            //0x30
	__IO uint32_t TCR;            //0x34
	__IO uint32_t ISR;            //0x38
	__IO uint32_t IMR;            //0x3c
	__IO uint32_t ROR;            //0x40
	__IO uint32_t TOR;            //0x44
	__IO uint32_t  RFCR;          //0x48
	__IO uint32_t  TFCR;          //0x4c
	__IO uint32_t  RFF;           //0x50
	__IO uint32_t  TFF;           //0x54
		
} I2S_TypeDef;

/** 
  * @brief SPI
  */
typedef struct
{
    __IO uint16_t     CR0;           //0x0                /*!< Offset: 0x000 Control Register 0 (R/W) */
	     uint16_t     reserved1;
    __IO uint16_t     CR1;           //0x04                 /*!< Offset: 0x004 Control Register 1 (R/W) */
		 uint16_t     reserved2;
	__IO uint8_t      SSIEN;         //0x08
		 uint8_t      reserved3[3];
	__IO uint8_t      MWCR;          // 0x0c
		 uint8_t      reserved4[3];
	__IO uint8_t      SER;           //0x10
		 uint8_t      reserved5[3];
	__IO uint16_t     BAUDR;         //0x14
		 uint16_t     reserved6;
	__IO uint32_t     TXFTLR;        //0x18
	__IO uint32_t     RXFTLR;        //0x1c
	__O  uint32_t     TXFLR;         //0x20
	__O  uint32_t     RXFLR;         //0x24
	
	__IO uint8_t      SR;            //0x28
	     uint8_t      reserved7[3];
	__IO uint32_t     IMR;           //0x2c
	__IO uint32_t     ISR;           //0x30
	__IO uint32_t     RISR;          //0x34
	__IO uint32_t     TXOICR;        //0x38
	__IO uint32_t     RXOICR;        //0x3c
	__IO uint32_t     RXUICR;        //0x40
	__IO uint32_t     MSTICR;        //0x44
	__IO uint32_t     ICR;           //0x48
	__IO uint32_t     DMACR;         //0x4c
	__IO uint32_t     DMATDLR;       //0x50
	__IO uint32_t     DMARDLR;       //0x54
	__IO uint32_t     IDR;           //0x5c
	__IO uint32_t     SSI_COM_VER;   //0x5c
	__IO uint16_t     DataReg[72];
	__IO uint8_t      RX_SAMPLE_DLY;
 
} SPI_TypeDef;

/** 
  * @brief IOMUX
  */
typedef struct{
	
	__IO uint32_t    Analog_IO_en;
	__IO uint32_t    SPI_debug_en;
	__IO uint32_t    debug_mux_en;
	__IO uint32_t    full_mux0_en;         // 0xc
	__IO uint32_t    full_mux1_en;         // 0x10
	__IO uint32_t    gpio_pad_en;          
	__IO uint32_t    gpio_0_3_sel;         
	__IO uint32_t    gpio_4_7_sel;         
	__IO uint32_t    gpio_8_11_sel;         //0x20
	__IO uint32_t    gpio_12_15_sel;       
	__IO uint32_t    gpio_16_19_sel;       
	__IO uint32_t    gpio_20_23_sel;       
	__IO uint32_t    gpio_24_27_sel;        //0x30
	__IO uint32_t    gpio_28_31_sel;
	__IO uint32_t    gpio_32_34_sel;
	__IO uint32_t    pad_pe0;
	__IO uint32_t    pad_pe1;               //0x40
	__IO uint32_t    pad_ps0;               
	__IO uint32_t    pad_ps1;               
	__IO uint32_t    keyscan_in_en;         
	__IO uint32_t    keyscan_out_en;        //0x50
	
} IOMUX_TypeDef;

/** 
  * @brief AON
  */
typedef struct{
	
	__IO uint32_t    PWROFF;         //0x00
	__IO uint32_t    PWRSLP;         //0x04
	__IO uint32_t    IOCTL0;         //0x08
	__IO uint32_t    IOCTL1;         // 0x0c
	__IO uint32_t    IOCTL2;         // 0x10
	__IO uint32_t    PMCTL0;         // 0x14
	__IO uint32_t    PMCTL1;         //0x18  
	__IO uint32_t    PMCTL2_0;         //0x1c
	__IO uint32_t    PMCTL2_1;         //0x20
} AON_TypeDef;

/** 
  * @brief RTC
  */
typedef struct{
	__IO uint32_t    RTCCTL;          //0x24
	__IO uint32_t    RTCCNT;          //0x28
	__IO uint32_t    RTCCC0;          //0x2c
	__IO uint32_t    RTCCC1;          //0x30
	__IO uint32_t    RTCCC2;          //0x34
	__IO uint32_t    RTCFLAG;         //0x38
} RTC_TypeDef;

/** 
  * @brief WAKEUP
  */
typedef struct{
	__IO uint32_t    io_wu_mask_31_0;          //0xa0
	__IO uint32_t    io_wu_mask_34_32;          //0xa4
} WAKEUP_TypeDef;

/** 
  * @brief PCRM
  */
typedef struct{
	__IO uint32_t    CLKSEL;          //0x3c
	__IO uint32_t    CLKHF_CTL0;          //0x40
	__IO uint32_t    CLKHF_CTL1;          //0x44
	__IO uint32_t    ANA_CTL;          //0x48
	__IO uint32_t    mem_0_1_dvs;          //0x4c
	__IO uint32_t    mem_2_3_4_dvs;          //0x50
	__IO uint32_t    efuse_cfg;          //0x54
	__IO uint32_t    chip_state;          //0x58
	__IO uint32_t    cal_rw;          //0x58
	__IO uint32_t    cal_ro0;          //0x5c
	__IO uint32_t    cal_ro1;          //0x60
	__IO uint32_t    cal_ro2;          //0x64
	__IO uint32_t    ADC_CTL0;          //0x68
	__IO uint32_t    ADC_CTL1;          //0x6c
	__IO uint32_t    ADC_CTL2;          //0x70
	__IO uint32_t    ADC_CTL3;          //0x74
	__IO uint32_t    ADC_CTL4;          //0x7c
} PCRM_TypeDef;

/** 
  * @brief ADC
  */
typedef struct{
	__IO uint32_t    enable;          //0
	__IO uint32_t    reserve[2];          //4~8
	__IO uint32_t    control_1;          //c
	__IO uint32_t    control_2;          //10
	__IO uint32_t    control_3;          //14
	__IO uint32_t    control_4;         //18
	__IO uint32_t    reserve1[6];         //1c~30
	__IO uint32_t    intr_mask;          //34
	__IO uint32_t    intr_clear;         //38
	__IO uint32_t    intr_status;        //3c
} ADCC_TypeDef;

/** 
  * @brief RNG
  */
typedef struct{
	__IO uint32_t    DAT;          	//0
	__IO uint32_t    CR;          	//4
	__IO uint32_t    FLAG;         	//8
} RNG_TypeDef;

#if defined ( __CC_ARM   )
#pragma no_anon_unions
#endif

/* Exported constants --------------------------------------------------------*/
#define APB0_BASE           (0x40000000UL)
#define APB1_BASE           (0x40020000UL)
#define APB2_BASE           (0x4000F000UL)


/* APB0 peripherals   */
#define PCR_BASE            (APB0_BASE + 0x0000)
#define TIM5_BASE         	(APB0_BASE + 0x1000)
#define TIM6_BASE         	(APB0_BASE + 0x1014)
#define TIM7_BASE         	(APB0_BASE + 0x1028)
#define TIM8_BASE         	(APB0_BASE + 0x103c)
#define COM_BASE            (APB0_BASE + 0x3000)
#define IOMUX_BASE          (APB0_BASE + 0x3800)
#define UART_BASE          (APB0_BASE + 0x4000)
#define I2C0_BASE           (APB0_BASE + 0x5000)
#define I2C1_BASE           (APB0_BASE + 0x5800)
#define SPI0_BASE           (APB0_BASE + 0x6000)
#define SPI1_BASE           (APB0_BASE + 0x7000)
#define GPIOA_BASE          (APB0_BASE + 0x8000)
#define GPIOB_BASE          (APB0_BASE + 0x8080)
#define I2S_BASE            (APB0_BASE + 0x9000)
#define DMIC_BASE           (APB0_BASE + 0xA000)
#define QDEC_BASE           (APB0_BASE + 0xB000)
#define RNG_BASE            (APB0_BASE + 0xC000)
#define PWM_BASE            (APB0_BASE + 0xE000)		

/* APB1 peripherals   */
#define KSCAN_BASE          (APB1_BASE + 0x4000)
#define TIM1_BASE           (APB1_BASE + 0x1000)
#define TIM2_BASE           (APB1_BASE + 0x1014)
#define TIM3_BASE           (APB1_BASE + 0x1028)
#define TIM4_BASE           (APB1_BASE + 0x103c)
#define TIM_SYS_BASE        (APB1_BASE + 0x10a0)
#define WDT_BASE            (APB1_BASE + 0x2000)

/* APB2 peripherals   */
#define AON_BASE            (APB2_BASE + 0x0000)
#define RTC_BASE            (APB2_BASE + 0x0024)
#define PCRM_BASE           (APB2_BASE + 0x003c)
#define WAKEUP_BASE         (APB2_BASE + 0x00a0)

/* Other peripherals   */
#define SRAM0_BASE          (0x1FFF0000UL)
#define SRAM1_BASE          (0x1FFF8000UL)
#define SRAM2_BASE          (0x20000000UL)
#define SRAM3_BASE          (0x20010000UL)
#define SRAM4_BASE          (0x20012000UL)

#define FLASH_BASE          (0x11000000UL)
                               
#define BBTOP_BASE          (0x40030000UL)
#define LL_BASE             (0x40031000UL)
#define AES_BASE            (0x40040000UL)
#define ADCC_BASE           (0x40050000UL)

/////////////////////////////////////////////////////////////

#define PCR               	((PCR_TypeDef *) PCR_BASE )
#define TIM5				((TIM_TypeDef *) TIM5_BASE )
#define TIM6				((TIM_TypeDef *) TIM6_BASE )
#define TIM7				((TIM_TypeDef *) TIM7_BASE )
#define TIM8				((TIM_TypeDef *) TIM8_BASE )
#define IOMUX             	((IOMUX_TypeDef *) IOMUX_BASE)
#define SPI0              	((SPI_TypeDef *) SPI0_BASE)
#define SPI1             	((SPI_TypeDef *) SPI1_BASE)
#define UART              	((UART_TypeDef *) UART_BASE)
#define I2C0              	((I2C_TypeDef  *) I2C0_BASE)
#define I2C1              	((I2C_TypeDef  *) I2C1_BASE)
#define I2S_BLOCK         	((I2S_BLOCK_TypeDef  *) I2S_BASE)
#define I2S0              	((I2S_TypeDef  *) (I2S_BASE+0x20))
#define RTC               	((RTC_TypeDef  *) RTC_BASE)
#define GPIOA              	((GPIO_TypeDef *) GPIOA_BASE )
#define AON                	((AON_TypeDef  *) AON_BASE)
#define PCRM               	((PCRM_TypeDef  *) PCRM_BASE)
#define WAKEUP             	((WAKEUP_TypeDef*) WAKEUP_BASE)
#define ADCC                ((ADCC_TypeDef  *) ADCC_BASE)
#define RNG					((RNG_TypeDef *)RNG_BASE)

#define WDT               	((WDT_TypeDef *) WDT_BASE )
#define TIM1              	((TIM_TypeDef *) TIM1_BASE )
#define TIM2              	((TIM_TypeDef *) TIM2_BASE )
#define TIM3              	((TIM_TypeDef *) TIM3_BASE )
#define TIM4              	((TIM_TypeDef *) TIM4_BASE )
#define TIMS              	((TIM_SYS_TypeDef *) TIM_SYS_BASE )

/******************************************************************************/
/*                         Peripheral memory map(CP)                          */
/******************************************************************************/
/* Base addresses                                                             */


//#define AP_STATUS1_REG            (*((volatile unsigned int *) 0x40003010 ))
//#define AP_STATUS2_REG            (*((volatile unsigned int *) 0x40003014 ))
//#define AP_EVENT_REC_REG          (*((volatile unsigned int *) 0x40003024 ))
//#define AP_STCALIB                (*((volatile unsigned int *) 0x40003028 ))
#define REG_PERIPHERAL_MASTER_SELECT    (*((volatile unsigned int *) 0x4000302C))	


#define PM_BASE  0x4000F000


//////////////////////////////////////////////////////////

#define IRQ_PRIO_REALTIME     0
#define IRQ_PRIO_HIGH         1
#define IRQ_PRIO_HAL          2
#define IRQ_PRIO_THREAD       3
#define IRQ_PRIO_APP          3



/* Exported functions --------------------------------------------------------*/ 
#define HSI_VALUE       ((uint32_t)32000000) /*!< Value of the Internal oscillator in Hz*/
#define HSE_VALUE       ((uint32_t)16000000) /*!< Value of the External oscillator in Hz */

#define SYSTEM_CLOCK    (3 * HSE_VALUE)

#ifdef __cplusplus
}
#endif

#endif /* __CST92F3X_H */

/********************** (C) COPYRIGHT CHIPSEA TECHNOLOGIES *****END OF FILE****/
