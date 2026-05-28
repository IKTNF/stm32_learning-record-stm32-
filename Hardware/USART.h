#include <stdio.h>
#ifndef __USART_H
#define __USART_H
void MyUSART_Init(void);
void SendData(uint8_t num);
int fputc(int ch, FILE *F);
void SendArry(uint8_t *Arry,uint8_t Length);
void SendPacket(uint8_t *Arry);
uint8_t MyGetRxFlag(void);
#endif
