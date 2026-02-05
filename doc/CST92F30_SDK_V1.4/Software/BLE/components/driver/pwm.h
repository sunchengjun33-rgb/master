#ifndef __PWM__H__
#define __PWM__H__

#include "types.h"
#include "log.h"
#include "common.h"
#include "rcc.h"
#include "gpio.h"
#include "pwrmgr.h"
#include <string.h>

/**
* @def
* @brief pwm register address
* Details.
*/
#define ADDR_PWM_BASE 0x4000E000
#define ADDR_PWM_CHANNEL_BASE 0x4000E004
#define ADDR_PWM_CHANNELx_CTL0(x) (ADDR_PWM_CHANNEL_BASE + x * 12)
#define ADDR_PWM_CHANNELx_CTL1(x) (ADDR_PWM_CHANNEL_BASE + x * 12 + 4)

/**
* @def
* @brief pwm register
* Details.
*/
#define REG_PWM_BASE (*((volatile unsigned int *)(ADDR_PWM_BASE)))
#define REG_PWM_CHANNEL_BASE (*((volatile unsigned int *)(ADDR_PWM_CHANNEL_BASE)))
#define REG_PWM_CHANNELx_CTL0(x) (*((volatile unsigned int *)(ADDR_PWM_CHANNELx_CTL0(x))))
#define REG_PWM_CHANNELx_CTL1(x) (*((volatile unsigned int *)(ADDR_PWM_CHANNELx_CTL0(x))))

#define PWM_CHANNELx_INSTANT_LOAD(x) subWriteReg(ADDR_PWM_CHANNELx_CTL0(x), 31, 31, 1)
#define PWM_CHANNELx_INSTANT_UNLOAD(x) subWriteReg(ADDR_PWM_CHANNELx_CTL0(x), 31, 31, 0)
#define PWM_CHANNELx_LOAD(x) subWriteReg(ADDR_PWM_CHANNELx_CTL0(x), 16, 16, 1)
#define PWM_CHANNELx_UNLOAD(x) subWriteReg(ADDR_PWM_CHANNELx_CTL0(x), 16, 16, 0)
#define PWM_CHANNELx_CLK_DIV(x, v) subWriteReg(ADDR_PWM_CHANNELx_CTL0(x), 14, 12, v)
#define PWM_CHANNELx_MODE(x, v) subWriteReg(ADDR_PWM_CHANNELx_CTL0(x), 8, 8, v)
#define PWM_CHANNELx_POLARITY(x, v) subWriteReg(ADDR_PWM_CHANNELx_CTL0(x), 4, 4, v)
#define PWM_CHANNELx_ENABLE(x) subWriteReg(ADDR_PWM_CHANNELx_CTL0(x), 0, 0, 1)
#define PWM_CHANNELx_DISABLE(x) subWriteReg(ADDR_PWM_CHANNELx_CTL0(x), 0, 0, 0)
#define PWM_CHANNELx_SET_TOP_VALUE(x, v) subWriteReg(ADDR_PWM_CHANNELx_CTL1(x), 15, 0, v)
#define PWM_CHANNELx_SET_CMP_VALUE(x, v) subWriteReg(ADDR_PWM_CHANNELx_CTL1(x), 31, 16, v)
#define PWM_CHANNELx_GET_TOP_VALUE(x, v) (read_reg(ADDR_PWM_CHANNELx_CTL1(x)) & 0x0000FFFF)
#define PWM_CHANNELx_GET_CMP_VALUE(x, v) ((read_reg(ADDR_PWM_CHANNELx_CTL1(x)) & 0xFFFF0000) >> 16)

#define PWM_CHANNEL_ALL_ENABLE() (REG_PWM_BASE |= (BIT(0) | BIT(4)))
#define PWM_CHANNEL_ALL_DISABLE() (REG_PWM_BASE &= ~(BIT(0) | BIT(4)))
#define PWM_CHANNEL_012_ENABLE() (REG_PWM_BASE |= (BIT(8) | BIT(9)))
#define PWM_CHANNEL_012_DISABLE() (REG_PWM_BASE &= ~(BIT(8) | BIT(9)))
#define PWM_CHANNEL_345_ENABLE() (REG_PWM_BASE |= (BIT(10) | BIT(11)))
#define PWM_CHANNEL_345_DISABLE() (REG_PWM_BASE &= ~(BIT(10) | BIT(11)))
#define PWM_CHANNEL_01_ENABLE() (REG_PWM_BASE |= (BIT(12) | BIT(13)))
#define PWM_CHANNEL_01_DISABLE() (REG_PWM_BASE &= ~(BIT(12) | BIT(13)))
#define PWM_CHANNEL_23_ENABLE() (REG_PWM_BASE |= (BIT(14) | BIT(15)))
#define PWM_CHANNEL_23_DISABLE() (REG_PWM_BASE &= ~(BIT(14) | BIT(15)))
#define PWM_CHANNEL_45_ENABLE() (REG_PWM_BASE |= (BIT(16) | BIT(17)))
#define PWM_CHANNEL_45_DISABLE() (REG_PWM_BASE &= ~(BIT(16) | BIT(17)))

/**
* @enum PwmCh_t
* @brief The pwm channel enum
*/
typedef enum
{
	PWM_CH_0 = 0, //!< pwm channel 0
	PWM_CH_1 = 1, //!< pwm channel 1
	PWM_CH_2 = 2, //!< pwm channel 2
	PWM_CH_3 = 3, //!< pwm channel 3
	PWM_CH_4 = 4, //!< pwm channel 4
	PWM_CH_5 = 5, //!< pwm channel 5
	PWM_CH_MAX	//!< pwm number
} PwmCh_t;

/**
* @enum PwmClkDiv_t
* @brief The pwm mode enum
*/
typedef enum
{
	PWM_MODE_UP = 0,		  //!< pwm mode up
	PWM_MODE_UP_AND_DOWN = 1, //!< pwm mode up and down
} PwmMode_t;

/**
* @enum PwmClkDiv_t
* @brief The pwm clock prescaler enum
*/
typedef enum
{
	PWM_CLK_DIV_NO = 0,  //!< pwm clock prescaler no
	PWM_CLK_DIV_2 = 1,   //!< pwm clock prescaler 1
	PWM_CLK_DIV_4 = 2,   //!< pwm clock prescaler 2
	PWM_CLK_DIV_8 = 3,   //!< pwm clock prescaler 3
	PWM_CLK_DIV_16 = 4,  //!< pwm clock prescaler 4
	PWM_CLK_DIV_32 = 5,  //!< pwm clock prescaler 5
	PWM_CLK_DIV_64 = 6,  //!< pwm clock prescaler 6
	PWM_CLK_DIV_128 = 7, //!< pwm clock prescaler 7
} PwmClkDiv_t;

/**
* @enum PwmPolarity_t
* @brief The pwm polarity enum
*/
typedef enum
{
	PWM_POLARITY_RISING = 0,  //!< pwm polarity rising
	PWM_POLARITY_FALLING = 1, //!< pwm polarity falling
} PwmPolarity_t;

/**
* @enum PwmEbable_t
* @brief The pwm enable enum
*/
typedef enum
{
	PWM_DISABLE = 0,		  //!< pwm disable
	PWM_ENABLE = !PWM_DISABLE //!< pwm enable
} PwmEnable_t;

/**
* @enum PwmCfg_t
* @brief The pwm condif struct
*/
typedef struct
{
	PwmMode_t pwmMode;		   //!< pwm mode
	PwmClkDiv_t pwmClk;		   //!< pwm clock prescaler
	PwmPolarity_t pwmPolarity; //!< pwm polarity
	uint16_t pwmCmpVal;		   //!< pwm compare value
	uint16_t pwmTopVal;		   //!< pwm top value
	PwmEnable_t pwmEnable;	 //!< pwm enable/disable flag
	GpioPin_t pwmPin;		   //!< pwm pin number
} PwmCfg_t;

/**
* @enum PwmCfg_t
* @brief The pwm parameter struct
*/
typedef struct
{
	PwmCfg_t pwmCfg;  //!< pwm pwm config parameter
	int8_t isSetFlag; //!< pwm pwm is set flag
} PwmPara_t;


ErrCode_t HalPwmInit(PwmCh_t ch, PwmCfg_t *cfg);
ErrCode_t HalPwmUninit(PwmCh_t ch);
ErrCode_t HalPwmConfig(PwmCh_t ch, uint16_t cmpVal, uint16_t topVal);
ErrCode_t HalPwmChannelEnable(PwmCh_t ch, PwmEnable_t newState);
void HalPwmModuleEnable(PwmEnable_t newState);

#endif
