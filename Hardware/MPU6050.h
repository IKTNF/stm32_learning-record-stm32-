#ifndef __MPU6050_H
#define __MPU6050_H
#include "MPU6050_Reg.h"
void MPU6050_WriteReg(uint8_t RegAddress, uint8_t data);
uint8_t MPU6050_ReadReg(uint8_t RegAddress);

void MPU6050_Init(void);
uint8_t MPU6050_GetID(void);
void MPU6050_WriteReg_cts(uint8_t RegAddress, uint8_t *data,uint8_t time);
uint8_t * MPU6050_ReadReg_cts(uint8_t RegAddress,uint8_t time);
void MPU6050_GetData(void);
#endif
