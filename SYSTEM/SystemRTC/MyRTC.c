#include "stm32f10x.h"                  // Device header
#include "time.h"
#include "MyRTC.h"

uint16_t MyRTC_Time[] = {2024, 7, 14, 13, 51, 55};



void MyRTC_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
	
	PWR_BackupAccessCmd(ENABLE);
	
	if(BKP_ReadBackupRegister(BKP_DR1)!=0xA5A5)
	{
		BKP_DeInit();//将BKP外设寄存器初始化为默认重置值
		RCC_LSEConfig(RCC_LSE_ON);//配置外部低速振荡器
		
		while(RCC_GetFlagStatus(RCC_FLAG_LSERDY)==RESET);
		
		RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);//配置RTC时钟 外部低速时钟
		RCC_RTCCLKCmd(ENABLE);//使能RTC
		
		RTC_WaitForSynchro();//等待RTC寄存器(RTC_CNT, RTC_ALR和RTC_PRL)与RTC APB时钟同步
		RTC_WaitForLastTask();//等待RTC寄存器上的最后一次写操作完成
		
		RTC_SetPrescaler(32767);//设置RTC预分频器值
		RTC_WaitForLastTask();//等待RTC寄存器上的最后一次写操作完成
		
//		MyRTC_SetTime();//设置实时时钟
		
//		MyRTC_GetTime();
		
		BKP_WriteBackupRegister(BKP_DR1,0xA5A5);
	}
}

void MyRTC_GetTime(uint32_t time_Cnt)
{	
	RTC_SetCounter(time_Cnt);//开始计时
	
	RTC_WaitForLastTask();
}

void MyRTC_SetTime(void)
{
	time_t time_cnt;
	struct tm time_data;
	time_data.tm_year=MyRTC_Time[0]-1900;
	time_data.tm_mon=MyRTC_Time[1]-1;
	time_data.tm_mday=MyRTC_Time[2];
	time_data.tm_hour=MyRTC_Time[3];
	time_data.tm_min=MyRTC_Time[4];
	time_data.tm_sec=MyRTC_Time[5];
	
	time_cnt=mktime(&time_data)-8*60*60;//获取系统时钟 格林尼治时间
	RTC_SetCounter(time_cnt);//开始计时
	RTC_WaitForLastTask();
}

void MyRTC_ReadTime(void)
{
	time_t time_cnt;
	struct tm time_date;
	
	time_cnt = RTC_GetCounter()+ 8 * 60 * 60 ;//
	
	time_date = *localtime(&time_cnt);
	
	MyRTC_Time[0] = time_date.tm_year + 1900;
	MyRTC_Time[1] = time_date.tm_mon + 1;
	MyRTC_Time[2] = time_date.tm_mday;
	MyRTC_Time[3] = time_date.tm_hour;
	MyRTC_Time[4] = time_date.tm_min;
	MyRTC_Time[5] = time_date.tm_sec;
}



