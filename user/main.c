#include "stm32f10x.h"                  // Device header
#include "Delay.h" 
#include <stdio.h>
#include "Key.h"
#include "OLED.h"
#include "PWM_LED.h"

int main(void)
{
	uint8_t i;
	OLED_Init();
	OLED_Clear();
	PWMLED_Init();
	while (1)
	{
		for(i=0;i<=100;i++)
		{
			PWM_SetCompare1(i);
			Delay_ms(10);
		}
		for(i=0;i<=100;i++)
		{
			PWM_SetCompare1(100-i);
			Delay_ms(10);
		}
	}
}

