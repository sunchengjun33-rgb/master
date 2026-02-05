#ifndef _BOOT_H_
#define _BOOT_H_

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

extern uint32_t  hclk, pclk;
extern void rom_hal_uart_init(int baud, int pclk,  GpioPin_t tx_pin, GpioPin_t rx_pin);

void BootBoardInit(void);
void boot_app(void);

#endif

