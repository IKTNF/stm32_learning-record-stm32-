#include "stm32f10x.h"                  // Device header
#include "Delay.h" 
#include "Key.h"
#include "USART.h"
#include "OLED.h"
extern uint8_t RxArry[4];
extern uint8_t TxArry[4];
extern uint8_t c;
extern char CRxArry[4];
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
		G_ShowString(4, 1,(char *)RxArry);
		OLED_ShowChar(2, 13,c);
		if (MyGetRxFlag() == 1)
		{
		G_ShowString(3, 1,(char *)RxArry);
		}

	}
}

