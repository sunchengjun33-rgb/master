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

#ifndef __SYSTEM_CST92F3X_H
#define __SYSTEM_CST92F3X_H

/* Includes ------------------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/ 
#define HSI_VALUE       ((uint32_t)32000000) /*!< Value of the Internal oscillator in Hz*/
#define HSE_VALUE       ((uint32_t)16000000) /*!< Value of the External oscillator in Hz */

#define SYSTEM_CLOCK    (3 * HSE_VALUE)

#endif /* __SYSTEM_CST92F3X_H */

/********************** (C) COPYRIGHT CHIPSEA TECHNOLOGIES *****END OF FILE****/
