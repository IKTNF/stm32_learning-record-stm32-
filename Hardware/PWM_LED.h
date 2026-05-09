#include "stm32f10x.h"                  // Device header

#ifndef __PWM_LED_H
#define __PWM_LED_H
void PWMLED_Init(void);
void PWM_SetCompare1(uint16_t Compare1);
#endif
