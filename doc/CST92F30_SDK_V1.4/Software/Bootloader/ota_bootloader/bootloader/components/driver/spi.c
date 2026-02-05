#include "cst92f30.h"
#include "app_config.h"
#include "gpio.h"
#include "pwrmgr.h"
#include "log.h"
#include "spi.h"

/**
* @struct SpiBufCtl_t
* @brief spi buffer information
*/
typedef struct {
	uint16_t  bufOffset;
	uint16_t  bufSize;
	uint8_t*  buf;
}SpiBufCtl_t;

/**
* @struct SpiCtl_t
* @brief spi control information
*/
typedef struct {
	bool    	enable;
	SpiCfg_t	cfg;
	uint8_t   	busy;
	SpiBufCtl_t txBufCtl;
	SpiBufCtl_t rxBufCtl;	//It's valid when role is master
}SpiCtl_t;

static SpiCtl_t spiCtl[2];

/**
* @fn static void HalSpixMasterIRQHandler(SPI_TypeDef* SPIx)
* @brief SPIx interrupt handler when the role is master
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @return NONE.
*/
static void HalSpixMasterIRQHandler(SPI_TypeDef* SPIx)
{
	uint8_t index, len, i;
	uint32_t status = SPIx->ISR;
	index = (SPIx == SPI0) ? 0 : 1;
	if(status & SPI_TX_FIFO_EMPTY) {	//transmit fifo is empty
		if(spiCtl[index].cfg.spiSoftCS) {
			if(spiCtl[index].txBufCtl.bufOffset < spiCtl[index].txBufCtl.bufSize) {
				SPIx->TXFTLR = 3;
				//send data
				if(spiCtl[index].txBufCtl.buf == NULL) {
					SPI_DATA = 0x00;
					SPI_DATA = 0x00;
					SPI_DATA = 0x00;
					SPI_DATA = 0x00;
				}
				else {
					SPI_DATA = *(spiCtl[index].txBufCtl.buf+spiCtl[index].txBufCtl.bufOffset);
					SPI_DATA = *(spiCtl[index].txBufCtl.buf+spiCtl[index].txBufCtl.bufOffset+1);
					SPI_DATA = *(spiCtl[index].txBufCtl.buf+spiCtl[index].txBufCtl.bufOffset+2);
					SPI_DATA = *(spiCtl[index].txBufCtl.buf+spiCtl[index].txBufCtl.bufOffset+3);
				}
				spiCtl[index].txBufCtl.bufOffset += 4;
			}
			else {
				SPIx->IMR &= ~BIT(0);
			}
		}
	}
	if(status & SPI_RX_FIFO_FULL) {		//receive fifo is full
		
		if(spiCtl[index].cfg.spiSoftCS) {	//software cs
			len = SPIx->RXFTLR + 1;
			SPIx->RXFTLR = 3;
			if(spiCtl[index].rxBufCtl.buf) {
				for(i=0;i<len;i++) {
					*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset+i) = (SPI_DATA & 0xff);
				}
			}
			else {
				for(i=0;i<len;i++) {
					VOID (SPI_DATA & 0xff);
				}
			}
			/*if(SPIx->RXFTLR==0)
			{
				*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset) = (SPI_DATA & 0xff);
			}
			else if(SPIx->RXFTLR==1)
			{
				*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset) = (SPI_DATA & 0xff);
				*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset+1) = (SPI_DATA & 0xff);
			}
			else if(SPIx->RXFTLR==2)
			{
				*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset) = (SPI_DATA & 0xff);
				*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset+1) = (SPI_DATA & 0xff);
				*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset+2) = (SPI_DATA & 0xff);
			}
			else
			{
				*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset) = (SPI_DATA & 0xff);
				*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset+1) = (SPI_DATA & 0xff);
				*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset+2) = (SPI_DATA & 0xff);
				*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset+3) = (SPI_DATA & 0xff);
			}*/
			
			spiCtl[index].rxBufCtl.bufOffset += len;
		}
		else {	//hardware cs
			len = SPIx->RXFTLR + 1;
			if(spiCtl[index].rxBufCtl.buf) {
				for(i=0;i<len;i++) {
					*(spiCtl[index].rxBufCtl.buf+spiCtl[index].rxBufCtl.bufOffset+i) = (SPI_DATA & 0xff);
				}
			}
			else {
				for(i=0;i<len;i++) {
					VOID (SPI_DATA & 0xff);
				}
			}
			spiCtl[index].rxBufCtl.bufOffset += len;
			if(spiCtl[index].rxBufCtl.bufOffset < spiCtl[index].rxBufCtl.bufSize) {
				len = spiCtl[index].rxBufCtl.bufSize - spiCtl[index].rxBufCtl.bufOffset;
				if(len > 8) {
					len = 8;
					SPIx->RXFTLR = 7;
				}
				else {
					SPIx->RXFTLR = len - 1;
				}
				//send data 
				if(spiCtl[index].txBufCtl.buf == NULL) {
					for(i=0;i<len;i++) {
						SPI_DATA = 0x00;
					}
				}
				else {
					for(i=0;i<len;i++) {
						SPI_DATA = *(spiCtl[index].txBufCtl.buf+spiCtl[index].txBufCtl.bufOffset+i);
					}
				}
				spiCtl[index].txBufCtl.bufOffset += len;
			}
		}
		if(spiCtl[index].rxBufCtl.bufOffset >=  spiCtl[index].rxBufCtl.bufSize) {
			SPIx->IMR &= ~BIT(4);
			//CS goto high
			if(spiCtl[index].cfg.spiSoftCS) {
				HalGpioSet(spiCtl[index].cfg.spiCs, Bit_SET);
			}
			SPIx->SSIEN = 0;	//disable SPI
			spiCtl[index].busy = FALSE;
			HalPwrmgrUnlock((PeriphMod_t)(MOD_SPI0 + index));
			if(spiCtl[index].cfg.evtHdlCB) {
				SpiEvt_t evt;
				evt.type = SPI_EVT_TYPE_MASTER_TRX_COMPLETED;
				evt.data = NULL;
				evt.len = 0;
				spiCtl[index].cfg.evtHdlCB(&evt);
			}
		}
	}
}

/**
* @fn static void HalSpixSlaveIRQHandler(SPI_TypeDef* SPIx)
* @brief SPIx interrupt handler when the role is slave
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @return NONE.
*/
static void HalSpixSlaveIRQHandler(SPI_TypeDef* SPIx)
{
	uint8_t index, len, i;
	uint8_t data[SPI_FIFO_SIZE];
	uint32_t status = SPIx->ISR;
	index = (SPIx == SPI0) ? 0 : 1;
	if(status & SPI_TX_FIFO_EMPTY) {	//transmit fifo is empty
		//send data
		if(spiCtl[index].txBufCtl.bufOffset < spiCtl[index].txBufCtl.bufSize && spiCtl[index].txBufCtl.buf != NULL) {
			len = spiCtl[index].txBufCtl.bufSize - spiCtl[index].txBufCtl.bufOffset;
			if(len > SPI_FIFO_SIZE - SPIx->TXFLR) {
				len = SPI_FIFO_SIZE - SPIx->TXFLR;
			}
			for(i=0;i<len;i++) {
				SPI_DATA = *(spiCtl[index].txBufCtl.buf + spiCtl[index].txBufCtl.bufOffset +i);
			}
			spiCtl[index].txBufCtl.bufOffset += len;
			if(spiCtl[index].txBufCtl.bufSize <= spiCtl[index].txBufCtl.bufOffset) {
				spiCtl[index].busy = FALSE;
				SPIx->IMR &= ~BIT(0);
			}
		}
		else {
			SPI_DATA = 0x00;
			spiCtl[index].busy = FALSE;
			SPIx->IMR &= ~BIT(0);			
		}
	}
	if(status & SPI_RX_FIFO_FULL) {		//receive fifo is full
		len = SPIx->RXFTLR + 1;
		for(i=0;i<len;i++) {
			data[i]=(SPI_DATA & 0xff);
		}
		if(spiCtl[index].cfg.evtHdlCB) {
			SpiEvt_t evt;
			evt.type = SPI_EVT_TYPE_SLAVE_RX_DATA;
			evt.data = data;
			evt.len = len;
			spiCtl[index].cfg.evtHdlCB(&evt);
		}
	}
}

/**
* @fn void __attribute__((used)) HalSpi0IRQHandler(void)
* @brief SPI0 interrupt handler
* @param NONE.
* @return NONE.
*/
void __attribute__((used)) HalSpi0IRQHandler(void)
{
	if(spiCtl[0].cfg.spiRole == SPI_ROLE_MASTER) {
		HalSpixMasterIRQHandler(SPI0);
	}
	else {
		HalSpixSlaveIRQHandler(SPI0);
	}
}

/**
* @fn void __attribute__((used)) HalSpi1IRQHandler(void)
* @brief SPI1 interrupt handler
* @param NONE.
* @return NONE.
*/
void __attribute__((used)) HalSpi1IRQHandler(void)
{
	if(spiCtl[1].cfg.spiRole == SPI_ROLE_MASTER) {
		HalSpixMasterIRQHandler(SPI1);
	}
	else {
		HalSpixSlaveIRQHandler(SPI1);
	}
}

/**
* @fn static ErrCode_t HalSpiConfigMaster(SPI_TypeDef* SPIx, SpiCfg_t *cfg)
* @brief Config spi as master. It consists of frequency, data width, SPI mode, FIFO threshold level and so on. 
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @param cfg: 	 spi config.
* @return error code.
*/
static ErrCode_t HalSpiConfigMaster(SPI_TypeDef* SPIx, SpiCfg_t *cfg)
{
	uint16_t baudTemp = 0;
	uint8_t index;
	uint32_t pclk;
	
	index = (SPIx == SPI0) ? 0 : 1;
	pclk = HalGetPclkValue();

	baudTemp = (pclk + ((cfg->spiFrequency) >> 1)) / (cfg->spiFrequency);
	if (baudTemp < 2)
	{
		baudTemp = 2;
	}
	else if (baudTemp > 65534)
	{
		baudTemp = 65534;
	}
	SPIx->SSIEN = 0;	//disable SPI
	SPI_MASTER_SELECT(index);
	SPIx->CR0 = ((SPIx->CR0 & 0xfffffc30) | ((unsigned int)(cfg->spiDataWidth)) | ((unsigned int)(cfg->spiMode) << 6) | ((unsigned int)SPI_TRXD << 8));
	SPIx->BAUDR = baudTemp;
	SPIx->IMR = 0;
	SPIx->SER = 1;
	return ERR_NONE;
}

/**
* @fn static ErrCode_t HalSpiConfigSlave(SPI_TypeDef* SPIx, SpiCfg_t *cfg)
* @brief Config spi as slave. It consists of data width, SPI mode, FIFO threshold level and so on. 
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @param cfg: 	 spi config.
* @return error code.
*/
static ErrCode_t HalSpiConfigSlave(SPI_TypeDef* SPIx, SpiCfg_t *cfg)
{
	uint8_t index;
	
	index = (SPIx == SPI0) ? 0 : 1;
	SPIx->SSIEN = 0;	//disable SPI
	SPI_SLAVE_SELECT(index);
	SPIx->CR0 = ((SPIx->CR0 & 0xfffffc30) | ((unsigned int)(cfg->spiDataWidth)) | ((unsigned int)(cfg->spiMode) << 6) | ((unsigned int)SPI_TRXD << 8)) ;
	SPIx->TXFTLR = 0;
	SPIx->RXFTLR = 0;
	
	//enable SPI interrupt
	SPIx->IMR = 0x11;
	HAL_ENTER_CRITICAL_SECTION();
	NVIC_SetPriority((IRQn_Type)(SPI0_IRQn + index), IRQ_PRIO_HAL);
	NVIC_EnableIRQ((IRQn_Type)(SPI0_IRQn + index));
	HAL_EXIT_CRITICAL_SECTION();
	return ERR_NONE;
}

/**
* @fn static void HalSpiHwInit(SPI_TypeDef* SPIx)
* @brief Initialize SPI hardware, It consists of GPIO initialization and SPI peripheral initialization
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @return error code.
*/
static void HalSpiHwInit(SPI_TypeDef* SPIx)
{
	uint8_t index;
	SpiCfg_t *pcfg;
	
	index = (SPIx == SPI0) ? 0 : 1;
	pcfg = &(spiCtl[index].cfg);
	
	if (spiCtl[index].enable != TRUE) {
        return;
    }
	
	HalRccPeriphClockCmd((PeriphMod_t)(MOD_SPI0 + index),ENABLE);
	//init GPIO
	if(pcfg->spiRole == SPI_ROLE_MASTER && spiCtl[index].cfg.spiSoftCS) {
		HalGpioPinInit(pcfg->spiCs, GPIO_MODE_OUT, GPIO_PUPD_UP);
		HalGpioSet(spiCtl[index].cfg.spiCs, Bit_SET);
	}
	else {
		HalGpioPinInit(pcfg->spiCs,GPIO_MODE_FMUX,GPIO_PUPD_UP);
	}
	HalGpioPinInit(pcfg->spiSck,GPIO_MODE_FMUX,GPIO_PUPD_UP);
	HalGpioPinInit(pcfg->spiMiso,GPIO_MODE_FMUX,GPIO_PUPD_UP);
	HalGpioPinInit(pcfg->spiMosi,GPIO_MODE_FMUX,GPIO_PUPD_UP);
	if (index == 0) {
		HalGpioFmuxConfig(pcfg->spiSck, SPI_0_SCK);
		if(pcfg->spiRole == SPI_ROLE_SLAVE || (!spiCtl[index].cfg.spiSoftCS)) {
			HalGpioFmuxConfig(pcfg->spiCs, SPI_0_SSN);
		}
		if (pcfg->spiRole == SPI_ROLE_MASTER) {
			HalGpioFmuxConfig(pcfg->spiMosi, SPI_0_TX);
			HalGpioFmuxConfig(pcfg->spiMiso, SPI_0_RX);
		}
		else {
			HalGpioFmuxConfig(pcfg->spiMiso, SPI_0_TX);
			HalGpioFmuxConfig(pcfg->spiMosi, SPI_0_RX);
		}
	}
	else {
		HalGpioFmuxConfig(pcfg->spiSck, SPI_1_SCK);
		if(pcfg->spiRole == SPI_ROLE_SLAVE || (!spiCtl[index].cfg.spiSoftCS)) {
			HalGpioFmuxConfig(pcfg->spiCs, SPI_1_SSN);
		}
		if (pcfg->spiRole == SPI_ROLE_MASTER) {
			HalGpioFmuxConfig(pcfg->spiMosi, SPI_1_TX);
			HalGpioFmuxConfig(pcfg->spiMiso, SPI_1_RX);
		}
		else {
			HalGpioFmuxConfig(pcfg->spiMiso, SPI_1_TX);
			HalGpioFmuxConfig(pcfg->spiMosi, SPI_1_RX);
		}
	}
	//init spi peripheral
	if(pcfg->spiRole == SPI_ROLE_SLAVE) {
		HalSpiConfigSlave(SPIx, pcfg);
	}
	else {
		HalSpiConfigMaster(SPIx, pcfg);
	}
}

/**
* @fn static void HalSpi0WakeupCallback(void)
* @brief SPI0 callback function when wakeup from sleep 
* @param NONE
* @return NONE
*/
static void HalSpi0WakeupCallback(void)
{
	HalSpiHwInit(SPI0);
}

/**
* @fn static void HalSpi1WakeupCallback(void)
* @brief SPI1 callback function when wakeup from sleep 
* @param NONE
* @return NONE
*/
static void HalSpi1WakeupCallback(void)
{
	HalSpiHwInit(SPI1);
}

/**
* @fn ErrCode_t HalSpiRxFIFOThresholdConfig(SPI_TypeDef* SPIx, uint8_t rxFIFOThreshold)
* @brief Config rx Fifo threshold level, don't use it when the role is master. When the number of receive FIFO entries is greater than or equal
         to rxFIFOThreshold + 1, the receive FIFO full interrupt is triggered
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @param rxFIFOThreshold: RX FIFO threshold level, the value is configurable in the range 0-(SPI_FIFO_SIZE-1)
* @return NONE
*/
ErrCode_t HalSpiRxFIFOThresholdConfig(SPI_TypeDef* SPIx, uint8_t rxFIFOThreshold)
{
	if(rxFIFOThreshold > 7) {
		return ERR_INVALID_PARAM;
	}
	SPIx->RXFTLR = rxFIFOThreshold;
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalSpiTxFIFOThresholdConfig(SPI_TypeDef* SPIx, uint8_t txFIFOThreshold)
* @brief Config tx Fifo threshold level, don't use it when the role is master. When the number of transmit FIFO entries is less than or equal 
	     to txFIFOThreshold, the transmit FIFO empty interrupt is triggered. 
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @param txFIFOThreshold: TX FIFO threshold level, the value is configurable in the range 0-(SPI_FIFO_SIZE-1)
* @return error code
*/
ErrCode_t HalSpiTxFIFOThresholdConfig(SPI_TypeDef* SPIx, uint8_t txFIFOThreshold)
{
	if(txFIFOThreshold > 7) {
		return ERR_INVALID_PARAM;
	}
	SPIx->TXFTLR = txFIFOThreshold;
	return ERR_NONE;
}

/**
* @fn void HalSpiClearFIFO(SPI_TypeDef* SPIx)
* @brief Clear the transmit and receive FIFO buffers. when SPI module is disabled(SSI_EN = 0), the FIFO will be cleared
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @return NONE
*/
void HalSpiClearFIFO(SPI_TypeDef* SPIx)
{
	//The transmit and receive FIFO buffers are cleared when the module is disabled(SSI_EN = 0) or when it is reset (presetn)
	SPIx->SSIEN = 0;	//disable SPI
	SPIx->SSIEN = 1;	//enable SPI
}

/**
* @fn ErrCode_t HalSpiMasterTransfer(SPI_TypeDef* SPIx, uint8_t* txBuf, uint8_t* rxBuf, uint16_t len)
* @brief Transmit and receive data when the role is master. The transfer is duplex.
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @param txBuf: transmit buffer
* @param rxBuf: receive buffer
* @param len: the total length in the transfer.
* @return error code
*/
ErrCode_t HalSpiMasterTransfer(SPI_TypeDef* SPIx, uint8_t* txBuf, uint8_t* rxBuf, uint16_t len)
{
	uint8_t index, i;
	uint16_t txLen;
	uint8_t* txPtr, *rxPtr;
	uint8_t dummy_buf[8] ={0,0,0,0,0,0,0,0};
	if(len == 0) {
		return ERR_INVALID_PARAM;
	}
	if(txBuf == NULL && rxBuf == NULL) {
		return ERR_INVALID_PARAM;
	}
	index = (SPIx == SPI0) ? 0 : 1;
	if(spiCtl[index].cfg.spiWorkMode == SPI_WORK_MODE_POLLING) {
		spiCtl[index].busy = TRUE;
		//disable SPI interrupt
		HAL_ENTER_CRITICAL_SECTION();
		NVIC_DisableIRQ((IRQn_Type)(SPI0_IRQn + index));
		HAL_EXIT_CRITICAL_SECTION();
		SPIx->IMR = 0x00;		

		//CS goto low
		if(spiCtl[index].cfg.spiSoftCS) {
			HalGpioSet(spiCtl[index].cfg.spiCs, Bit_RESET);
		}
		SPIx->SSIEN = 1;	//enable SPI
		while(SPI_IS_BUSY(SPIx));	//wait for idle
		while(len > 0) {
			//send data
			if(txBuf == NULL) {
				txPtr = dummy_buf;
			}
			else {
				txPtr = txBuf;
			}
			txLen = 8;
			if(txLen > len) {
				txLen = len;
			}
			for(i=0; i < txLen; i++) {
				SPI_DATA = *txPtr++;
			}
			if(txBuf != NULL) {
				txBuf += txLen;
			}
			while(SPI_IS_BUSY(SPIx));
			//receive data
			if(rxBuf == NULL) {
				rxPtr = dummy_buf;
			}
			else {
				rxPtr = rxBuf;
			}
			for(i=0;i<txLen;i++) {
				*(rxPtr++) = SPI_DATA;
			}
			if(rxBuf != NULL) {
				rxBuf += txLen;
			}
			len -= txLen;
		}
		//CS goto high
		if(spiCtl[index].cfg.spiSoftCS) {
			HalGpioSet(spiCtl[index].cfg.spiCs, Bit_SET);
		}
		SPIx->SSIEN = 0;	//disable SPI
		spiCtl[index].busy = FALSE;
	}
	else {	//SPI_WORK_MODE_INT
		if(spiCtl[index].busy) {
			return ERR_BUSY;
		}
		spiCtl[index].busy = TRUE;
		
		spiCtl[index].txBufCtl.buf = txBuf;
		spiCtl[index].txBufCtl.bufOffset = 0;
		spiCtl[index].txBufCtl.bufSize = len;
		
		spiCtl[index].rxBufCtl.buf = rxBuf;
		spiCtl[index].rxBufCtl.bufOffset = 0;
		spiCtl[index].rxBufCtl.bufSize = len;
		
		HalPwrmgrLock((PeriphMod_t)(MOD_SPI0 + index));
		//CS goto low
		if(spiCtl[index].cfg.spiSoftCS) {
			HalGpioSet(spiCtl[index].cfg.spiCs, Bit_RESET);
		}
		SPIx->SSIEN = 1;	//enable SPI
		while(SPI_IS_BUSY(SPIx));	//wait for idle
		
		//send data
		if(txBuf == NULL) {
			txPtr = dummy_buf;
		}
		else {
			txPtr = txBuf;
		}
		if(spiCtl[index].cfg.spiSoftCS) {
			txLen = (len&0x03);
			if(txLen == 0) {
				txLen = 4;
			}
			spiCtl[index].txBufCtl.bufOffset = txLen;
			SPIx->TXFTLR = txLen -1;
			SPIx->RXFTLR = txLen -1;
			for(i=0; i < txLen; i++) {
				SPI_DATA = *txPtr++;
			}
		}
		else {
			if(len < SPI_FIFO_SIZE) {
				txLen = len;
			}
			else {
				txLen = 8;
			}
			spiCtl[index].txBufCtl.bufOffset = txLen;
			SPIx->RXFTLR = txLen -1;
			for(i=0; i < txLen; i++) {
				SPI_DATA = *txPtr++;
			}
		}
		//enable SPI interrupt
		if(spiCtl[index].cfg.spiSoftCS) {
			SPIx->IMR = 0x11;		
		}
		else {
			SPIx->IMR = 0x10;		
		}
		HAL_ENTER_CRITICAL_SECTION();
		NVIC_EnableIRQ((IRQn_Type)(SPI0_IRQn + index));
		HAL_EXIT_CRITICAL_SECTION();
	}
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalSpiGetTransferComplete(SPI_TypeDef* SPIx)
* @brief Get the transfer complete state. when transfer is completed, it return ERR_NONE, otherwise it return ERR_BUSY. 
		 If role is master, it's consist of data transmit and receive. If role is slave, it's consist of data transmit
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @return error code
*/
ErrCode_t HalSpiGetTransferComplete(SPI_TypeDef* SPIx)
{
	uint8_t index;
	index = (SPIx == SPI0) ? 0 : 1;
	if(spiCtl[index].busy) {
		return ERR_BUSY;
	}
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalSpiSlaveTransferCmd(SPI_TypeDef* SPIx, FunctionalState_t newState)
* @brief Enable or disable SPI transfer when the role is slave
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @param newState: Indicate the new state. This parameter can be: ENABLE or DISABLE.
* @return error code
*/
ErrCode_t HalSpiSlaveTransferCmd(SPI_TypeDef* SPIx, FunctionalState_t newState)
{
	uint8_t index;
	index = (SPIx == SPI0) ? 0 : 1;
	if (newState == ENABLE) {
		SPIx->SSIEN = 1;	//enable SPI
		HalPwrmgrLock((PeriphMod_t)(MOD_SPI0 + index));
	}
	else {
		SPIx->SSIEN = 0;	//disable SPI
		HalPwrmgrUnlock((PeriphMod_t)(MOD_SPI0 + index));
	}
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalSpiSlaveTxPrepare(SPI_TypeDef* SPIx, uint8_t* txBuf, uint16_t len)
* @brief Prepare the transmit data when the role is slave. when transmit is started by master, the data will be transmit. 
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @param txBuf: transmit buffer
* @param len: the length of transmit buffer
* @return error code
*/
ErrCode_t HalSpiSlaveTxPrepare(SPI_TypeDef* SPIx, uint8_t* txBuf, uint16_t len)
{
	uint8_t index,i;
	index = (SPIx == SPI0) ? 0 : 1;
	spiCtl[index].busy = TRUE;
	HalSpiClearFIFO(SPIx);
	spiCtl[index].txBufCtl.buf = txBuf;
	spiCtl[index].txBufCtl.bufOffset = 0;
	spiCtl[index].txBufCtl.bufSize = len;
	if(SPI_RX_FIFO_IS_FULL(SPIx)) {
		SPI0->IMR |= BIT(0);
		return ERR_NONE;
	}
	if(len > SPI_FIFO_SIZE - SPIx->TXFLR) {
		len = SPI_FIFO_SIZE - SPIx->TXFLR;
	}
	else {
		spiCtl[index].busy = FALSE;
	}
	for(i=0;i<len;i++) {
		SPI_DATA = txBuf[i];
	}
	spiCtl[index].txBufCtl.bufOffset = len;	
    SPI0->IMR |= BIT(0);	
	return ERR_NONE;
}
/**
* @fn ErrCode_t HalSpiInit(SPI_TypeDef* SPIx, SpiCfg_t *cfg)
* @brief Initialize SPI 
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @param cfg: spi config.
* @return error code.
*/
ErrCode_t HalSpiInit(SPI_TypeDef* SPIx, SpiCfg_t *cfg)
{
	uint8_t index;
	index = (SPIx == SPI0) ? 0 : 1;
	if(spiCtl[index].enable) {
		return ERR_BUSY;
	}
	osal_memset(&spiCtl[index],0,sizeof(SpiCtl_t));
	osal_memcpy(&spiCtl[index].cfg,cfg,sizeof(SpiCfg_t));
	spiCtl[index].enable = TRUE;
	if(index == 0) {
		HalPwrmgrRegister(MOD_SPI0, NULL, HalSpi0WakeupCallback);
		RegisterISR(SPI0_IRQn, HalSpi0IRQHandler);
	}
	else {
		HalPwrmgrRegister(MOD_SPI1, NULL, HalSpi1WakeupCallback);
		RegisterISR(SPI1_IRQn, HalSpi1IRQHandler);
	}
	HalSpiHwInit(SPIx);
    return ERR_NONE;
}

/**
* @fn ErrCode_t HalSpiDeInit(SPI_TypeDef* SPIx)
* @brief Deinitializes SPI to their default reset values.
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @return error code.
*/
ErrCode_t HalSpiDeInit(SPI_TypeDef* SPIx)
{
	uint8_t index;
	
	index = (SPIx == SPI0) ? 0 : 1;
	if(!spiCtl[index].enable) {
		return ERR_NOT_FOUND;
	}
	spiCtl[index].enable = FALSE;
	//disable SPI interrupt
	HAL_ENTER_CRITICAL_SECTION();
	NVIC_DisableIRQ((IRQn_Type)(SPI0_IRQn + index));
	HAL_EXIT_CRITICAL_SECTION();
	SPIx->IMR = 0x00;
	
	HalRccPeriphClockCmd((PeriphMod_t)(MOD_SPI0 + index),DISABLE);
	HalRccPeriphReset((PeriphMod_t)(MOD_SPI0+index));	//deinit spi peripheral
	HalPwrmgrUnregister((PeriphMod_t)(MOD_SPI0+index));
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalSpiRegister(SPI_TypeDef* SPIx, pfnSpiHdlCB_t cb)
* @brief Register the callback function to the SPI event.
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @param cb: callback function pointer
* @return error code.
*/
ErrCode_t HalSpiRegister(SPI_TypeDef* SPIx, pfnSpiHdlCB_t cb)
{
	uint8_t index;
	index = (SPIx == SPI0) ? 0 : 1;
	if (spiCtl[index].enable != TRUE) {
        return ERR_INVALID_PARAM;
    }
    spiCtl[index].cfg.evtHdlCB = cb;
	return ERR_NONE;
}
/**
* @fn ErrCode_t HalSpiUnRegister(SPI_TypeDef* SPIx)
* @brief Unregister the callback function from the SPI event.
* @param SPIx: spi peripheral number: SPI0 or SPI1.
* @return error code.
*/
ErrCode_t HalSpiUnRegister(SPI_TypeDef* SPIx)
{
	uint8_t index;
	index = (SPIx == SPI0) ? 0 : 1;
	spiCtl[index].cfg.evtHdlCB = NULL;
	return ERR_NONE;
}
