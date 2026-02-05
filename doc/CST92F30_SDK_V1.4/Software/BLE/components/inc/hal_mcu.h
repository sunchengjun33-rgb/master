/**************************************************************************************************
  Filename:       hal_mcu.h
  Revised:         
  Revision:        

  Description:    Describe the purpose and contents of the file.


 
**************************************************************************************************/

#ifndef _HAL_MCU_H
#define _HAL_MCU_H
 


/* ------------------------------------------------------------------------------------------------
 *                                           Includes
 * ------------------------------------------------------------------------------------------------
 */
#include "hal_defs.h"
#include "types.h"
#include <stdint.h>

/* ------------------------------------------------------------------------------------------------
 *                                        Target Defines
 * ------------------------------------------------------------------------------------------------
 */
 
#define MAXMEMHEAP 4096

/* ------------------------------------------------------------------------------------------------
 *                                     Compiler Abstraction
 * ------------------------------------------------------------------------------------------------
 */

/* ------------------------------------------------------------------------------------------------
 *                                        Interrupt Macros
 * ------------------------------------------------------------------------------------------------
 */
//#define HAL_ENABLE_INTERRUPTS()         st( EA = 1; )
//#define HAL_DISABLE_INTERRUPTS()        st( EA = 0; )
//#define HAL_INTERRUPTS_ARE_ENABLED()    (EA)

//typedef unsigned char halIntState_t;
//#define HAL_ENTER_CRITICAL_SECTION(x)   st( x = EA;  HAL_DISABLE_INTERRUPTS(); )
//#define HAL_EXIT_CRITICAL_SECTION(x)    st( EA = x; )
//#define HAL_CRITICAL_STATEMENT(x)       st( halIntState_t _s; HAL_ENTER_CRITICAL_SECTION(_s); x; HAL_EXIT_CRITICAL_SECTION(_s); )

//#define HAL_ISER   *((volatile uint32_t *)(0xe000e100))
//#define HAL_ICER   *((volatile uint32_t *)(0xe000e180))
	
#define HAL_ENABLE_INTERRUPTS()         st( __enable_irq(); )
#define HAL_DISABLE_INTERRUPTS()        st( __disable_irq(); )
#define HAL_INTERRUPTS_ARE_ENABLED()    (HAL_ISER)

typedef uint32_t halIntState_t;


#define HAL_ENTER_CRITICAL_SECTION()  __disable_irq()
#define HAL_EXIT_CRITICAL_SECTION()   __enable_irq()



/**************************************************************************************************
 */
#endif
