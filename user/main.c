#include "stm32f10x.h"                  // Device header
#include "Delay.h" 
#include <stdio.h>
#include "Key.h"
#include "OLED.h"
#include "MyI2C.h"
#include "MPU6050.h"
extern int16_t MPU6050_RegData[10];
int main(void)
{
	OLED_Init();
	MPU6050_Init();
	
	OLED_ShowString(1, 1, "ID:");
	OLED_ShowHexNum(1, 4, MPU6050_GetID(), 2);
	while (1)
	{
		MPU6050_GetData();
		OLED_ShowSignedNum(2, 1,MPU6050_RegData[0], 5);
		OLED_ShowSignedNum(3, 1,MPU6050_RegData[1] , 5);
		OLED_ShowSignedNum(4, 1,MPU6050_RegData[2] , 5);
		OLED_ShowSignedNum(2, 8,MPU6050_RegData[3] , 5);
		OLED_ShowSignedNum(3, 8,MPU6050_RegData[4] , 5);
		OLED_ShowSignedNum(4, 8,MPU6050_RegData[5] , 5);
	}
}

