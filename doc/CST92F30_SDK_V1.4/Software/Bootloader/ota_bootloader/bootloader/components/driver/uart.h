#ifndef __UART_H
#define __UART_H

#include "types.h"
#include "cst92f30.h"
#include "gpio.h"

/*******************************UART REGISTER********************************************************/
/*REGISTER ADDRESS */
#define ADDR_UART_RBR                           0x40004000               //Receive Buffer Register
#define ADDR_UART_THR                           0x40004000               //Transmit Holding Register
#define ADDR_UART_DLL                           0x40004000               //Divisor Latch (Low)
#define ADDR_UART_DLH                           0x40004004               //Divisor Latch (High)
#define ADDR_UART_IER                           0x40004004               //Interrupt Enable Register
#define ADDR_UART_IIR                           0x40004008               //Interrupt Identification Register
#define ADDR_UART_FCR                           0x40004008               //FIFO Control Register
#define ADDR_UART_LCR                           0x4000400C               //Line Control Register
#define ADDR_UART_MCR                           0x40004010               //Modem Control Register
#define ADDR_UART_LSR                           0x40004014               //Line Status Register
#define ADDR_UART_MSR                           0x40004018               //Modem Status Register
#define ADDR_UART_SCR                           0x4000401C               //Scratchpad Register
#define ADDR_UART_LPDLL                         0x40004020               //Low Power Divisor Latch (Low) Register
#define ADDR_UART_LPDLH                         0x40004024               //Low Power Divisor Latch (High) Register

#define ADDR_UART_SRBR                          0x40004030               //Shadow Receive Buffer Register
#define ADDR_UART_STHR                          0x40004030               //Shadow Transmit Holding Register

#define ADDR_UART_FAR                           0x40004070               //FIFO Access Register
#define ADDR_UART_TFR                           0x40004074               //Transmit FIFO Read
#define ADDR_UART_RFW                           0x40004078               //Receive FIFO Write
#define ADDR_UART_USR                           0x4000407C               //UART Status Register
#define ADDR_UART_TFL                           0x40004080               //Transmit FIFO Level
#define ADDR_UART_RFL                           0x40004084               //Receive FIFO Level
#define ADDR_UART_SRR                           0x40004088               //Software Reset Register
#define ADDR_UART_SRTS                          0x4000408C               //Shadow Request to Send
#define ADDR_UART_SBCR                          0x40004090               //Shadow Break Control Register
#define ADDR_UART_SDMAM                         0x40004094               //Shadow DMA Mode
#define ADDR_UART_SFE                           0x40004098               //Shadow FIFO Enable
#define ADDR_UART_SRT                           0x4000409C               //Shadow RCVR Trigger
#define ADDR_UART_STET                          0x400040A0               //Shadow TX Empty Trigger
#define ADDR_UART_HTX                           0x400040A4               //Halt TX
#define ADDR_UART_DMASA                         0x400040A8               //DMA Software Acknowledge

#define ADDR_UART_CPR                           0x400040F4               //Component Parameter Register
#define ADDR_UART_UCV                           0x400040F8               //UART Component Version
#define ADDR_UART_CTR                           0x400040FC               //Component Type Register

/* REGISTER */
#define REG_UART_RBR                       (*((volatile unsigned int *)(ADDR_UART_RBR          )))               //Receive Buffer Register
#define REG_UART_THR                       (*((volatile unsigned int *)(ADDR_UART_THR          )))               //Transmit Holding Register
#define REG_UART_DLL                       (*((volatile unsigned int *)(ADDR_UART_DLL          )))               //Divisor Latch (Low)
#define REG_UART_DLH                       (*((volatile unsigned int *)(ADDR_UART_DLH          )))               //Divisor Latch (High)
#define REG_UART_IER                       (*((volatile unsigned int *)(ADDR_UART_IER          )))               //Interrupt Enable Register
#define REG_UART_IIR                       (*((volatile unsigned int *)(ADDR_UART_IIR          )))               //Interrupt Identification Register
#define REG_UART_FCR                       (*((volatile unsigned int *)(ADDR_UART_FCR          )))               //FIFO Control Register
#define REG_UART_LCR                       (*((volatile unsigned int *)(ADDR_UART_LCR          )))               //Line Control Register
#define REG_UART_MCR                       (*((volatile unsigned int *)(ADDR_UART_MCR          )))               //Modem Control Register
#define REG_UART_LSR                       (*((volatile unsigned int *)(ADDR_UART_LSR          )))               //Line Status Register
#define REG_UART_MSR                       (*((volatile unsigned int *)(ADDR_UART_MSR          )))               //Modem Status Register
#define REG_UART_SCR                       (*((volatile unsigned int *)(ADDR_UART_SCR          )))               //Scratchpad Register
#define REG_UART_LPDLL                     (*((volatile unsigned int *)(ADDR_UART_LPDLL        )))               //Low Power Divisor Latch (Low) Register
#define REG_UART_LPDLH                     (*((volatile unsigned int *)(ADDR_UART_LPDLH        )))               //Low Power Divisor Latch (High) Register
#define REG_UART_SRBR                      (*((volatile unsigned int *)(ADDR_UART_SRBR         )))               //Shadow Receive Buffer Register
#define REG_UART_STHR                      (*((volatile unsigned int *)(ADDR_UART_STHR         )))               //Shadow Transmit Holding Register
#define REG_UART_FAR                       (*((volatile unsigned int *)(ADDR_UART_FAR          )))               //FIFO Access Register
#define REG_UART_TFR                       (*((volatile unsigned int *)(ADDR_UART_TFR          )))               //Transmit FIFO Read
#define REG_UART_RFW                       (*((volatile unsigned int *)(ADDR_UART_RFW          )))               //Receive FIFO Write
#define REG_UART_USR                       (*((volatile unsigned int *)(ADDR_UART_USR          )))               //UART Status Register
#define REG_UART_TFL                       (*((volatile unsigned int *)(ADDR_UART_TFL          )))               //Transmit FIFO Level
#define REG_UART_RFL                       (*((volatile unsigned int *)(ADDR_UART_RFL          )))               //Receive FIFO Level
#define REG_UART_SRR                       (*((volatile unsigned int *)(ADDR_UART_SRR          )))               //Software Reset Register
#define REG_UART_SRTS                      (*((volatile unsigned int *)(ADDR_UART_SRTS         )))               //Shadow Request to Send
#define REG_UART_SBCR                      (*((volatile unsigned int *)(ADDR_UART_SBCR         )))               //Shadow Break Control Register
#define REG_UART_SDMAM                     (*((volatile unsigned int *)(ADDR_UART_SDMAM        )))               //Shadow DMA Mode
#define REG_UART_SFE                       (*((volatile unsigned int *)(ADDR_UART_SFE          )))               //Shadow FIFO Enable
#define REG_UART_SRT                       (*((volatile unsigned int *)(ADDR_UART_SRT          )))               //Shadow RCVR Trigger
#define REG_UART_STET                      (*((volatile unsigned int *)(ADDR_UART_STET         )))               //Shadow TX Empty Trigger
#define REG_UART_HTX                       (*((volatile unsigned int *)(ADDR_UART_HTX          )))               //Halt TX
#define REG_UART_DMASA                     (*((volatile unsigned int *)(ADDR_UART_DMASA        )))               //DMA Software Acknowledge
#define REG_UART_CPR                       (*((volatile unsigned int *)(ADDR_UART_CPR          )))               //Component Parameter Register
#define REG_UART_UCV                       (*((volatile unsigned int *)(ADDR_UART_UCV          )))               //UART Component Version
#define REG_UART_CTR                       (*((volatile unsigned int *)(ADDR_UART_CTR          )))               //Component Type Register
/*
 * DEFINES
 ****************************************************************************************
 */
#define MAX_UART_BUF_SIZE     364
#define MAX_UART_BUF_ID      (MAX_UART_BUF_SIZE-1)
#define MAX_UART_RX_SIZE_2_NOTIFY_APP   (64)

#define UART_IRQ_ENABLE()       *(volatile unsigned int *) 0xe000e100 |= BIT(11)
#define UART_IRQ_DISABLE()      *(volatile unsigned int *) 0xe000e100 &= ~BIT(11)
#define IS_RBR_DATA_READY()     (REG_UART_LSR & 0x01)
#define IS_THR_DATA_EMPTY()     (REG_UART_LSR & 0x20)
#define IS_TX_DATA_EMPTY()      (REG_UART_LSR & 0x40)
#define IS_UART_BUSY()          (REG_UART_USR  & 0x01)
#define GetIRQ_ID()             (REG_UART_IIR  & 0x0f)
#define TX_NOT_DONE()          	!(REG_UART_LSR & 0x40)

#define UART_FIFO_SIZE    	16		//hardware FIFO depth

#define TX_FIFO_MODE    1
#define RX_FIFO_MODE    2
#define TX_RX_FIFO_MODE 3

#define FIFO_MODE TX_RX_FIFO_MODE  //0

#define FCR_RX_TRIGGER_00 0x00
#define FCR_RX_TRIGGER_01 0x40
#define FCR_RX_TRIGGER_10 0x80
#define FCR_RX_TRIGGER_11 0xc0
#define FCR_TX_TRIGGER_00 0x00
#define FCR_TX_TRIGGER_01 0x10
#define FCR_TX_TRIGGER_10 0x20
#define FCR_TX_TRIGGER_11 0x30
#define FCR_TX_FIFO_RESET 0x04
#define FCR_RX_FIFO_RESET 0x02
#define FCR_FIFO_ENABLE   0x01


#define IER_PTIME   0x80
#define IER_EDSSI   0x08
#define IER_ELSI    0x04
#define IER_ETBEI   0x02
#define IER_ERBFI   0x01

/*LSR 0x14*/
#define LSR_RFE		0x80
#define LSR_TEMT	0x40
#define LSR_THRE	0x20
#define LSR_BI		0x10
#define LSR_FE		0x08
#define LSR_PE		0x04
#define LSR_OE		0x02
#define LSR_DR		0x01

/*USR 0x7c*/
#define USR_RFF   0x10
#define USR_RFNE  0x08
#define USR_TFE   0x04
#define USR_TFNF  0x02
#define USR_BUSY  0x01

#define UART_FIFO_RX_TRIGGER	FCR_RX_TRIGGER_10//FCR_RX_TRIGGER_10//FCR_RX_TRIGGER_11
#define UART_FIFO_TX_TRIGGER	FCR_TX_TRIGGER_00//FCR_TX_TRIGGER_00//FCR_TX_TRIGGER_01


/*
 * ENUMERATION DEFINITIONS
 *****************************************************************************************
 */
typedef enum {
	NONE_IRQ            = 0,    //!< modem status
	NO_IRQ_PENDING_IRQ  = 1,    //!< no interrupt pending
	THR_EMPTY           = 2,    //!< THR empty
	RDA_IRQ             = 4,    //!< received data available
	RLS_IRQ             = 6,    //!< receiver line status
	BUSY_IRQ            = 7,    //!< busy detect
	TIMEOUT_IRQ         = 12,   //!< character timeout
} UartIrqID_t;

typedef enum {
    UART_EVT_TYPE_RX_DATA       = 1,    //!< case rx data
    UART_EVT_TYPE_RX_DATA_TO    = 2,    //!< case rx data of uart RX timeout
    UART_EVT_TYPE_TX_COMPLETED  = 3,    //!< case tx completed
} UartEvtType_t;

/*
 * TYPE DEFINITIONS
 ****************************************************************************************
 */
typedef struct {
    uint8_t   type;		//!< event type, reference UartEvtType_t
    uint8_t*  data;		//!< data buffer pointer
    uint8_t   len;		//!< data length
}UartEvt_t;

typedef void (*pfnUartHdlCB_t)(UartEvt_t *Evt);

typedef struct {
	GpioPin_t txPin;			//!< tx pin
	GpioPin_t rxPin;			//!< rx pin
	uint32_t  baudrate;			//!< baud rate, the maximum baud is 115200 for 16MHz and 256000 for 48MHz
	bool      useFIFO;			//!< use hardware FIFO, the depth is 16 bytes.
	bool      useTxBuf;			//!< use tx buffer when tx data. when enable, it will use IRQ method to send data
	bool      parity;			//!< parity
    pfnUartHdlCB_t evtHdlCB;	//!< event callback handler
} UartCfg_t;
  
void __attribute__((used)) HalUartIRQHandler(void);
ErrCode_t HalUartInit(UartCfg_t *cfg);
ErrCode_t HalUartRegister(pfnUartHdlCB_t cb);
ErrCode_t HalUartUnRegister(void);
void HalUartSendByte(uint8_t data);
ErrCode_t HalUartSendBuf(uint8_t *buf, uint16_t len);
ErrCode_t HalUartGetTxReady(void);

#endif
