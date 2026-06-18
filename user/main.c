#include "stm32f10x.h"                  // Device header
#include "Delay.h" 
#include <stdio.h>
#include "Key.h"
#include "OLED.h"
#include "MyRTC.h"

int main(void)
{
	OLED_Init();
	MyRTC_Init();
	
	OLED_ShowString(1, 1, "Date:XXXX-XX-XX");
	OLED_ShowString(2, 1, "Time:XX:XX:XX");
	OLED_ShowString(3, 1, "CNT :");
	OLED_ShowString(4, 1, "DIV :");
	
	while (1)
	{
		MyRTC_Readtime();
		
		OLED_ShowNum(1, 6,Mytime.tm_year , 4);
		OLED_ShowNum(1, 11,Mytime.tm_mon, 2);
		OLED_ShowNum(1, 14,Mytime.tm_mday, 2);
		OLED_ShowNum(2, 6, Mytime.tm_hour, 2);
		OLED_ShowNum(2, 9, Mytime.tm_min, 2);
		OLED_ShowNum(2, 12,Mytime.tm_sec, 2);
		
		OLED_ShowNum(3, 6, RTC_GetCounter(), 10);
		OLED_ShowNum(4, 6, RTC_GetDivider(), 10);
	}
}

