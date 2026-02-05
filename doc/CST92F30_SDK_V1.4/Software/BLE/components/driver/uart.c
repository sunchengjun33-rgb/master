#include "cst92f30.h"
#include "app_config.h"
#include "gpio.h"
#include "pwrmgr.h"
#include "log.h"
#include "uart.h"

typedef struct {
	uint8_t   txBusy;
	uint16_t  txBufOffset;
	uint16_t  txBufSize;
	uint8_t*  txBuf;
}UartTxBufCtl_t;

typedef struct {
	bool    	enable;
	UartCfg_t	cfg;
	UartTxBufCtl_t txBufCtl;
}UartCtl_t;

static UartCtl_t uartCtl;

/**
* @fn static void HalUartHwInit(void)
* @brief the uart hardware initilization
* @param[in] none
* @return none.
*/
static void HalUartHwInit(void)
{
    UartCfg_t *pcfg = &(uartCtl.cfg);
    uint32_t pclk = HalGetPclkValue();
    uint32_t dll;
	ErrCode_t state;
	
	HalRccPeriphClockCmd(MOD_UART, ENABLE);
	HalRccPeriphReset(MOD_UART);
	
	//init gpio
	state = HalGpioPinInit(pcfg->txPin, GPIO_MODE_FMUX, GPIO_PUPD_UP);
	if(state == ERR_NONE) {
		HalGpioFmuxConfig(pcfg->txPin, UART_TX);
	}
	else {
		pcfg->txPin = GPIO_DUMMY;
	}
	state = HalGpioPinInit(pcfg->rxPin, GPIO_MODE_FMUX, GPIO_PUPD_UP);
	if(state == ERR_NONE) {
		HalGpioFmuxConfig(pcfg->rxPin, UART_RX);
	}
	else {
		pcfg->rxPin = GPIO_DUMMY;
	}
	
	UART->LCR = 0;
	
	dll = ((pclk>>4)+(pcfg->baudrate>>1))/pcfg->baudrate;
  
	UART->MCR=0x0;
	UART->LCR=0x80;
	UART->DLL=dll&0xFF;
    UART->DLH=(dll>>8)&0xFF;
	UART->LCR = 0x3;  //8bit, 1 stop no parity
	
	if(pcfg->useFIFO) {
		//enable tx FIFO mode(empty trigger), rx FIFO mode(1/2 trigger)
		UART->FCR= FCR_TX_FIFO_RESET|FCR_RX_FIFO_RESET|FCR_FIFO_ENABLE|UART_FIFO_RX_TRIGGER|UART_FIFO_TX_TRIGGER;
	}
	else {
		UART->FCR=0;
	}
	if(pcfg->rxPin != GPIO_DUMMY) {
		//enable Received Data Available Interrupt
		UART->IER = IER_ERBFI;
	}
  
	if(pcfg->txPin != GPIO_DUMMY) {
		if(pcfg->useFIFO) {
			UART->IER |= IER_PTIME;
		}
	}
  
	//enable uart irq
	NVIC_SetPriority((IRQn_Type)UART_IRQn, IRQ_PRIO_HAL);
	NVIC_EnableIRQ((IRQn_Type)UART_IRQn);
}

/**
* @fn void HalUartTxHandler(void)
* @brief uart TX interrupt handler funtion
* @param[in] none
* @return none.
*/
static void HalUartTxEmptyIRQHandler(void)
{
    UartTxBufCtl_t* pTxBufCtl = &uartCtl.txBufCtl;
    uint8_t* p_data;
    uint16_t len;
    if(!uartCtl.enable) {
        return;
    }
    if(!uartCtl.cfg.useFIFO) {
        return;
    }

    p_data = pTxBufCtl->txBuf;
    len = pTxBufCtl->txBufSize - pTxBufCtl->txBufOffset;
    len = len > UART_FIFO_SIZE ? UART_FIFO_SIZE : len;
    if(len == 0){
		UART->IER &= ~(IER_ETBEI);
        pTxBufCtl->txBusy = 0;
        pTxBufCtl->txBufOffset = 0;
        pTxBufCtl->txBufSize = 0;
        if(uartCtl.cfg.evtHdlCB){
            UartEvt_t evt = {
                .type = UART_EVT_TYPE_TX_COMPLETED,
                .data = NULL,
                .len = 0,
            };
            uartCtl.cfg.evtHdlCB(&evt);
        }
        //when uart tx completed, release sleeping lock
        HalPwrmgrUnlock(MOD_UART);
        return;
    }

    while(len--){
        REG_UART_THR = p_data[pTxBufCtl->txBufOffset++];
    }
}
/**
* @fn void HalUartRxHandler(UartEvtType_t flag)
* @brief uart RX interrupt handler funtion
* @param[in] flag: event type, it's UART_EVT_TYPE_RX_DATA or UART_EVT_TYPE_RX_DATA_TO
* @return none.
*/
static void HalUartRxIRQHandler(UartEvtType_t flag)
{
    uint8_t i;
    uint8_t data[UART_FIFO_SIZE];
    uint8_t len;

    if(uartCtl.cfg.useFIFO) {
        len = REG_UART_RFL;
        for(i = 0; i< len; i++) {
            data[i] = (uint8_t)(REG_UART_RBR & 0xff);
        }
    }
    else {
        len = 1;
        REG_UART_LSR;  //clear interrupt
        data[0] = (uint8_t)(REG_UART_RBR & 0xff);
    }

    if(uartCtl.cfg.evtHdlCB){
        UartEvt_t evt;
        evt.type = flag;
        evt.data = data;
        evt.len = len;
        uartCtl.cfg.evtHdlCB(&evt);
    }
}

/**
* @fn ErrCode_t HalUartInit(UartCfg_t *config)
* @brief the uart Initialization
* @param[in] config:peripheral configuration
* @return error code.
*/
ErrCode_t HalUartInit(UartCfg_t *cfg)
{
    if (uartCtl.enable) {
        return ERR_BUSY;
    }
    if (cfg->txPin > P34 || cfg->rxPin > P34) {
        return ERR_INVALID_PARAM;
    }
    osal_memset(&uartCtl,0,sizeof(uartCtl));
	osal_memcpy(&uartCtl.cfg,cfg,sizeof(UartCfg_t));
	uartCtl.enable = TRUE;
	HalPwrmgrRegister(MOD_UART, NULL, HalUartHwInit);
	RegisterISR(UART_IRQn, HalUartIRQHandler);
	HalUartHwInit();
    return ERR_NONE;
}

/**
* @fn ErrCode_t HalUartRegister(pfnUartHdlCB_t cb)
* @brief the uart register receive callback
* @param[in] cb:receive callback
* @return error code.
*/
ErrCode_t HalUartRegister(pfnUartHdlCB_t cb)
{
    if (uartCtl.enable != TRUE) {
        return ERR_INVALID_PARAM;
    }
    uartCtl.cfg.evtHdlCB = cb;
	return ERR_NONE;
}

/**
* @fn ErrCode_t HalUartUnRegister(void)
* @brief the uart unregister receive callback
* @param[in] None
* @return error code.
*/
ErrCode_t HalUartUnRegister(void)
{
    if (uartCtl.enable != TRUE) {
        return ERR_INVALID_PARAM;
    }
    uartCtl.cfg.evtHdlCB = NULL;
    return ERR_NONE;
}

/**
* @fn void HalUartIRQHandler(void)
* @brief uart interrupt handler funtion
* @param[in] none
* @return none.
*/
void __attribute__((used)) HalUartIRQHandler(void)
{
    uint8_t IRQ_ID = GetIRQ_ID();
    switch(IRQ_ID)
    {
        case TIMEOUT_IRQ:
            HalUartRxIRQHandler(UART_EVT_TYPE_RX_DATA_TO);
            break;
        case RDA_IRQ:
            HalUartRxIRQHandler(UART_EVT_TYPE_RX_DATA);
            break;
        case THR_EMPTY:
            HalUartTxEmptyIRQHandler();
            break;
        case RLS_IRQ:
            break;
        case BUSY_IRQ:
            VOID REG_UART_USR;
            break;
        default :
            break;
    }
}

/**
* @fn void HalUartSendByte(uint8_t data)
* @brief send one byte
* @param[in] data:send data
* @return error code.
*/
void HalUartSendByte(uint8_t data)
{
    REG_UART_THR = data;
}

/**
* @fn ErrCode_t HalUartSendBuf(uint8_t *buf, uint16_t len)
* @brief send buffer data
* @param[in] *buf:send data buffer
* @param[in] len:data length
* @return error code.
*/
ErrCode_t HalUartSendBuf(uint8_t *buf, uint16_t len)
{
    UartTxBufCtl_t * pTxBufCtl = &uartCtl.txBufCtl;
	volatile int timeout=0;     
    if(len == 0 || buf == NULL) {
        return ERR_INVALID_PARAM;
    }
	if(uartCtl.cfg.useTxBuf == FALSE) {		//use polling method to send data
		HAL_WAIT_CONDITION_TIMEOUT(!(UART->USR & USR_BUSY), 100000);
		while(len--) {  
			HAL_WAIT_CONDITION_TIMEOUT((UART->LSR & LSR_THRE), 100000);

			UART->THR = *buf++;
			timeout=0;
		}
		//wait shift register empty
		HAL_WAIT_CONDITION_TIMEOUT((UART->LSR & LSR_TEMT), 100000);
		return ERR_NONE;
	}
	else {	//use buffer and IRQ method to send data
		pTxBufCtl = &uartCtl.txBufCtl;
		if(pTxBufCtl->txBusy) {
			return ERR_BUSY;
		}
		pTxBufCtl->txBuf = buf;
		pTxBufCtl->txBufOffset = 0;
		pTxBufCtl->txBufSize = len;
		pTxBufCtl->txBusy = 1;
		
		len = pTxBufCtl->txBufSize - pTxBufCtl->txBufOffset;
		len = len > UART_FIFO_SIZE ? UART_FIFO_SIZE : len;

		UART->IER &= ~(IER_ETBEI);
  
		while(len--) {
			UART->THR = pTxBufCtl->txBuf[pTxBufCtl->txBufOffset++];
		}

		UART->IER |= IER_ETBEI;

		HalPwrmgrLock(MOD_UART);
  
		return ERR_NONE;
	}
}
/**
* @fn ErrCode_t HalUartGetTxReady(void)
* @brief Get UART transmit ready status
* @param[in] none
* @return error code, when it's ready for transmit, return ERR_NONE, otherwise return ERR_BUSY
*/
ErrCode_t HalUartGetTxReady(void)
{
	if(uartCtl.cfg.useTxBuf && uartCtl.txBufCtl.txBusy) {	//use buffer and IRQ method to send data, and tx is busy
		return ERR_BUSY;
	}
	return ERR_NONE;
}
