#ifndef _SPI_H_
#define _SPI_H_

#include "types.h"
#include "cst92f30.h"

#define ADDR_SPI0_CONTROL0 0x40006000
#define ADDR_SPI0_CONTROL1 0x40006004
#define ADDR_SPI0_SSIEN 0x40006008
#define ADDR_SPI0_MWCR 0x4000600C
#define ADDR_SPI0_SER 0x40006010
#define ADDR_SPI0_BAUDR 0x40006014
#define ADDR_SPI0_TXFTLR 0x40006018
#define ADDR_SPI0_RXFTLR 0x4000601C
#define ADDR_SPI0_TXFLR 0x40006020
#define ADDR_SPI0_RXFLR 0x40006024
#define ADDR_SPI0_SR 0x40006028
#define ADDR_SPI0_IMR 0x4000602C
#define ADDR_SPI0_ISR 0x40006030
#define ADDR_SPI0_RISR 0x40006034
#define ADDR_SPI0_TXOICR 0x40006038
#define ADDR_SPI0_RXOICR 0x4000603C
#define ADDR_SPI0_RXUICR 0x40006040
#define ADDR_SPI0_MSTICR 0x40006044
#define ADDR_SPI0_ICR 0x40006048
#define ADDR_SPI0_DMACR 0x4000604C
#define ADDR_SPI0_DMATDLR 0x40006050
#define ADDR_SPI0_DMARDLR 0x40006054
#define ADDR_SPI0_IDR 0x40006058
#define ADDR_SPI0_SSI_COMP_VER 0x4000605C
#define ADDR_SPI0_DATA_REGISTER 0x40006060
#define ADDR_SPI0_RX_SAMPLE_DLY 0x400060FC

#define ADDR_SPI1_CONTROL0 0x40007000
#define ADDR_SPI1_CONTROL1 0x40007004
#define ADDR_SPI1_SSIEN 0x40007008
#define ADDR_SPI1_MWCR 0x4000700C
#define ADDR_SPI1_SER 0x40007010
#define ADDR_SPI1_BAUDR 0x40007014
#define ADDR_SPI1_TXFTLR 0x40007018
#define ADDR_SPI1_RXFTLR 0x4000701C
#define ADDR_SPI1_TXFLR 0x40007020
#define ADDR_SPI1_RXFLR 0x40007024
#define ADDR_SPI1_SR 0x40007028
#define ADDR_SPI1_IMR 0x4000702C
#define ADDR_SPI1_ISR 0x40007030
#define ADDR_SPI1_RISR 0x40007034
#define ADDR_SPI1_TXOICR 0x40007038
#define ADDR_SPI1_RXOICR 0x4000703C
#define ADDR_SPI1_RXUICR 0x40007040
#define ADDR_SPI1_MSTICR 0x40007044
#define ADDR_SPI1_ICR 0x40007048
#define ADDR_SPI1_DMACR 0x4000704C
#define ADDR_SPI1_DMATDLR 0x40007050
#define ADDR_SPI1_DMARDLR 0x40007054
#define ADDR_SPI1_IDR 0x40007058
#define ADDR_SPI1_SSI_COMP_VER 0x4000705C
#define ADDR_SPI1_DATA_REGISTER 0x40007060
#define ADDR_SPI1_RX_SAMPLE_DLY 0x400070FC

#define REG_SPI0_CONTROL0 (*((volatile unsigned int *)(ADDR_SPI0_CONTROL0)))
#define REG_SPI0_CONTROL1 (*((volatile unsigned int *)(ADDR_SPI0_CONTROL1)))
#define REG_SPI0_SSIEN (*((volatile unsigned int *)(ADDR_SPI0_SSIEN)))
#define REG_SPI0_MWCR (*((volatile unsigned int *)(ADDR_SPI0_MWCR)))
#define REG_SPI0_SER (*((volatile unsigned int *)(ADDR_SPI0_SER)))
#define REG_SPI0_BAUDR (*((volatile unsigned int *)(ADDR_SPI0_BAUDR)))
#define REG_SPI0_TXFTLR (*((volatile unsigned int *)(ADDR_SPI0_TXFTLR)))
#define REG_SPI0_RXFTLR (*((volatile unsigned int *)(ADDR_SPI0_RXFTLR)))
#define REG_SPI0_TXFLR (*((volatile unsigned int *)(ADDR_SPI0_TXFLR)))
#define REG_SPI0_RXFLR (*((volatile unsigned int *)(ADDR_SPI0_RXFLR)))
#define REG_SPI0_SR (*((volatile unsigned int *)(ADDR_SPI0_SR)))
#define REG_SPI0_IMR (*((volatile unsigned int *)(ADDR_SPI0_IMR)))
#define REG_SPI0_ISR (*((volatile unsigned int *)(ADDR_SPI0_ISR)))
#define REG_SPI0_RISR (*((volatile unsigned int *)(ADDR_SPI0_RISR)))
#define REG_SPI0_TXOICR (*((volatile unsigned int *)(ADDR_SPI0_TXOICR)))
#define REG_SPI0_RXOICR (*((volatile unsigned int *)(ADDR_SPI0_RXOICR)))
#define REG_SPI0_RXUICR (*((volatile unsigned int *)(ADDR_SPI0_RXUICR)))
#define REG_SPI0_MSTICR (*((volatile unsigned int *)(ADDR_SPI0_MSTICR)))
#define REG_SPI0_ICR (*((volatile unsigned int *)(ADDR_SPI0_ICR)))
#define REG_SPI0_DMACR (*((volatile unsigned int *)(ADDR_SPI0_DMACR)))
#define REG_SPI0_DMATDLR (*((volatile unsigned int *)(ADDR_SPI0_DMATDLR)))
#define REG_SPI0_DMARDLR (*((volatile unsigned int *)(ADDR_SPI0_DMARDLR)))
#define REG_SPI0_IDR (*((volatile unsigned int *)(ADDR_SPI0_IDR)))
#define REG_SPI0_SSI_COMP_VER (*((volatile unsigned int *)(ADDR_SPI0_SSI_COMP_VER)))
#define REG_SPI0_DATA_REGISTER (*((volatile unsigned int *)(ADDR_SPI0_DATA_REGISTER)))
#define REG_SPI0_RX_SAMPLE_DLY (*((volatile unsigned int *)(ADDR_SPI0_RX_SAMPLE_DLY)))

#define REG_SPI1_CONTROL0 (*((volatile unsigned int *)(ADDR_SPI1_CONTROL0)))
#define REG_SPI1_CONTROL1 (*((volatile unsigned int *)(ADDR_SPI1_CONTROL1)))
#define REG_SPI1_SSIEN (*((volatile unsigned int *)(ADDR_SPI1_SSIEN)))
#define REG_SPI1_MWCR (*((volatile unsigned int *)(ADDR_SPI1_MWCR)))
#define REG_SPI1_SER (*((volatile unsigned int *)(ADDR_SPI1_SER)))
#define REG_SPI1_BAUDR (*((volatile unsigned int *)(ADDR_SPI1_BAUDR)))
#define REG_SPI1_TXFTLR (*((volatile unsigned int *)(ADDR_SPI1_TXFTLR)))
#define REG_SPI1_RXFTLR (*((volatile unsigned int *)(ADDR_SPI1_RXFTLR)))
#define REG_SPI1_TXFLR (*((volatile unsigned int *)(ADDR_SPI1_TXFLR)))
#define REG_SPI1_RXFLR (*((volatile unsigned int *)(ADDR_SPI1_RXFLR)))
#define REG_SPI1_SR (*((volatile unsigned int *)(ADDR_SPI1_SR)))
#define REG_SPI1_IMR (*((volatile unsigned int *)(ADDR_SPI1_IMR)))
#define REG_SPI1_ISR (*((volatile unsigned int *)(ADDR_SPI1_ISR)))
#define REG_SPI1_RISR (*((volatile unsigned int *)(ADDR_SPI1_RISR)))
#define REG_SPI1_TXOICR (*((volatile unsigned int *)(ADDR_SPI1_TXOICR)))
#define REG_SPI1_RXOICR (*((volatile unsigned int *)(ADDR_SPI1_RXOICR)))
#define REG_SPI1_RXUICR (*((volatile unsigned int *)(ADDR_SPI1_RXUICR)))
#define REG_SPI1_MSTICR (*((volatile unsigned int *)(ADDR_SPI1_MSTICR)))
#define REG_SPI1_ICR (*((volatile unsigned int *)(ADDR_SPI1_ICR)))
#define REG_SPI1_DMACR (*((volatile unsigned int *)(ADDR_SPI1_DMACR)))
#define REG_SPI1_DMATDLR (*((volatile unsigned int *)(ADDR_SPI1_DMATDLR)))
#define REG_SPI1_DMARDLR (*((volatile unsigned int *)(ADDR_SPI1_DMARDLR)))
#define REG_SPI1_IDR (*((volatile unsigned int *)(ADDR_SPI1_IDR)))
#define REG_SPI1_SSI_COMP_VER (*((volatile unsigned int *)(ADDR_SPI1_SSI_COMP_VER)))
#define REG_SPI1_DATA_REGISTER (*((volatile unsigned int *)(ADDR_SPI1_DATA_REGISTER)))
#define REG_SPI1_RX_SAMPLE_DLY (*((volatile unsigned int *)(ADDR_SPI1_RX_SAMPLE_DLY)))

#define SPI_FIFO_SIZE				8

#define SPI_RX_FIFO_IS_FULL(SPIx)		(SPIx->SR & 0x10)
#define SPI_RX_FIFO_IS_NOT_EMPTY(SPIx)	(SPIx->SR & 0x08)
#define SPI_TX_FIFO_IS_EMPTY(SPIx)		(SPIx->SR & 0x04)
#define SPI_TX_FIFO_IS_NOT_FULL(SPIx)	(SPIx->SR & 0x02)
#define SPI_IS_BUSY(SPIx)				(SPIx->SR & 0x01)
#define SPI_DATA             			SPIx->DataReg[0]

#define SPI_MASTER_SELECT(num)	((REG_PERIPHERAL_MASTER_SELECT) |= (BIT(num) | BIT(num + 4)))
#define SPI_SLAVE_SELECT(num)	((REG_PERIPHERAL_MASTER_SELECT) &= ~(BIT(num)))

/**
* @enum SpiEvtType_t
* @brief spi event type struct
*/
typedef enum {
	SPI_EVT_TYPE_SLAVE_RX_DATA = 1,			//!< the event about receive data when the role is slave
	SPI_EVT_TYPE_MASTER_TRX_COMPLETED,		//!< the event about transfer complete when the role is master
}SpiEvtType_t;

/**
* @enum SpiEvt_t
* @brief spi event struct
*/
typedef struct {
	uint8_t   type;		//!< the value is from SpiEvtType_t
    uint8_t*  data;
    uint8_t   len;
}SpiEvt_t;

typedef void (*pfnSpiHdlCB_t)(SpiEvt_t *Evt);

/**
* @enum SpiRole_t
* @brief enum type about spi role
*/
typedef enum
{
	SPI_ROLE_SLAVE = 0, //!< spi slave
	SPI_ROLE_MASTER,	//!< spi master
} SpiRole_t;

/**
* @enum SpiMode_t
* @brief enum type about spi mode
*/
typedef enum
{
	SPI_MODE0 = 0, //!< SCPOL=0,SCPH=0
	SPI_MODE1,	 //!< SCPOL=0,SCPH=1
	SPI_MODE2,	 //!< SCPOL=1,SCPH=0
	SPI_MODE3,	 //!< SCPOL=1,SCPH=1
} SpiMode_t;

/**
* @enum SpiIntFlag_t
* @brief spi interrupt flag
*/
typedef enum
{
	SPI_TX_FIFO_EMPTY = 0x01,	 		//!< spi send fifo empty interrupt flag
	SPI_TX_FIFO_OVERFLOW = 0x02,  		//!< spi send fifo overflow interrupt flag
	SPI_RX_FIFO_UNDERFLOW = 0x04, 		//!< spi receive fifo underflow interrupt flag
	SPI_RX_FIFO_OVERFLOW = 0x08,  		//!< spi receive fifo overflow interrupt flag
	SPI_RX_FIFO_FULL = 0x10,	  		//!< spi receive fifo full interrupt flag
} SpiIntFlag_t;

/**
* @enum SpiWorkMode_t
* @brief enum type about spi work mode
*/
typedef enum {
	SPI_WORK_MODE_POLLING = 0,
	SPI_WORK_MODE_INT = 1,
}SpiWorkMode_t;

/**
* @enum SpiDataWidth_t
* @brief enum type about spi data width
*/
typedef enum
{
	SPI_DATA_WIDTH_4BIT = 0x3, //!< spi data width 4bits
	SPI_DATA_WIDTH_5BIT,	   //!< spi data width 5bits
	SPI_DATA_WIDTH_6BIT,	   //!< spi data width 6bits
	SPI_DATA_WIDTH_7BIT,	   //!< spi data width 7bits
	SPI_DATA_WIDTH_8BIT,	   //!< spi data width 8bits
	SPI_DATA_WIDTH_9BIT,	   //!< spi data width 9bits
	SPI_DATA_WIDTH_10BIT,	  //!< spi data width 10bits
	SPI_DATA_WIDTH_11BIT,	  //!< spi data width 11bits
	SPI_DATA_WIDTH_12BIT,	  //!< spi data width 12bits
	SPI_DATA_WIDTH_13BIT,	  //!< spi data width 13bits
	SPI_DATA_WIDTH_14BIT,	  //!< spi data width 14bits
	SPI_DATA_WIDTH_15BIT,	  //!< spi data width 15bits
	SPI_DATA_WIDTH_16BIT,	  //!< spi data width 16bits
} SpiDataWidth_t;

/**
* @enum SpiTransferMode_t
* @brief enum type about spi transfer mode
*/
typedef enum
{
	SPI_TRXD = 0,				//!< Transmit & Receive
	SPI_TXD,					//!< Transmit Only
	SPI_RXD,					//!< Receive Only
	SPI_EEPROM					//!< EEPROM Read
}SpiTransferMode_t;

/**
* @enum SpiCfg_t
* @brief spi config struct
*/
typedef struct
{
	GpioPin_t spiCs;			 //!< spi cs pin
	GpioPin_t spiSck;			 //!< spi sclk pin
	GpioPin_t spiMiso;			 //!< spi miso pin
	GpioPin_t spiMosi;			 //!< spi mosi pin
	uint32_t spiFrequency;		 //!< spi sclk frequency, it's valid when role is master
	SpiRole_t spiRole;			 //!< spi role, master or slave
	SpiMode_t spiMode;			 //!< spi mode, 
	SpiDataWidth_t spiDataWidth; //!< spi data width
	//SpiTransferMode_t spiTransferMode;	//!< spi transfer mode
	SpiWorkMode_t spiWorkMode;	 //!< spi work mode, polling or int, it's valid when role is master
	bool spiSoftCS;				 //!< spi soft cs control, it's valid when role is master
	pfnSpiHdlCB_t evtHdlCB;		 //!< spi user callback function
} SpiCfg_t;

void __attribute__((used)) HalSpi0IRQHandler(void);
void __attribute__((used)) HalSpi1IRQHandler(void);
ErrCode_t HalSpiRxFIFOThresholdConfig(SPI_TypeDef* SPIx, uint8_t rxFIFOThreshold);
ErrCode_t HalSpiTxFIFOThresholdConfig(SPI_TypeDef* SPIx, uint8_t txFIFOThreshold);
void HalSpiClearFIFO(SPI_TypeDef* SPIx);
ErrCode_t HalSpiMasterTransfer(SPI_TypeDef* SPIx, uint8_t* txBuf, uint8_t* rxBuf, uint16_t len);
ErrCode_t HalSpiGetTransferComplete(SPI_TypeDef* SPIx);
ErrCode_t HalSpiSlaveTransferCmd(SPI_TypeDef* SPIx, FunctionalState_t newState);
ErrCode_t HalSpiSlaveTxPrepare(SPI_TypeDef* SPIx, uint8_t* txBuf, uint16_t len);
ErrCode_t HalSpiInit(SPI_TypeDef* SPIx, SpiCfg_t *cfg);
ErrCode_t HalSpiDeInit(SPI_TypeDef* SPIx);
ErrCode_t HalSpiRegister(SPI_TypeDef* SPIx, pfnSpiHdlCB_t cb);
ErrCode_t HalSpiUnRegister(SPI_TypeDef* SPIx);

#endif
