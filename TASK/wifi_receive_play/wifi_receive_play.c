//单片机头文件
#include "stm32f10x.h"                  // Device header
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
//系统文件
#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "beep.h"
#include "LED.h"
//硬件驱动
#include "my_usart.h"
#include "esp8266.h"
//C库文件
#include <string.h>	
#include "cJSON.h"
//任务函数头文件
#include "wifi_receive_play.h"
#include "Get_Sensors_DataTask.h"
#include "wifi_app_playTask.h"

extern  Sensor_Data_t Sensor_Data;

extern  uint8_t IpData[128];

/*******************************************************************
*函数：void USER_DataAnalysisProcess(char *RxBuf,Sensor_Data_t *Sensor_Data)
*功能：解析服务器数据
*输入：char *RxBuf 服务器下发数据
*输出：
*特殊说明：用户可以在此基础上改造和扩展该函数，这里只是个简单的DEMO
*******************************************************************/
void USER_DataAnalysisProcess(char *RxBuf,Sensor_Data_t *Sensor_Data)
{
//	cJSON *json,*json_value;
//	//对req_payload数据包进行JSON格式解析
//	json=cJSON_Parse(RxBuf);
//	if(!json)printf("Error before: [%s]\r\n",cJSON_GetErrorPtr());
//	else
//	{
//		json_value=cJSON_GetObjectItem(json,"tag");
//		printf("json_value = %s\r\n",json_value->string);
//		printf("json_value = %d\r\n",json_value->valuestring);
//		if(strstr(json_value->valuestring,"Water_state")!=NULL)
//		{
//			json_value=cJSON_GetObjectItem(json,"data");
//			if(json_value->valueint==2)
//			{
//				printf("云端开锁命令！\r\n");
//				Sensor_Data->Water_state=2;	//饮水机状态置2-正常
//				beep_play(1);  				//蜂鸣器响一次，代表正常
//				printf("饮水机正常运行！");
//			}
//			if(json_value->valueint==0)
//			{
//				printf("云端关锁命令！\r\n");
//				Sensor_Data->Water_state=1; //饮水机状态置1-暂停
//				beep_play(2);  				//蜂鸣器响两次，代表暂停
//				printf("饮水机暂停运行！");
//			}
//			
//		}
//		if(strstr(json_value->valuestring,"water_normal")!=NULL)
//		{
//			json_value=cJSON_GetObjectItem(json,"data");
//			if(json_value->valueint==1)
//			{
//				Sensor_Data->Water_normal=1;//开温水
//			}
//			if(json_value->valueint==0)
//			{
//				Sensor_Data->Water_normal=0;//关温水
//			}
//			
//		}
//		if(strstr(json_value->valuestring,"water_hot")!=NULL)
//		{
//			json_value=cJSON_GetObjectItem(json,"data");
//			if(json_value->valueint==1)
//			{
//				Sensor_Data->Water_hot=1; //开热水
//			}
//			if(json_value->valueint==0)
//			{
//				Sensor_Data->Water_hot=0;//关热水
//			}
//			
//		}
//		
//	}
	if(strstr((const char *)RxBuf, (const char *)PING_REQ) != NULL)//心跳请求？
	{
		if(ESP8266_SendData(PING_RSP, strlen((const char *)PING_RSP)) < 0)//响应心跳
		{//发送失败
			printf("发送心跳包失败！\r\n");
		}
		else
		{
			printf("心跳包！\r\n");
		}
	}
			
	else if(strstr((const char *)RxBuf, (const char *)"\"tag\":\"Water_state\"") != NULL)//饮水机暂停/正常请求
	{
		printf("sadasdas");
		if((strstr((const char *)RxBuf, (const char *)"\"data\":2") != NULL))//饮水机正常运行
		{
			printf("云端开锁命令！\r\n");
			Sensor_Data->Water_state=2;	//饮水机状态置2-正常
			beep_play(1);  				//蜂鸣器响一次，代表正常
			printf("饮水机正常运行！");
		}
		else if((strstr((const char *)RxBuf, (const char *)"\"data\":0") != NULL))//饮水机暂停运行
		{
			printf("进入了第一个else if\n");
			printf("云端关锁命令！\r\n");
			Sensor_Data->Water_state=1; //饮水机状态置1-暂停
			beep_play(2);  				//蜂鸣器响两次，代表暂停
			printf("饮水机暂停运行！");
		}
		
	}
	else if((strstr((const char *)RxBuf, (const char *)"\"tag\":\"TempH_Water\"") != NULL))//下发了改变停止加热温度指令
	{
		if((strstr((const char *)RxBuf, (const char *)"\"data\":0") != NULL))
		{
			Sensor_Data->TempH_Water+=5;//加热温度加5
			Sensor_Flash(Sensor_Data);//写一次Flash
		}
		else if((strstr((const char *)RxBuf, (const char *)"\"data\":1") != NULL))
		{
			Sensor_Data->TempH_Water-=5;
			Sensor_Flash(Sensor_Data);//写一次Flash
		}
	}
	else if((strstr((const char *)RxBuf, (const char *)"\"tag\":\"TempL_Water\"") != NULL))//下发改变开始加热温度指令
	{
		if((strstr((const char *)RxBuf, (const char *)"\"data\":0") != NULL))
		{
			Sensor_Data->TempL_Water+=5;//加热温度加5
		}
		else if((strstr((const char *)RxBuf, (const char *)"\"data\":1") != NULL))
		{
			Sensor_Data->TempL_Water-=5;
		}
	}
		
	else if((strstr((const char *)RxBuf, (const char *)"\"tag\":\"water_normal\"") != NULL))//下发改变开始加热温度指令
	{
		if((strstr((const char *)RxBuf, (const char *)"\"data\":\"1\"") != NULL))
		{
			Sensor_Data->Water_normal=1;//开温水
		}
		else if((strstr((const char *)RxBuf, (const char *)"\"data\":\"0\"") != NULL))
		{
			Sensor_Data->Water_normal=0;//关温水
		}
	}
	
	else if((strstr((const char *)RxBuf, (const char *)"\"tag\":\"water_hot\"") != NULL))//下发改变开始加热温度指令
	{
		if((strstr((const char *)RxBuf, (const char *)"\"data\":1") != NULL))
		{
			Sensor_Data->Water_hot=1; //开热水
		}
		else if((strstr((const char *)RxBuf, (const char *)"\"data\":0") != NULL))
		{
			Sensor_Data->Water_hot=0;//关热水
		}
	}

	
}

extern SemaphoreHandle_t MutexSemaphore;	//互斥信号量

void wifi_receive_TASK(void)
{
	printf("wifi_receive_play_TASK Start\r\n");
	while(1)
	{
		xSemaphoreTake(MutexSemaphore,portMAX_DELAY);	//获取互斥信号量
		
		sprintf((char*)IpData,(const char*)ESP8266_GetIPD(200));//接收平台下发的数据，将数据打印到IpData中
		USER_DataAnalysisProcess((char *)IpData,&Sensor_Data);      //对云平台来的数据进行解析
		xSemaphoreGive(MutexSemaphore);					//释放信号量
		
		memset(IpData, 0x00, 128); //清空缓存，准备下次解析
		ESP8266_Clear();  //清空串口缓存，准备下次接收		
		vTaskDelay(10);
	}
}


