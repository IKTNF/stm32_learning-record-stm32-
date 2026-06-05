#include "stm32f10x.h"                  // Device header
#include "MPU6050_Reg.h"
#include "MyI2C.h"
int16_t MPU6050_RegData[10];
void MPU6050_WriteReg(uint8_t RegAddress,uint8_t data)
{
	
	MyI2C_Start();
	SendBit(0xD0);
	ReceiveAck();
	SendBit(RegAddress);
	ReceiveAck();
	SendBit(data);
	ReceiveAck();
	MyI2C_Stop();
}
void MPU6050_Init(void)
{
	MyI2C_Init();
	MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x01);
	MPU6050_WriteReg(MPU6050_PWR_MGMT_2, 0x00);
	MPU6050_WriteReg(MPU6050_SMPLRT_DIV, 0x09);
	MPU6050_WriteReg(MPU6050_CONFIG, 0x06);
	MPU6050_WriteReg(MPU6050_GYRO_CONFIG, 0x18);
	MPU6050_WriteReg(MPU6050_ACCEL_CONFIG, 0x18);
}

uint8_t MPU6050_ReadReg(uint8_t RegAddress)
{
	uint8_t Data;
	MyI2C_Start();
	SendBit(0xD0);
	ReceiveAck();
	SendBit(RegAddress);
	ReceiveAck();
	
	MyI2C_Start();
	SendBit(0xD1);
	ReceiveAck();
	Data=ReceiveBit();
	SendAck(1);
	MyI2C_Stop();
	
	return Data;
}

uint8_t MPU6050_GetID(void)
{
	return MPU6050_ReadReg(MPU6050_WHO_AM_I);
}

void MPU6050_WriteReg_cts(uint8_t RegAddress,uint8_t *data,uint8_t time)
{
	
	MyI2C_Start();
	SendBit(0xD0);
	ReceiveAck();
	SendBit(RegAddress);
	ReceiveAck();
	for(uint8_t i=0;i<time;i++)
	{	SendBit(data[time]);
		ReceiveAck();
	}	
	MyI2C_Stop();
}

int16_t * MPU6050_ReadReg_cts(uint8_t RegAddress,uint8_t time)
{
	MyI2C_Start();
	SendBit(0xD0);
	ReceiveAck();
	SendBit(RegAddress);
	ReceiveAck();
	
	MyI2C_Start();
	SendBit(0xD1);
	ReceiveAck();
	for(uint8_t i=0;i<time;i++)
	{
		MPU6050_RegData[i]=ReceiveBit();
		SendAck(0);
	}
	SendAck(1);
	MyI2C_Stop();
	
	return MPU6050_RegData;
}

void MPU6050_GetData(void)
{
	uint8_t DataH, DataL;
	for(uint8_t i=0;i<6;i++)
	{
		DataH = MPU6050_ReadReg(MPU6050_ACCEL_XOUT_H+(2*i));
		DataL = MPU6050_ReadReg(MPU6050_ACCEL_XOUT_L+(2*i));
		MPU6050_RegData[i] = (DataH << 8) | DataL;
	}
}
