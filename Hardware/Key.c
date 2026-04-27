#include "stm32f10x.h"                  // Device header
void LED_set(uint16_t GPIO_Pin,uint32_t RCC_APB2Periph,GPIO_TypeDef* GPIOx)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOx,&GPIO_InitStruct);
}

int light_ctrl(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
	int keynumb=0;
	if(GPIO_ReadInputDataBit(GPIOx,GPIO_Pin)==0)
		keynumb=1;
	return keynumb;
}

void light_init(uint16_t GPIO_Pin,uint32_t RCC_APB2Periph,GPIO_TypeDef* GPIOx)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOx,&GPIO_InitStruct);
}
