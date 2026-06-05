#ifndef __MyI2C_H
#define __MyI2C_H
void MyI2C_Init(void);
void WritBit(uint8_t value);
uint8_t ReadBit(void);
void Ctrl_SDA(uint8_t value);
void Ctrl_SCL(uint8_t value);
void MyI2C_Start(void);
void MyI2C_Stop(void);
void SendBit(uint8_t value);
uint8_t ReceiveBit(void);
void SendAck(uint8_t AckBit);
uint8_t ReceiveAck(void);
#endif
