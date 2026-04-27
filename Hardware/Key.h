#include "stm32f10x.h"                  // Device header
#ifndef __KEY_H
#define __KEY_H
void LED_set(uint16_t GPIO_Pin,uint32_t RCC_APB2Periph,GPIO_TypeDef* GPIOx);
int light_ctrl(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void light_init(uint16_t GPIO_Pin,uint32_t RCC_APB2Periph,GPIO_TypeDef* GPIOx);
#endif
