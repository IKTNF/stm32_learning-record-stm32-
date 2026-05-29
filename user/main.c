#include "stm32f10x.h"                  // Device header
#include "Delay.h" 
#include "Key.h"
<<<<<<< HEAD
#include "USART.h"
#include "OLED.h"
extern uint8_t RxArry[4];
extern uint8_t TxArry[4];
int main(void)
{
	OLED_Init();
	MyUSART_Init();
	TxArry[0] = 0x01;
	TxArry[1] = 0x02;
	TxArry[2] = 0x03;
	TxArry[3] = 0x04;
	SendPacket(TxArry);
	OLED_ShowHexNum(2, 1, TxArry[0], 2);
			OLED_ShowHexNum(2, 4, TxArry[1], 2);
			OLED_ShowHexNum(2, 7, TxArry[2], 2);
			OLED_ShowHexNum(2, 10,TxArry[3], 2);
	while (1)
	{
		
		if (MyGetRxFlag() == 1)
		{
		OLED_ShowHexNum(4, 1, RxArry[0], 2);
		OLED_ShowHexNum(4, 4, RxArry[1], 2);
		OLED_ShowHexNum(4, 7, RxArry[2], 2);
		OLED_ShowHexNum(4, 10,RxArry[3], 2);
		}
=======
#include "OLED.h"
int main(void)
{
	OLED_Init();
	G_ShowString(1,16,"12345678912345");
	while (1)
	{
>>>>>>> main
	}
}

