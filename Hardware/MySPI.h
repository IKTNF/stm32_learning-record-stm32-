#ifndef __MySPI_H
#define __MySPI_H 
void MySPI_Start(void);
void MySPI_Stop(void);
void MySPI_SCL(uint8_t value);
void MySPI_SS(uint8_t value);
void MySPI_Init(void);
uint8_t MySPI_SwapByte(uint8_t ByteSend);
#endif
