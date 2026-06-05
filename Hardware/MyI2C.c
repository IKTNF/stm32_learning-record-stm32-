#include "stm32f10x.h"                  // Device header
#include "Delay.h"
void MyI2C_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_OD;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	GPIO_SetBits(GPIOB, GPIO_Pin_6 | GPIO_Pin_7);
}

void WritBit(uint8_t value)
{
	GPIO_WriteBit(GPIOA, GPIO_Pin_6, (BitAction)value);
	Delay_us(10);
}

uint8_t ReadBit(void)
{
	uint8_t data;
	data=GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6);
	Delay_us(10);
	return data;
}	

void Ctrl_SDA(uint8_t value)
{
	GPIO_WriteBit(GPIOA, GPIO_Pin_6, (BitAction)value);
}

void Ctrl_SCL(uint8_t value)
{
	GPIO_WriteBit(GPIOA, GPIO_Pin_7, (BitAction)value);
}

void MyI2C_Start(void)
{
	Ctrl_SDA(1);
	Ctrl_SCL(1);
	Ctrl_SDA(0);
	Ctrl_SCL(0);
}

void MyI2C_Stop(void)
{
	Ctrl_SDA(0);
	Ctrl_SCL(1);
	Ctrl_SDA(1);
}

void SendBit(uint8_t value)
{
	for(uint8_t i=0;i<8;i++)
	{
		WritBit(!!(value & (0x80 >> i)));
		Ctrl_SCL(1);
		Ctrl_SCL(0);
	}
}

uint8_t ReceiveBit(void)
{
	uint8_t data=0x00;
	Ctrl_SDA(1);
	for(uint8_t i=0;i<8;i++)
	{
		Ctrl_SCL(1);
		if(ReadBit())
			data|=(0x80>>i);
		Ctrl_SCL(0);
	}
	return data;
}

void SendAck(uint8_t AckBit)
{
	WritBit(AckBit);
	Ctrl_SCL(1);
	Ctrl_SCL(0);
}

uint8_t ReceiveAck(void)
{
	uint8_t AckBIt;
	Ctrl_SDA(1);
	Ctrl_SCL(1);
	AckBIt=ReadBit();
	Ctrl_SCL(0);
	return AckBIt;
}
