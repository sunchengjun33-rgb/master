#include "cst92f30.h"
#include "gpio.h"
#include "osal.h"
#include "board.h"

void hal_uart_tx(unsigned char *str)
{   
	int len;
	unsigned char c;
	unsigned char *p=str;
	volatile int timeout=0;
	
	
	len=osal_strlen((char *) str);
  
    while(IS_UART_BUSY()){if(timeout++ > 100000)  break;}

    timeout = 0;

    while(len)
	{		 
        c= *p; 
	
		if(IS_THR_DATA_EMPTY()) 
		{
            UART->THR=c;
			p++;
			len--;
			timeout=0;
		}
		else
		{
            if(timeout++ > 100000)  break;
		}
	
	}
	timeout=0;
    while(TX_NOT_DONE()){if(timeout++ > 100000)  break;}
  
}

void HalBoardInit(void)
{	
	uint32_t temp;
	REG_RCC_SW_CLK0 |= 1<<8;	//set UART RCC CLK
	
	REG_RCC_SW_RESET0 &= ~(1<<8);  //set UART RCC RESET
	REG_RCC_SW_RESET0 |= (1<<8);

	//Set P09 Pull-up
    temp = (REG_GPIO_PULL(P9) & (~(BIT(28)|BIT(29))));
    temp = (GPIO_PUPD_UP << 28) | temp;
    REG_GPIO_PULL(P9) = temp;
	
	//Set P10 Pull-up
    temp = (REG_GPIO_PULL(P10) & (~(BIT(1)|BIT(2))));
    temp = (GPIO_PUPD_UP << 1) | temp;
    REG_GPIO_PULL(P10) = temp;
	
	rom_hal_uart_init(DEFAULT_UART_BAUD, pclk, P9, P10);	//default pclk is 32MHz
	DISABLE_ERBFI();
	DISABLE_PTIME();
	UART_IRQ_DISABLE();
	hal_uart_tx("mini_boot v1.0\n");
}

