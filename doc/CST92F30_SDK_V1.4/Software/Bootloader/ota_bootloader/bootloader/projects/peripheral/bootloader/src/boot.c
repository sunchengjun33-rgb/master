#include "cst92f30.h"
#include "gpio.h"
#include "flash.h"
#include "uart.h"
#include "cst92f30_it.h"
#include "osal.h"
#include "board.h"
#include "crc16.h"
#include "boot.h"
#include "rcc.h"

#define APP_MAX_LEN 0x18800
#define OBJ_ADDR 0x1FFF4000
#define ONCE_READ	0x200

#define APP_BANK0_BOOT_INFO_ADDR    	0x3000		//0x3000~0x3fff	4KB BLE BANK INFO 0
#define APP_BANK1_BOOT_INFO_ADDR    	0x5000		//0x5000~0x5fff	4KB BLE BANK INFO 1
#define APP_BANK0_BIN_ADDR	       		0x10000		//0x10000~0x2ffff	128KB BLE BIN 1
#define APP_BANK1_BIN_ADDR	       		0x30000		//0x30000~0x4ffff	128KB BLE BIN 2

#define USER_DAT_ADDR	       			0x60000		//0x60000~0x7ffff	128KB user data

#define APP_BANK_INFO_SECTION_SIZE   	0x1000

#define APP_BANK_INFO_INDEX				0x04
#define APP_BANK_CHECKSUM_OFFSET		0x0C
#define APP_BANK_PARTITION_OFFSET		0x10

typedef void (*iapfun)(void);

static void hal_uart_tx(unsigned char *str)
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

void BootBoardInit(void)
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
	hal_uart_tx("ota_boot v1.0\n");
	
}

static void BootFlashRead(uint32_t offset, uint8_t *buf, uint32_t len)
{
	uint32_t pageIndex = 0;
	uint32_t pageNumber = (len + FLASH_PAGE_WRITE_SIZE - 1) / FLASH_PAGE_WRITE_SIZE;
	uint32_t readIndex = 0;

	uint8_t i = 0;
	uint8_t pageSize = 0;
	uint32_t reaadAddress = 0;
	uint32_t sendReadAddress = 0;
	for (pageIndex = 0; pageIndex < pageNumber; pageIndex++)
	{
		pageSize = ((len - readIndex) > FLASH_PAGE_WRITE_SIZE) ? FLASH_PAGE_WRITE_SIZE : (len - readIndex);
		reaadAddress = offset + readIndex;
		sendReadAddress = (reaadAddress & 0xff) << 16 | (reaadAddress & 0xff0000) >> 16 | (reaadAddress & 0xff00);

		WAIT_FLASH_IDLE();
		REG_FLASH_SPIF_RFIFO_LENGTH = pageSize;
		REG_FLASH_SPIF_DATA_FIFO_32 = ( FLASH_CMD_READ_DATA | (sendReadAddress << 8));
		WAIT_FLASH_IDLE();

		for (i = 0; i < pageSize; i++)
		{
			buf[readIndex++] = REG_FLASH_SPIF_DATA_FIFO_8;
		}
	}
}


__asm void MSR_MSP(uint32 addr)
{
    MSR MSP, r0
    BX r14
}

static void load_app(uint32 appxaddr)
{
	iapfun jump2app;
    jump2app = (iapfun)*(volatile unsigned int *)(appxaddr+4);
    MSR_MSP(*(volatile unsigned int *)appxaddr);
    jump2app();
}

void BootEnterProgrammingMode(void)
{
	extern uint32_t pclk;
	typedef void (*uart_init_t)(int baud, int pclk,  GpioPin_t tx_pin, GpioPin_t rx_pin);
	typedef void (*uart_tx_t)(unsigned char *str);
	typedef void (*uart_cmd_t)(void);
  
	int temp, clksel=2, div;
	
	uart_init_t p_uart_init = (uart_init_t)0x0000af01;
	uart_tx_t p_uart_tx = (uart_tx_t)0x0000b071;
	uart_cmd_t p_uart_cmd = (uart_cmd_t)0x0000b0c5;
				
	// enable Xtal16M clock  bit16=1, bit18=1
	*(volatile int *) 0x4000f040 |= 0x50000;  
	temp = *(volatile int *) 0x4000f03c;
	temp= (temp & 0xFFFFFFF8) | clksel;
	*(volatile int *) 0x4000f03c=temp;   // set CLKSEL register
	// read divider for pclk
	switch(clksel) {
		case 0:
		case 1:
			hclk=32000000;
			break;
		case 2:
			hclk=16000000;
			break;
		case 3:
			hclk=48000000;
			break;
		case 4:
			hclk=64000000;
			break;
		case 5:
			hclk=96000000;
			break;
		default:
			hclk=32000000;
			break;
	}
	//bit 1 enable divider for pclk
	if( *(int *) 0x4000001c & 0x2)  {
		div= ((*(int *) 0x40000018) & 0xF0) >> 4;
		pclk= hclk/(div+1);
	}
	else {
		pclk=hclk;
	}
	*(volatile int *) 0x40021030  = 0x05;//set time3 free running
	// enable interrupt for uart interrupt vector is 11;
	*(volatile unsigned int *) 0xe000e180 = 0xffffffff;  //clear interrupt
	HAL_ENTER_CRITICAL_SECTION();
	osal_memset((void*)0x1fff0800, 0, 256*4);
	HAL_EXIT_CRITICAL_SECTION();
	*(volatile unsigned int *) 0xe000e100 |= BIT(11);  //UART_IRQ_ENABLE
	p_uart_init(115200,pclk, P9, P10);
	*(volatile unsigned int *) 0x40004004 |= BIT(0);    //ENABLE_ERBFI                
	p_uart_tx("cmd:");
	p_uart_cmd();	//handle_uart_command 
}

static uint8 ota_check_boot_bank(void)
{
    uint32 temp;
	uint16 bank_num = 0;
	uint32 bank0_info_flag = 0;
	uint32 bank1_info_flag = 0;
	uint16 check_crc16_value;
    uint16 get_crc16_value = 0;
	uint16 i;
    uint8 partition_info_buf[16];
		
    //获取partition name 信息
	temp = *((volatile uint32_t *) (FLASH_BASE+APP_BANK0_BOOT_INFO_ADDR));
    if((temp&0xFFFF) != 0xAA55 || (temp>>16) >= 256 || (temp>>16) == 0)    //信息头不正确
    {
        goto CHECK_BANK1;
    }
    else
    {   //判断CRC校验是否正确
		bank_num = (temp>>16);
		check_crc16_value = 0xffff;
		for(i=0;i<bank_num;i++) {
			BootFlashRead(APP_BANK0_BOOT_INFO_ADDR+APP_BANK_PARTITION_OFFSET+i*16, partition_info_buf, 16);
			check_crc16_value = calcCrc16((int8*)partition_info_buf, 16, check_crc16_value);  
		}
		get_crc16_value = *((volatile uint32_t *) (FLASH_BASE+APP_BANK0_BOOT_INFO_ADDR+APP_BANK_CHECKSUM_OFFSET));
        if(check_crc16_value != get_crc16_value) {
			goto CHECK_BANK1;
		}
		else
		{
			bank0_info_flag = *((volatile uint32_t *) (FLASH_BASE+APP_BANK0_BOOT_INFO_ADDR+APP_BANK_INFO_INDEX));
		}
    }

CHECK_BANK1:
	temp = *((volatile uint32_t *) (FLASH_BASE+APP_BANK1_BOOT_INFO_ADDR));
    if((temp&0xFFFF) != 0xAA55 || (temp>>16) >= 256 || (temp>>16) == 0)    //信息头不正确
    {
        goto EXIT;
    }
	else {
		//判断CRC校验是否正确
		bank_num = (temp>>16);
		check_crc16_value = 0xffff;
		for(i=0;i<bank_num;i++) {
			BootFlashRead(APP_BANK1_BOOT_INFO_ADDR+APP_BANK_PARTITION_OFFSET+i*16, partition_info_buf, 16);
			check_crc16_value = calcCrc16((int8*)partition_info_buf, 16, check_crc16_value);  
		}
		get_crc16_value = *((volatile uint32_t *) (FLASH_BASE+APP_BANK1_BOOT_INFO_ADDR+APP_BANK_CHECKSUM_OFFSET));
        if(check_crc16_value != get_crc16_value) {
			goto EXIT;
		}
		else
		{
			bank1_info_flag = *((volatile uint32_t *) (FLASH_BASE+APP_BANK1_BOOT_INFO_ADDR+APP_BANK_INFO_INDEX));
		}
	}          
EXIT:
	if(bank0_info_flag == 0 && bank1_info_flag == 0) {
		//all bank is invalid
		return 0xFF;
	}
	else {
		if(bank0_info_flag >= bank1_info_flag) {
			return 0;
		}
		else {
			return 1;
		}
	}
}

void boot_app(void)
{
	uint8_t      i;
	uint32_t     imageNum;
	uint32_t     imageBase, runBase, JPBase;
    uint32_t     imageTabAddr;
	uint32_t     imageSize;
	uint32_t 	 temp;
	uint8 bank_index;

	bank_index = ota_check_boot_bank();
	if(bank_index == 0) {
		temp = *((volatile uint32_t *) (FLASH_BASE+APP_BANK0_BOOT_INFO_ADDR));
		imageNum = (temp>>16);
		imageTabAddr = (FLASH_BASE+APP_BANK0_BOOT_INFO_ADDR+APP_BANK_PARTITION_OFFSET);
		hal_uart_tx("Boot bank0\n");
	}
	else if(bank_index == 1) {
		temp = *((volatile uint32_t *) (FLASH_BASE+APP_BANK1_BOOT_INFO_ADDR));
		imageNum = (temp>>16);
		imageTabAddr = (FLASH_BASE+APP_BANK1_BOOT_INFO_ADDR+APP_BANK_PARTITION_OFFSET);
		hal_uart_tx("Boot bank1\n");
	}
	else {
		hal_uart_tx("All bank is error, goto program mode\n");
		BootEnterProgrammingMode();
		return;
	}
	//load code
	for(i=0;i<imageNum;i++) {
		imageBase = *(volatile unsigned int *) (imageTabAddr+ 0x10*i);
		imageSize = *(volatile unsigned int *) (imageTabAddr+ 0x10*i + 4);
		runBase =   *(volatile unsigned int *) (imageTabAddr+ 0x10*i + 8);
		if(i==0) {
			JPBase =runBase ;
		}
		if(runBase == (FLASH_BASE+ imageBase)) {	// code is running is flash, continue
			continue;
		}
		else if(runBase < SRAM0_BASE || (runBase+imageSize) > (SRAM0_BASE+0x22800)) {	//run address is not in SRAM, error
			hal_uart_tx("run_addr is error, goto program mode\n");
			BootEnterProgrammingMode();
			return;
		}
		else {
			BootFlashRead(imageBase, (uint8 *)runBase, imageSize);
		}
	}
	load_app(JPBase);
}

