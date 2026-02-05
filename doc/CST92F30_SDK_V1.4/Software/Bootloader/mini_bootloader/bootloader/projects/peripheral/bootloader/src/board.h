#ifndef __BOARD_H
#define __BOARD_H

#define ADDR_RCC_SW_RESET0              0x40000000                //SoftWare Reset0 Register
#define ADDR_RCC_SW_CLK0                0x40000008                //SoftWare Clock0 Gate Register

#define  REG_RCC_SW_RESET0             (*((volatile unsigned int *)(ADDR_RCC_SW_RESET0     )))
#define  REG_RCC_SW_CLK0               (*((volatile unsigned int *)(ADDR_RCC_SW_CLK0       )))

#define DEFAULT_UART_BAUD   115200
#define UART_IRQ_ENABLE()       *(volatile unsigned int *) 0xe000e100 |= BIT(11)
#define UART_IRQ_DISABLE()      *(volatile unsigned int *) 0xe000e100 &= ~BIT(11)
	
#define ENABLE_PTIME()          *(volatile unsigned int *) 0x40004004 |= BIT(7)
#define DISABLE_PTIME()          *(volatile unsigned int *) 0x40004004 &= ~BIT(7)
#define ENABLE_EDSSI()          *(volatile unsigned int *) 0x40004004 |= BIT(3)
#define DISABLE_EDSSI()          *(volatile unsigned int *) 0x40004004 &= ~BIT(3)
#define ENABLE_ELSI()          *(volatile unsigned int *) 0x40004004 |= BIT(2)
#define DISABLE_ELSI()          *(volatile unsigned int *) 0x40004004 &= ~BIT(2)
#define ENABLE_ETBEI()          *((volatile unsigned int *) 0x40004004) |= BIT(1)
#define DISABLE_ETBEI()          *(volatile unsigned int *) 0x40004004 &= ~BIT(1)
#define ENABLE_ERBFI()          *(volatile unsigned int *) 0x40004004 |= BIT(0)
#define DISABLE_ERBFI()          *(volatile unsigned int *) 0x40004004 &= ~BIT(0)
  
#define IS_RBR_DATA_READY()     (*(volatile unsigned int *) 0x40004014 & 0x01)
#define IS_THR_DATA_EMPTY()     (*(volatile unsigned int *) 0x40004014 & 0x20)
#define IS_TX_DATA_EMPTY()      (*(volatile unsigned int *) 0x40004014 & 0x40)
#define IS_UART_BUSY()          (*(volatile unsigned int *) 0x4000407c & 0x01)
#define TX_NOT_DONE()           !(*(volatile unsigned int *) 0x40004014 & 0x40)
	
extern uint32_t  hclk, pclk;
extern void rom_hal_uart_init(int baud, int pclk,  GpioPin_t tx_pin, GpioPin_t rx_pin);

void HalBoardInit(void);
void hal_uart_tx(unsigned char *str);

#endif

