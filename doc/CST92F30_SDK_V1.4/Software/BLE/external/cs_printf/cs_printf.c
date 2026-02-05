#include <stdarg.h>
#include "osal.h"
#include "uart.h"
#include "cs_printf.h"

#if CFG_DBG_PRINT

#define DBG_PRINT_BUFFER

#ifdef DBG_PRINT_BUFFER
#define PRINT_BUFFER_SIZE 128
uint8_t put_char[PRINT_BUFFER_SIZE];
uint16_t put_char_size=0;
#endif

static void printchar(char **str, int c)
{
    if (str) 
    {
        **str = c;
        ++(*str);
    }
    else 
    {
#ifdef DBG_PRINT_BUFFER
		if(put_char_size < PRINT_BUFFER_SIZE) {
				put_char[put_char_size++] = c;
		}
#else
        hal_uart_send_byte(c);
#endif
    }
}

#define PAD_RIGHT 1
#define PAD_ZERO 2

static int prints(char **out, const char *string, int width, int pad)
{
	register int pc = 0, padchar = ' ';

	if (width > 0) {
		register int len = 0;
		register const char *ptr;

		for (ptr = string; *ptr; ++ptr) {
			++len;
		}

		if (len >= width) {
			width = 0;
		}
		else {
			width -= len;
		}

		if (pad & PAD_ZERO) {
			padchar = '0';
		}
	}

	if (!(pad & PAD_RIGHT)) {
		for ( ; width > 0; --width) {
			printchar (out, padchar);
			++pc;
		}
	}

	for ( ; *string ; ++string) {
		printchar (out, *string);
		++pc;
	}

	for ( ; width > 0; --width) {
		printchar (out, padchar);
		++pc;
	}

	return pc;
}

/* the following should be enough for 32 bit int */
#define PRINT_BUF_LEN 12
static int printi(char **out, int i, int b, int sg, int width, int pad, int letbase)
{
	char print_buf[PRINT_BUF_LEN];
	register char *s;
	register int t, neg = 0, pc = 0;
	register unsigned int u = i;

	if (i == 0) {
		print_buf[0] = '0';
		print_buf[1] = '\0';
		return prints (out, print_buf, width, pad);
	}

	if (sg && b == 10 && i < 0) {
		neg = 1;
		u = -i;
	}

	s = print_buf + PRINT_BUF_LEN-1;
	*s = '\0';

	while (u) {
		t = u % b;

		if( t >= 10 ) {
			t += letbase - '0' - 10;
		}

		*--s = t + '0';
		u /= b;
	}

	if (neg) {
		if( width && (pad & PAD_ZERO) ) {
			printchar (out, '-');
			++pc;
			--width;
		}
		else {
			*--s = '-';
		}
	}

	return pc + prints (out, s, width, pad);
}
static int print(char **out, const char *format, va_list args )
{
	register int width, pad;
	register int pc = 0;
	char scr[2];

	for (; *format != 0; ++format) {
		if (*format == '%') {
			++format;
			width = pad = 0;

			if (*format == '\0') {
				break;
			}

			if (*format == '%') {
				goto out;
			}

			if (*format == '-') {
				++format;
				pad = PAD_RIGHT;
			}

			while (*format == '0') {
				++format;
				pad |= PAD_ZERO;
			}

			for ( ; *format >= '0' && *format <= '9'; ++format) {
				width *= 10;
				width += *format - '0';
			}

			if( *format == 's' ) {
				register char *s = (char *)va_arg( args, int );
				pc += prints (out, s?s:"(null)", width, pad);
				continue;
			}

			if( *format == 'd' ) {
				pc += printi (out, va_arg( args, int ), 10, 1, width, pad, 'a');
				continue;
			}

			if( *format == 'x' ) {
				pc += printi (out, va_arg( args, int ), 16, 0, width, pad, 'a');
				continue;
			}

			if( *format == 'X' ) {
				pc += printi (out, va_arg( args, int ), 16, 0, width, pad, 'A');
				continue;
			}

			if( *format == 'u' ) {
				pc += printi (out, va_arg( args, int ), 10, 0, width, pad, 'a');
				continue;
			}

			if( *format == 'c' ) {
				/* char are converted to int then pushed on the stack */
				scr[0] = (char)va_arg( args, int );
				scr[1] = '\0';
				pc += prints (out, scr, width, pad);
				continue;
			}
		}
		else {
out:
			printchar (out, *format);
			++pc;
		}
	}

	if (out) {
		**out = '\0';
	}

	va_end( args );
	return pc;
}

int cs_printf(const char *format, ...)
{
	va_list args;
	osal_memset(put_char, 0, PRINT_BUFFER_SIZE);
	va_start( args, format );
#ifdef DBG_PRINT_BUFFER
    print( 0, format, args );
    HalUartSendBuf((uint8_t*)put_char, osal_strlen((char*)put_char));
    //hal_uart_send_buff_fun(put_char, put_char_size);
    put_char_size =0;
    return 0;
#else
	return print( 0, format, args );
#endif
}

void cs_printf_init(void)
{
  UartCfg_t cfg = {
  .txPin = P9,
  .rxPin = P10,
  .baudrate = 115200,
  .useFIFO = TRUE,
  .useTxBuf = FALSE,
  .parity     = FALSE,
  .evtHdlCB = NULL,
  };
  HalUartInit(&cfg);//uart init
}

#endif
