#include "stm32f10x.h"                  // Device header
#include "Delay.h" 
#include <stdio.h>
#include "Key.h"
#include "OLED.h"
int main(void)
{
	OLED_Init();
	G_ShowString(1,16,"12345678912345");
	while (1)
	{
	}
}

