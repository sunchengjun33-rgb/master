/**
  ******************************************************************************
  * @file    system_cst92f3x.c
  * @version V1.00
  * @date    2018.7.26
  * @brief   CMSIS Cortex-M0 Device System Source File for
  *          Chipsea CST92F3x Device Series
  * @details 
  * @note
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "cst92f30.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
uint32_t SystemCoreClock = SYSTEM_CLOCK;  /* System Core Clock Frequency      */

/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Update SystemCoreClock variable
  * @note   None
  * @param  None
  * @retval None
  */
void SystemCoreClockUpdate (void)
{
    SystemCoreClock = SYSTEM_CLOCK;
}

/**
  * @brief  Setup the microcontroller system
  *         Initialize the Embedded Flash Interface, the PLL and update the 
  *         SystemFrequency variable.
  * @Note   None
  * @param  None
  * @retval None
  */
void SystemInit (void)
{
    
}
