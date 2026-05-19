#include "stm32f10x.h"                  // Device header
#include "Delay.h" 
#include <stdio.h>
#include "Key.h"
#include "ADC.h"
#include "OLED.h"
float Voltage1;
float Voltage2;
extern uint16_t AD[2];
int main(void)
{
	OLED_Init();
	ADC();
	
	OLED_ShowString(1, 1, "ADValue1:");
	OLED_ShowString(2, 1, "ADValue2:");
	OLED_ShowString(3, 1, "Voltage1:0.00V");
	OLED_ShowString(4, 1, "Voltage2:0.00V");
	
	while (1)
	{
		AD_GetValue();
		
		Voltage1 = (float)AD[0]/ 4095 * 3.3;
		Voltage2 = (float)AD[1]/ 4095 * 3.3;
		
		OLED_ShowNum(1, 10, AD[0], 4);
		OLED_ShowNum(2, 10, AD[1], 4);
		OLED_ShowNum(3, 10, Voltage1, 1);
		OLED_ShowNum(3, 12, (uint16_t)(Voltage1 * 100) % 100, 2);
		OLED_ShowNum(4, 10, Voltage2, 1);
		OLED_ShowNum(4, 12, (uint16_t)(Voltage2 * 100) % 100, 2);
		
		Delay_ms(100);
	}
}

