#include "cst92f30.h"
#include "global_config.h"
#include "ll.h"
#include "pwrmgr.h"
#include "gpio.h"
#include "ll_debug.h"
#include "ll_hw_drv.h"
#include "rcc.h"
#include "uart.h"
#include "log.h"
#include "flash.h"
#include "cst92f30_it.h"
#include "cst92f30_btlib.h"
#include "usr_config.h"
#include "log.h"
#include "board.h"

#define DEFAULT_UART_BAUD   115200

extern int app_main(void);

int  main(void)  
{     
	HalSystemInit();
	HalBoardInit();

    app_main();	
    
}


///////////////////////////////////  end  ///////////////////////////////////////

