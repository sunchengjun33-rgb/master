#ifndef __GPIO_H
#define __GPIO_H
#include "types.h"
#include "cst92f30.h"

#define NUMBER_OF_PINS      35
#define NUMBER_OF_IRQ_PINS  18

/*******************************GPIO REGISTER********************************************************/
/*REGISTER ADDRESS */
#define ADDR_GPIO_SWPORTA_DR                0x40008000               //Port A Data Register
#define ADDR_GPIO_SWPORTA_DDR               0x40008004               //Port A Data Direction Register
#define ADDR_GPIO_SWPORTA_CTL               0x40008008               //Port A Data Source
#define ADDR_GPIO_SWPORTB_DR                0x4000800c               //Port B Data Register
#define ADDR_GPIO_SWPORTB_DDR               0x40008010               //Port B Data Direction Register
#define ADDR_GPIO_SWPORTB_CTL               0x40008014               //Port B Data Source
#define ADDR_GPIO_INTEN                     0x40008030               //Interrupt Enable Register
#define ADDR_GPIO_INTMASK                   0x40008034               //Interrupt mask
#define ADDR_GPIO_INTTYPE_LEVEL             0x40008038               //Interrupt level
#define ADDR_GPIO_INT_POLARITY              0x4000803c               //Interrupt polarity
#define ADDR_GPIO_INTSTATUS                 0x40008040               //Interrupt status
#define ADDR_GPIO_RAW_INTSTATUS             0x40008044               //Raw interrupt status
#define ADDR_GPIO_DEBOUNCE                  0x40008048               //Debounce enable
#define ADDR_GPIO_PORTA_EOI                 0x4000804c               //Clear interrupt
#define ADDR_GPIO_EXT_PORTA                 0x40008050               //External Port A
#define ADDR_GPIO_EXT_PORTB                 0x40008054               //External Port B
#define ADDR_GPIO_LS_SYNC                   0x40008060               //Synchronization level
#define ADDR_GPIO_ID_CODE                   0x40008064               //GPIO ID code
#define ADDR_GPIO_VER_ID_CODE               0x4000806c               //GPIO Component Version
#define ADDR_GPIO_CONFIG_REG1               0x40008074               //GPIO Config Register1
#define ADDR_GPIO_CONFIG_REG2               0x40008070               //GPIO Config Register2

#define ADDR_BASE_GPIO_WAKEUP               0x4000F0A0                //GPIO wake up base address
#define ADDR_BASE_GPIO_PULL                 0x4000F008                //GPIO pull base address

// IOMUX
#define ADDR_GPIO_ANALOG_EN                 0x40003800               //Analog IO enable
#define ADDR_SPI_DEBUG_EN                   0x40003804               //SPI debug
#define ADDR_DEBUG_MUX_EN                   0x40003808               //debug_mux enable
#define ADDR_BASE_FULL_MUX_EN               0x4000380C               //full mux0/full mux1 enable. [8] must set to 0
#define ADDR_GPIO_PAPB                      0X40003814               //GPIO00~03 or GPIO13~16 Enable
#define ADDR_BASE_FMUX_FUN_SEL              0x40003818               //pad full mux function select
#define ADDR_BASE_PAD_PE_PULL_CTL           0x4000383C               //pe0/1 IO pull control
#define ADDR_BASE_PAD_PS_PULL_CTL           0x40003844               //ps0/1 IO pull control

/* REGISTER */
#define REG_GPIO_SWPORTA_DR                (*((volatile unsigned int *)(ADDR_GPIO_SWPORTA_DR   )))               //Port A Data Register
#define REG_GPIO_SWPORTA_DDR               (*((volatile unsigned int *)(ADDR_GPIO_SWPORTA_DDR  )))               //Port A Data Direction Register
#define REG_GPIO_SWPORTA_CTL               (*((volatile unsigned int *)(ADDR_GPIO_SWPORTA_CTL  )))               //Port A Data Source
#define REG_GPIO_SWPORTB_DR                (*((volatile unsigned int *)(ADDR_GPIO_SWPORTB_DR   )))               //Port B Data Register
#define REG_GPIO_SWPORTB_DDR               (*((volatile unsigned int *)(ADDR_GPIO_SWPORTB_DDR  )))               //Port B Data Direction Register
#define REG_GPIO_SWPORTB_CTL               (*((volatile unsigned int *)(ADDR_GPIO_SWPORTB_CTL  )))               //Port B Data Source
#define REG_GPIO_INTEN                     (*((volatile unsigned int *)(ADDR_GPIO_INTEN        )))               //Interrupt Enable Register
#define REG_GPIO_INTMASK                   (*((volatile unsigned int *)(ADDR_GPIO_INTMASK      )))               //Interrupt mask
#define REG_GPIO_INTTYPE_LEVEL             (*((volatile unsigned int *)(ADDR_GPIO_INTTYPE_LEVEL)))               //Interrupt level
#define REG_GPIO_INT_POLARITY              (*((volatile unsigned int *)(ADDR_GPIO_INT_POLARITY )))               //Interrupt polarity
#define REG_GPIO_INTSTATUS                 (*((volatile unsigned int *)(ADDR_GPIO_INTSTATUS    )))               //Interrupt status
#define REG_GPIO_RAW_INTSTATUS             (*((volatile unsigned int *)(ADDR_GPIO_RAW_INTSTATUS)))               //Raw interrupt status
#define REG_GPIO_DEBOUNCE                  (*((volatile unsigned int *)(ADDR_GPIO_DEBOUNCE     )))               //Debounce enable
#define REG_GPIO_PORTA_EOI                 (*((volatile unsigned int *)(ADDR_GPIO_PORTA_EOI    )))               //Clear interrupt
#define REG_GPIO_EXT_PORTA                 (*((volatile unsigned int *)(ADDR_GPIO_EXT_PORTA    )))               //External Port A
#define REG_GPIO_EXT_PORTB                 (*((volatile unsigned int *)(ADDR_GPIO_EXT_PORTB    )))               //External Port B
#define REG_GPIO_LS_SYNC                   (*((volatile unsigned int *)(ADDR_GPIO_LS_SYNC      )))               //Synchronization level
#define REG_GPIO_ID_CODE                   (*((volatile unsigned int *)(ADDR_GPIO_ID_CODE      )))               //GPIO ID code
#define REG_GPIO_VER_ID_CODE               (*((volatile unsigned int *)(ADDR_GPIO_VER_ID_CODE  )))               //GPIO Component Version
#define REG_GPIO_CONFIG_REG1               (*((volatile unsigned int *)(ADDR_GPIO_CONFIG_REG1  )))               //GPIO Config Register1
#define REG_GPIO_CONFIG_REG2               (*((volatile unsigned int *)(ADDR_GPIO_CONFIG_REG2  )))               //GPIO Config Register2
#define REG_GPIO_PAPB                      (*((volatile unsigned int *)(ADDR_GPIO_PAPB         )))               //GPIO00~03 or GPIO13~16 Enable
#define REG_GPIO_ANALOG_EN                 (*((volatile unsigned int  *)(ADDR_GPIO_ANALOG_EN   )))            //GPIO Analog enable

#define REG_FMUX_EN_FUC(i)                 (*((volatile unsigned int  *)(ADDR_BASE_FULL_MUX_EN + ((i >> 5) << 2))))
#define REG_GPIO_WAKEUP_EN(i)              (*((volatile unsigned int  *)(ADDR_BASE_GPIO_WAKEUP + ((i >> 5) << 2))))
#define REG_GPIO_WAKEUP_POL(i)  		   (*((volatile unsigned int  *)(ADDR_BASE_GPIO_PULL + ((i/10) << 2))))
#define REG_GPIO_PULL(i)                   (*((volatile unsigned int  *)(ADDR_BASE_GPIO_PULL + ((i/10) << 2))))
#define REG_PAD_EN(i)                      (*((volatile unsigned int  *)(ADDR_BASE_PAD_PE_PULL_CTL + ((i >> 5) << 2))))
#define REG_PAD_DS(i)                      (*((volatile unsigned int  *)(ADDR_BASE_PAD_PS_PULL_CTL + ((i >> 5) << 2))))
#define REG_SWPORT_DR(i)                   (*((volatile unsigned int  *)(ADDR_GPIO_SWPORTA_DR + ((i >> 5) << 2)*3)))
#define FMUX_FUNIO_SELECT(gpioPin,fmuxType) write_reg(ADDR_BASE_FMUX_FUN_SEL+((gpioPin >>2) << 2),((read_reg(ADDR_BASE_FMUX_FUN_SEL+((gpioPin >> 2) <<  2)))& (~(0xFF << ((gpioPin & 0x03) << 3))))|(fmuxType << ((gpioPin & 0x03) << 3)))

/*
 * DEFINES
 ****************************************************************************************
 */

/*
 * ENUMERATION DEFINITIONS
 *****************************************************************************************
 */

// Enumeration of GPIO pins
typedef enum{
    GPIO_P00   =   0,    P0  =  0,
	GPIO_P01   =   1,    P1  =  1,
	GPIO_P02   =   2,    P2  =  2,
	GPIO_P03   =   3,    P3  =  3,
	GPIO_P04   =   4,    P4  =  4,
	GPIO_P05   =   5,    P5  =  5,
	GPIO_P06   =   6,    P6  =  6,
	GPIO_P07   =   7,    P7  =  7,
	BOOT0      =   8,    P8  =  8,    
	GPIO_P09   =   9,    P9  =  9,
	GPIO_P10   =   10,   P10  =  10,
	GPIO_P11   =   11,   P11  =  11,   AIO0 = 11,
	GPIO_P12   =   12,   P12  =  12,   AIO1 = 12,
	GPIO_P13   =   13,   P13  =  13,   AIO2 = 13,
	GPIO_P14   =   14,   P14  =  14,   AIO3 = 14,
	GPIO_P15   =   15,   P15  =  15,   AIO4 = 15,
	GPIO_P16   =   16,   P16  =  16,   AIO5 = 16,   XTAL32_IN = 16,
	GPIO_P17   =   17,   P17  =  17,   AIO6 = 17,   XTAL32_OUT = 17,
	GPIO_P18   =   18,   P18  =  18,   AIO7 = 18,
	GPIO_P19   =   19,   P19  =  19,   AIO8 = 19,
	GPIO_P20   =   20,   P20  =  20,   AIO9 = 20,
	GPIO_P21   =   21,   P21  =  21,
	GPIO_P22   =   22,   P22  =  22,
	GPIO_P23   =   23,   P23  =  23,
	GPIO_P24   =   24,   P24  =  24,
	GPIO_P25   =   25,   P25  =  25,
	GPIO_P26   =   26,   P26  =  26,
	GPIO_P27   =   27,   P27  =  27,
	GPIO_P28   =   28,   P28  =  28,
	GPIO_P29   =   29,   P29  =  29,
	GPIO_P30   =   30,   P30  =  30,
	GPIO_P31   =   31,   P31  =  31,
	GPIO_P32   =   32,   P32  =  32,
	GPIO_P33   =   33,   P33  =  33,
	GPIO_P34   =   34,   P34  =  34,
	GPIO_DUMMY  =  0xff,
}GpioPin_t;

//GPIO multiplex Function
typedef enum {
    IIC0_SCL    = 0,
    IIC0_SDA    = 1,
    IIC1_SCL    = 2,
    IIC1_SDA    = 3,
    I2S_SCK     = 4,
    I2S_WS      = 5,
    I2S_SDO_0   = 6,
    I2S_SDI_0   = 7,
    UART_TX     = 8,
    UART_RX     = 9,
    PWM0        = 10,
    PWM1        = 11,
    PWM2        = 12,
    PWM3        = 13,
    PWM4        = 14,
    PWM5        = 15,
    SPI_0_SCK   = 16,
    SPI_0_SSN   = 17,
    SPI_0_TX    = 18,
    SPI_0_RX    = 19,
    SPI_1_SCK   = 20,
    SPI_1_SSN   = 21,
    SPI_1_TX    = 22,
    SPI_1_RX    = 23,
    CHAX        = 24,
    CHBX        = 25,
    CHIX        = 26,
    CHAY        = 27,
    CHBY        = 28,
    CHIY        = 29,
    CHAZ        = 30,
    CHBZ        = 31,
    CHIZ        = 32,
    CLK1P28M    = 33,
    ADC_IN      = 34,
    I2S_SDO_1   = 35,
    I2S_SDO_2   = 36,
    I2S_SDO_3   = 37,
    I2S_SDI_1   = 38,
    I2S_SDI_2   = 39,
    I2S_SDI_3   = 40,
 }GpioFmux_t;

//GPIO wakeup type
typedef enum {
    GPIO_WKUP_POSEDGE  	= 0, /*!< GPIO Wakeup By Posedge Edge */
    GPIO_WKUP_NEGEDGE   = 1, /*!< GPIO Wakeup By Negative Edge */
	GPIO_WKUP_NONE		= 2, /*!< None GPIO Wakeup */
} GpioWkupType_t;

//GPIO mode type
typedef enum {
    GPIO_MODE_IN   = 0, /*!< GPIO Input Mode */
    GPIO_MODE_OUT  = 1, /*!< GPIO Output Mode */
    GPIO_MODE_FMUX = 2, /*!< GPIO Multplex function Mode */
    GPIO_MODE_AF   = 3, /*!< GPIO Alternate function Mode */
} GpioMode_t;

//GPIO pull states (low/high)
typedef enum {
    GPIO_PUPD_NOPULL    = 0,
    GPIO_PUPD_UP        = 1,	//pull-up resistor is 100K
    GPIO_PUPD_UP_STRONG = 2,	//pull-up resistor is 10K
    GPIO_PUPD_DOWN      = 3,	//pull-down resistor is 100K
} GpioPupd_t;

/*
 * TYPE DEFINITIONS
 ****************************************************************************************
 */
typedef void (*pfnGpioHdlCB_t)(GpioPin_t pin, GpioWkupType_t type);
/*
 * FUNCTION DEFINITIONS
 ****************************************************************************************
 */


/*
 * FUNCTION DECLARATIONS
 ****************************************************************************************
 */
void __attribute__((used)) HalGpioIRQHandler(void);
void HalGpioSet(GpioPin_t gpioPin, BitAction_t bitVal);
bool HalGpioGet(GpioPin_t gpioPin);
ErrCode_t HalGpioPinInit(GpioPin_t gpioPin, GpioMode_t mode, GpioPupd_t pupd);
ErrCode_t HalGpioPupdConfig(GpioPin_t gpioPin, GpioPupd_t pupd);
ErrCode_t HalGpioModeConfig(GpioPin_t gpioPin, GpioMode_t mode);
ErrCode_t HalGpioFmuxConfig(GpioPin_t gpioPin, GpioFmux_t fumx);
ErrCode_t HalGpioWkupConfig(GpioPin_t gpioPin, GpioWkupType_t wkupType);
ErrCode_t HalGpioRegister(GpioPin_t pin, pfnGpioHdlCB_t posedgeHdl, pfnGpioHdlCB_t negedgeHdl);
ErrCode_t HalGpioUnregister(GpioPin_t pin);
ErrCode_t HalGpioInit(void);

#endif /* end __GPIO_H */

