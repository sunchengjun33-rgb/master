#ifndef __CS_PRINTF_H
#define __CS_PRINTF_H

#include "uart.h"
#include "usr_config.h"

int cs_printf(const char *format, ...);
void cs_printf_init(void);

#endif
