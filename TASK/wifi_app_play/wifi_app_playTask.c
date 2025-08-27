//单片机头文件
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
//系统文件
#include "sys.h"
#include "delay.h"
//硬件驱动
#include "my_usart.h"
#include "beep.h"
#include "led.h"
#include "ESP8266.h"
#include "stmflash.h"
//任务函数
#include "wifi_app_playTask.h"
//C库文件
#include <string.h>	//内存操作相关函数库

/*******************************************************************
*函数：int8_t ESP8266_SendSensor(uint8_t sensor)
*功能：发送传感数据到服务器
*输入：
	Sensor_Data_t *Sensor_Data 结构体变量初始化
	char *TimeStr，采集数据时的时间，须是yyyy-mm-dd hh:mm:ss格式
*输出：
		return = 0 ,sucess
		return < 0 ,error
*特殊说明：
*******************************************************************/
int8_t ESP8266_SendSensor(char *TimeStr,Sensor_Data_t *Sensor_Data)
{
	int8_t error = 0;
	uint8_t TxetBuf[300];
	memset(TxetBuf,0x00,strlen((char *)TxetBuf));//清空缓存
	sprintf((char *)TxetBuf,"{\"tag\":\"water\"}");
	if(ESP8266_SendData((char *)TxetBuf, strlen((char *)TxetBuf)) < 0)
	{
		//发送失败
		error=-1;
		printf("上报设备ID失败！");
	}
	else
	{
		//发送成功
		error = 0;
		printf("上报设备ID成功 开始发送传感器设备数据\r\n");
		memset(TxetBuf,0x00,128);//清空缓存
		delay_ms(10);
	}


	//独立上传模式
		sprintf((char *)TxetBuf,"{\"sensor_tag\":\"Water_ID\",\"value\":\"%d\"}",Sensor_Data->Water_ID);
	ESP8266_SendData((char *)TxetBuf, strlen((char *)TxetBuf));
	memset(TxetBuf,0x00,128);//清空缓存
	
		sprintf((char *)TxetBuf,"{\"sensor_tag\":\"campus_ID\",\"value\":\"%s\"}",(char *)(Sensor_Data->campus_ID));
	ESP8266_SendData((char *)TxetBuf, strlen((char *)TxetBuf));
	memset(TxetBuf,0x00,128);//清空缓存
	
			sprintf((char *)TxetBuf,"{\"sensor_tag\":\"Water_state\",\"value\":\"%d\"}",Sensor_Data->Water_state);
	ESP8266_SendData((char *)TxetBuf, strlen((char *)TxetBuf));
	memset(TxetBuf,0x00,128);//清空缓存
	
	sprintf((char *)TxetBuf,"{\"sensor_tag\":\"Water_Time\",\"value\":\"%d:%d:%d\"}",Sensor_Data->hour,Sensor_Data->min,Sensor_Data->sec);
	ESP8266_SendData((char *)TxetBuf, strlen((char *)TxetBuf));
	memset(TxetBuf,0x00,128);//清空缓存
	
		sprintf((char *)TxetBuf,"{\"sensor_tag\":\"Water_Speed\",\"value\":\"%d\"}",Sensor_Data->Water_Speed);
	ESP8266_SendData((char *)TxetBuf, strlen((char *)TxetBuf));
	memset(TxetBuf,0x00,128);//清空缓存
	
		sprintf((char *)TxetBuf,"{\"sensor_tag\":\"Water_breakdown\",\"value\":\"%s\"}",Sensor_Data->Water_breakdown);
	ESP8266_SendData((char *)TxetBuf, strlen((char *)TxetBuf));
	memset(TxetBuf,0x00,128);//清空缓存
	
		sprintf((char *)TxetBuf,"{\"sensor_tag\":\"Water_breakdown1\",\"value\":\"%s\"}",Sensor_Data->Water_breakdown1);
	ESP8266_SendData((char *)TxetBuf, strlen((char *)TxetBuf));
	memset(TxetBuf,0x00,128);//清空缓存	

	printf("上传了一次数据\r\n");
	
	return error;
}

void wifi_connect(Sensor_Data_t *Sensor_Data)
{
	int16_t temp;
	u8 i,TryCount;
	//连接服务器
	for(TryCount=0; TryCount<3; TryCount++)
	{
		temp=ConnectToServer((char *)MY_DEVICE_ID);		//return = 0 ,sucess
																				
		if(temp != 0)  //失败		//return < 0 ,error  
		{
			for(i=0;i<temp;i++)//根据绿灯闪烁次数判断发生了何种问题
			{
				BEEP=0;
				delay_ms(200);
				BEEP=1;
				delay_ms(200);
			} 
		}
		else  //网络连接成功
		{
			for(i=0;i<3;i++)
			{
				BEEP=1;
				delay_ms(200);
				BEEP=0;
				delay_ms(200);
				Sensor_Data->connect=1;
			}
			break;
		}
	}
}

uint32_t TimeCount=0;
uint8_t IpData[128];
//wifi初始化
//wifi连接
void wifi_app_init(Sensor_Data_t *Sensor_Data)
{

	Usart3_Init(115200);

	wifi_connect(Sensor_Data);	  //在wifi_app_play中进行
	
	memset(IpData, 0x00, 128);  //清零IpData

}
extern SemaphoreHandle_t MutexSemaphore;	//互斥信号量
void wifi_app_play_TASK(Sensor_Data_t *Sensor_Data)
{                                               
	printf("wifi_app_play_TASK Start\r\n");
	while(1)
	{   
		if(Sensor_Data->connect==0)  //掉线了
		{
			printf("掉线\r\n");
			wifi_connect(Sensor_Data);  //重新连接
		}  
		xSemaphoreTake(MutexSemaphore,portMAX_DELAY);	//获取互斥信号量
		if(Sensor_Data->connect==1)		//隔间很久，发送一次数据
		{
			
			printf("网络状态好=1 开始传输数据\r\n");
			ESP8266_SendSensor((char *)"2023-8-27 14:10:26",Sensor_Data);
			ESP8266_Clear();       //清空AT串口接收缓存
		}
		xSemaphoreGive(MutexSemaphore);					//释放互斥信号量
		vTaskDelay(200);
	}
}

