#ifndef __LOG_H
#define __LOG_H
#include "cs_printf.h"

#ifndef CFG_DBG_PRINT
#error "DEBUG_INFO undefined!"
#endif

#if(CFG_DBG_PRINT == 1)
	#define LOG(...)  cs_printf(##__VA_ARGS__)
	#define LOG_INIT() cs_printf_init()
#else
	#define LOG(...)
	#define LOG_INIT()
#endif
#endif //__LOG_H__
