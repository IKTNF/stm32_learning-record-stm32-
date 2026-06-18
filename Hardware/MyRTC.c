#include "stm32f10x.h"                  // Device header
#include <time.h>
struct tm Mytime;

void Settime(void)
{
	time_t time_cnt;
	struct tm timedata;
	
	Mytime.tm_hour=23;
	Mytime.tm_mday=1;
	Mytime.tm_min=59;
	Mytime.tm_mon=1;
	Mytime.tm_sec=55;
	Mytime.tm_year=2023;
	
	timedata=Mytime;
	timedata.tm_year=2023-1900;
	timedata.tm_mon=1-1;
	
	time_cnt=mktime(&timedata)-8*60*60;
	
	RTC_SetCounter(time_cnt);
	RTC_WaitForLastTask();
}	

void MyRTC_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
	
	PWR_BackupAccessCmd(ENABLE);
	
	if(BKP_ReadBackupRegister(BKP_DR1)!=0xA5A5)
	{
		RCC_LSEConfig(RCC_LSE_ON);
		while(RCC_GetFlagStatus(RCC_FLAG_LSERDY)!=SET);
	
		RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
		RCC_RTCCLKCmd(ENABLE);
		
		RTC_WaitForSynchro();
		
		RTC_SetPrescaler(32768-1);
		RTC_WaitForLastTask();
		
		Settime();
		
		BKP_WriteBackupRegister(BKP_DR1, 0xA5A5);
	}
	else
	{
		RTC_WaitForSynchro();
		RTC_WaitForLastTask();
	}
}

void MyRTC_Readtime(void)
{
	time_t time_cnt;
	struct tm timedata;
	
	time_cnt = RTC_GetCounter() + 8 * 60 * 60;
	timedata=*localtime(&time_cnt);
	
	Mytime=timedata;
	Mytime.tm_mon+=1;
	Mytime.tm_year+=1900;
}
