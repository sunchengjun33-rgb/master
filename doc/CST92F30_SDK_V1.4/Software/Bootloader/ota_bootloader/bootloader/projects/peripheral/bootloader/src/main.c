#include "cst92f30.h"
#include "global_config.h"
#include "usr_config.h"
#include "gpio.h"
#include "flash.h"
#include "cst92f30_it.h"
#include "cst92f30_btlib.h"
#include "osal.h"
#include "board.h"
#include "crc16.h"
#include "boot.h"

#define ADDR_ER_IRAM2	0x20008800

int  main(void)  
{     
	uint32_t ota_status = REG_RTC_CC1 & 0xffffffff;
	uint32_t ram2Value = read_reg(ADDR_ER_IRAM2);
	if(ota_status == OTA_NORMAL ||  ram2Value== 0 || ram2Value == 0xFFFFFFFF)	//normal boot or RAM2 segment is erased, it will jump to APP
	{	
		BootBoardInit();
		boot_app();
	}
	else							//start OTA
	{
		BootOTAMain();
	}
}


///////////////////////////////////  end  ///////////////////////////////////////

