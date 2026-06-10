#include "stm32f10x.h"                  // Device header
void MySPI_Start(void)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_4,Bit_RESET);
}

void MySPI_Stop(void)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_4,Bit_SET);
}

void MySPI_SCL(uint8_t value)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_5,(BitAction)value);
}

void MySPI_SS(uint8_t value)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_4,(BitAction)value);
}

void MySPI_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_7;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_6;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	MySPI_SS(1);
	MySPI_SCL(0);
}

uint8_t MySPI_SwapByte(uint8_t ByteSend)
{
	uint8_t ByteReceive=0x00;
	
	for(int i=0;i<8;i++)
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_7,(BitAction)(ByteSend&(0x80>>i)));
		MySPI_SCL(1);
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6))
			ByteReceive|=0x80>>i;
		MySPI_SCL(0);
	}
	return ByteReceive;
}
