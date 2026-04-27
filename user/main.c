#include "stm32f10x.h"                  // Device header
#include "Delay.h" 
#include <stdio.h>
#include "Key.h"
int main(void)
{
	LED_set(GPIO_Pin_0,RCC_APB2Periph_GPIOA,GPIOA);
	light_init(GPIO_Pin_1,RCC_APB2Periph_GPIOA,GPIOA);
	while (1)
	{
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1)==0)
			GPIO_ResetBits(GPIOA,GPIO_Pin_0);
			else
			GPIO_SetBits(GPIOA,GPIO_Pin_0);
	}
}

