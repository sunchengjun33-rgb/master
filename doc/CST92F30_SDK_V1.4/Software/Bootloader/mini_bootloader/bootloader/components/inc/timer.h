#ifndef __TIMER_H__
#define __TIMER_H__

#include "osal.h"
#include "types.h"

//void wait_for_time(int time);

void init_timer(void);

void set_timer(uint8 timeId, int time);

//int  clearTimerInt(AP_TIM_TypeDef *TIMx);
//void clear_timer(AP_TIM_TypeDef *TIMx);

void set_timer1(int time);
void set_timer2(int time);
void set_timer3(int time);
void clear_timer1(void);
void clear_timer2(void);

uint32_t read_current_fine_time(void);

// add by HZF
uint32 getMcuPrecisionCount(void);

uint32  read_LL_remainder_time(void);




#define BASE_TIME_UNITS   1000000

#endif

