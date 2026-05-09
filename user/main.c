#include "stm32f10x.h"                  // Device header
#include "Delay.h" 
#include <stdio.h>
#include "Key.h"
<<<<<<< Updated upstream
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
=======
#include "OLED.h"
#include "PWM_LED.h"
#include "PWM_SG90.h"

int main(void)
{
	uint8_t a=0;
	OLED_Init();
	OLED_Clear();
	SG90_Init();
	while (1)
	{
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_3)==1)
		{
			Delay_ms(20);
			while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_3)==1);
			Delay_ms(20);
			SG90_speed(1000);
			a=1;
		}
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_3)==1&&a==1)
		{
			Delay_ms(20);
			while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_3)==1);
			Delay_ms(20);
			SG90_speed(0);
			a=0;
		}
>>>>>>> Stashed changes
	}
}

