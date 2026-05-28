#include <stdio.h>
#include <stdarg.h>
#include "stm32f10x.h"                  // Device header
uint8_t Rxflag=0;
uint8_t RxArry[4];
uint8_t TxArry[4];
void MyUSART_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_9;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_10;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	USART_InitTypeDef USART_InitStruct;
	USART_InitStruct.USART_BaudRate = 9600;
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStruct.USART_Mode = USART_Mode_Tx;
	USART_InitStruct.USART_Parity = USART_Parity_No;
	USART_InitStruct.USART_StopBits = USART_StopBits_1;
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART1, &USART_InitStruct);
	
	USART_InitStruct.USART_BaudRate = 9600;
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStruct.USART_Mode = USART_Mode_Rx;
	USART_InitStruct.USART_Parity = USART_Parity_No;
	USART_InitStruct.USART_StopBits = USART_StopBits_1;
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART1, &USART_InitStruct);
	
	USART_Cmd(USART1, ENABLE);
}

void SendData(uint8_t num)
{
	USART_SendData(USART1, num);
	while(USART_GetFlagStatus(USART1, USART_FLAG_TXE)==RESET);
}

int fputc(int ch, FILE *f)
{
	SendData(ch);
	return ch;
}

void SendArry(uint8_t *Arry,uint8_t Length)
{
	for(int i=0;i<Length;i++)
	SendData(Arry[i]);
}
void SendPacket(uint8_t *Arry)
{
	SendData(0xFF);
	SendArry(Arry,4);
	SendData(0xFE);
}

uint8_t MyGetRxFlag(void)
{
	if(Rxflag==1)
	{
		Rxflag=0;
		return 1;
	}
	return 0;
}

void USART1_IRQHandler(void)
{
	uint8_t Rxdata;
	static uint8_t Rxstatus=0;
	static uint8_t i=0;
	if(USART_GetFlagStatus(USART1, USART_FLAG_RXNE)==SET)
	{
		Rxdata=USART_ReceiveData(USART1);
	
		if(Rxdata==0xFF)
			{
				Rxstatus=1;
				i=0;
			}
			
	else if(Rxstatus==1)
	{
		RxArry[i]=Rxdata;
		i++;
		if(i>3)
			Rxstatus=2;
	}
	else if(Rxstatus==2)
	{
		if (Rxdata == 0xFE)
			{
				Rxstatus = 0;
				Rxflag = 1;
			}
	}
	USART_ClearITPendingBit(USART1, USART_IT_RXNE);
}
}
