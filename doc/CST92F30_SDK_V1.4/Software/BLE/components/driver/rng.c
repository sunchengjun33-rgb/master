#include "cst92f30.h"
#include "app_config.h"
#include "gpio.h"
#include "pwrmgr.h"
#include "log.h"
#include "rng.h"

/**
* @fn uint32_t HalRngGetValue(void)
* @brief Get a random data from hardware RNG.
* @param NONE.
* @return random data.
*/
uint32_t HalRngGetValue(void)
{
	uint32_t dat;
	HalRccPeriphClockCmd(MOD_RNG, ENABLE);		//enable clock
	RNG->CR &= ~BIT(1);					//disable RNG
	RNG->CR |= BIT(1);					//enable RNG
	while((RNG->FLAG & 0x01) == 0);		//wait for RNG finish, it's about 36us
	dat = RNG->DAT;						
	RNG->FLAG = 0x01;					//clear RNG flag
	RNG->CR &= ~BIT(1);					//disable RNG
	return dat;
}


