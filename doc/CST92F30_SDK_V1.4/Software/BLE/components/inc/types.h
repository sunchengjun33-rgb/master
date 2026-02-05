#ifndef _TYPES_H_
#define _TYPES_H_

#include <stdint.h>
#include <stdbool.h>
typedef signed   char   int8;     //!< Signed 8 bit integer
typedef unsigned char   uint8;    //!< Unsigned 8 bit integer

typedef signed   short  int16;    //!< Signed 16 bit integer
typedef unsigned short  uint16;   //!< Unsigned 16 bit integer

typedef signed   long   int32;    //!< Signed 32 bit integer
typedef unsigned long   uint32;   //!< Unsigned 32 bit integer

typedef enum {DISABLE = 0, ENABLE = !DISABLE} FunctionalState_t;
typedef enum { Bit_RESET = 0, Bit_SET } BitAction_t;
typedef enum {
	ERR_NONE = 0,			//none error
	ERR_FATAL,				//fatal error
	ERR_INTERNAL,			//internal error
	ERR_UNKNOWN,			//unknown error
	ERR_NO_MEM,				//no memory for operation
	ERR_NOT_FOUND,			//not found
	ERR_NOT_SUPPORTED,		//not supported
	ERR_INVALID_PARAM,		//invalid parameters
	ERR_INVALID_STATE,		//invalid state
	ERR_INVALID_LENGTH,		//invalid length
	ERR_INVALID_FLAGS,		//invalid flag
	ERR_INVALID_ADDR,		//invalid address
	ERR_BUSY,				//busy
	ERR_NOT_REGISTED,		//not registed
	ERR_NOT_IMPLEMENTED,	//Function is not implemented now
	ERR_FORBIDDEN,			//forbidden
	ERR_CHECK,				//check error
	ERR_TIMEOUT,			//timeout
    ERR_DATA_ALIGN,         //Data alignment is not correct
    ERR_BLE_NOT_READY,      //BLE not ready error
    ERR_FLASH,              //falsh operation error
}ErrCode_t;

#define    BIT(n)      (1ul << (n))

#define write_reg(addr,data)      (*(volatile unsigned int  *)(addr)=data)
#define read_reg(addr)            (*(volatile unsigned int  *)(addr))

//bit operations
#define BM_SET(addr,bit)                ( *(addr) |= (bit) )     //bit set
#define BM_CLR(addr,bit)                ( *(addr) &= ~(bit) )    //bit clear
#define BM_IS_SET(addr,bit)             ( *(addr) & (bit) )      //judge bit is set

/// Callback function pointer type
typedef void (*pfnHdlCB_t)(void);

/* ------------------------------------------------------------------------------------------------
 *                                        Standard Defines
 * ------------------------------------------------------------------------------------------------
 */
#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

#ifndef NULL
#define NULL 0
#endif


#endif

