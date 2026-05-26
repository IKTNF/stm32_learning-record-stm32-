#include "stm32f10x.h"                  // Device header
#include "Delay.h" 
#include <stdio.h>
#include "Key.h"
#include "USART.h"
int main(void)
{
	MyUSART_Init();
	SendData(9);
	while (1)
	{
		
	}
}

