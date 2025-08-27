//单片机头文件
#include "stm32f10x.h"

//网络设备
#include "net_device.h"

//协议文件
#include "onenet.h"

//硬件驱动
#include "usart.h"
#include "delay.h"
#include "led.h"
#include "beep.h"
#include "sht20.h"
#include "adxl345.h"
#include "gy30.h"
#include "fault.h"
#include "iwdg.h"
#include "hwtimer.h"
#include "selfcheck.h"
#include "MyRTC.h"
//API
#include "Get_SensorData.h"

//C库
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <cJson.h>



ONETNET_INFO oneNetInfo = {"", "", SERVER_IP, SERVER_PORT, 0, 0, 0, 0};
extern DATA_STREAM dataStream[];



/*
************************************************************
*	函数名称：	OneNet_toString
*
*	函数功能：	将数值转为字符串
*
*	入口参数：	dataStream：数据流
*				buf：转换后的缓存
*				pos：数据流中的哪个数据
*
*	返回参数：	无
*
*	说明：		
************************************************************
*/
void OneNet_toString(DATA_STREAM *dataStream, char *buf, unsigned short pos)
{
	
	memset(buf, 0, 48);

	switch((unsigned char)dataStream[pos].dataType)
	{
		case TYPE_BOOL:
			snprintf(buf, 48, "%d", *(_Bool *)dataStream[pos].data);
		break;
		
		case TYPE_CHAR:
			snprintf(buf, 48, "%s", (char *)dataStream[pos].data);
		break;
		
		case TYPE_UCHAR:
			snprintf(buf, 48, "%s", (unsigned char *)dataStream[pos].data);
		break;
		
		case TYPE_SHORT:
			snprintf(buf, 48, "%d", *(short *)dataStream[pos].data);
		break;
		
		case TYPE_USHORT:
			snprintf(buf, 48, "%d", *(unsigned short *)dataStream[pos].data);
		break;
		
		case TYPE_INT:
			snprintf(buf, 48, "%d", *(int *)dataStream[pos].data);
		break;
		
		case TYPE_UINT:
			snprintf(buf, 48, "%d", *(unsigned int *)dataStream[pos].data);
		break;
		
		case TYPE_LONG:
			snprintf(buf, 48, "%ld", *(long *)dataStream[pos].data);
		break;
		
		case TYPE_ULONG:
			snprintf(buf, 48, "%ld", *(unsigned long *)dataStream[pos].data);
		break;
			
		case TYPE_FLOAT:
			snprintf(buf, 48, "%f", *(float *)dataStream[pos].data);
		break;
		
		case TYPE_DOUBLE:
			snprintf(buf, 48, "%f", *(double *)dataStream[pos].data);
		break;
		
		case TYPE_GPS:
			snprintf(buf, 48, "{\"lon\":%s,\"lat\":%s}", (char *)dataStream[pos].data, (char *)dataStream[pos].data + 16);
		break;
	}

}

/*
************************************************************
*	函数名称：	OneNet_Load_DataStream
*
*	函数功能：	数据流封装
*
*	入口参数：	type：发送数据的格式
*				send_buf：发送缓存指针
*				len：发送数据流的个数
*
*	返回参数：	无
*
*	说明：		封装数据流格式
************************************************************
*/
void OneNet_Load_DataStream(unsigned char type, char *send_buf, unsigned char len)
{
	
	unsigned char count = 0;
	char stream_buf[96];
	char data_buf[48];
	char *ptr = send_buf;
		
	printf( "Tips:	OneNet_SendData->APP\r\n");
	
	strncpy(send_buf, "", 1);//头部
	for(; count < len; count++)
	{
		if(dataStream[count].flag) //如果使能发送标志位
		{
			memset(stream_buf, 0, sizeof(stream_buf));

			OneNet_toString(dataStream, data_buf, count);//选择要打印的类型
			
			snprintf(stream_buf, sizeof(stream_buf), "{\"sensor_tag\":\"%s\",\"value\":\"%s\"}\n", dataStream[count].name, data_buf);

			strncat(send_buf, stream_buf, strlen(stream_buf));
		}
	}
		while(*ptr != '\0')					//找到结束符
			ptr++;
		*(--ptr) = '\0';					//将最后的','替换为结束符

		strncat(send_buf, "", 1);//尾部
}

/*
************************************************************
*	函数名称：	OneNet_SendData
*
*	函数功能：	上传数据到平台
*
*	入口参数：	type：发送数据的格式
*
*	返回参数：	无
*
*	说明：		这里需要更改为自己想要上传的数据，依照格式填写
************************************************************
*/
_Bool OneNet_SendData(unsigned char len)
{
	char streams[1024];
	
	if(!oneNetInfo.netWork || NET_DEVICE_Get_DataMode() != DEVICE_DATA_MODE)
		return 1;
	
	NET_DEVICE_Set_DataMode(DEVICE_CMD_MODE);
	
	memset(streams, 0, sizeof(streams));
	
	OneNet_Load_DataStream(3, streams, len);//封装数据流
		
	NET_DEVICE_SendData((unsigned char *)streams, strlen(streams));

	faultTypeReport = FAULT_NONE; //发送之后清除标记
	
	NET_DEVICE_Set_DataMode(DEVICE_DATA_MODE);
	
	return 0;
	
}

_Bool Send_DeviceKey(void)//发送设备鉴权
{
	char sendBuf[128];
	if(!oneNetInfo.netWork || NET_DEVICE_Get_DataMode() != DEVICE_DATA_MODE)
		return 1;
	NET_DEVICE_Set_DataMode(DEVICE_CMD_MODE);
	memset(sendBuf, 0, sizeof(sendBuf));

	snprintf(sendBuf, sizeof(sendBuf),"{\"tag\":\"002\"}");//发送设备tag，鉴权
	
	NET_DEVICE_SendData((unsigned char *)sendBuf,strlen(sendBuf));
	
	NET_DEVICE_Set_DataMode(DEVICE_DATA_MODE);
	return 0;
	
}

/*
************************************************************
*	函数名称：	OneNet_Status
*
*	函数功能：	连接状态检查
*
*	入口参数：	无
*
*	返回参数：	无
*
*	说明：		
************************************************************
*/
void OneNet_Status(void)
{
	
	unsigned char errType = 0;
	
	if(!oneNetInfo.netWork || NET_DEVICE_Get_DataMode() != DEVICE_DATA_MODE)	//如果网络为连接 或 不为数据收发模式
		return;
	
	NET_DEVICE_Set_DataMode(DEVICE_CMD_MODE);									//设置为心跳收发模式
	
	errType = NET_DEVICE_Check();
	
	if(errType == CHECK_CLOSED || errType == CHECK_GOT_IP)
	{
		faultTypeReport = faultType = FAULT_EDP;								//标记为协议错误
		
		oneNetInfo.errCount++;
	}
	else if(errType == CHECK_NO_DEVICE)
	{
		faultTypeReport = faultType = FAULT_NODEVICE;							//标记为设备错误
		
		oneNetInfo.errCount++;
	}
	else
	{
		faultTypeReport = faultType = FAULT_NONE;								//无错误
	}
	
	NET_DEVICE_ClrData();														//情况缓存
	
	NET_DEVICE_Set_DataMode(DEVICE_DATA_MODE);									//设置为数据收发模式
	
	

}

/*
*	函数名称：	OneNet_Event
*	函数功能：	平台返回数据检测
*	入口参数：	dataPtr：平台返回的数据
*/
int Illuminancedata;
int TempMax;
uint32_t time_Cnt;
void OneNet_Event(unsigned char *dataPtr)
{
	cJSON *json;
	cJSON *json_string;
	cJSON *json_value;
	uint32_t value;    //获取value值
	json=cJSON_Parse((const char*)dataPtr);	
	if(!json)
	{
		//printf("Error before:[%s]\n\r",cJSON_GetErrorPtr());
	}
	else
	{	
		/* 获取相应key的value */
		json_string=cJSON_GetObjectItem(json,"tag");
		json_value=cJSON_GetObjectItem(json,"data");
		
		sscanf(json_value->valuestring,"%d",&value);//将json_value->valuestring字符串转化为为指定长度的整型数值
		
		printf("tag:%s\r\n",json_string->valuestring);
		printf("data:%d\r\n",value);
		
		
//		if(strstr(json_string->valuestring,"value_name_0")!=NULL)		
//		{
//			//如果不同的value有不同的操作，则对其进行if语句判断
//			if(value == 1)
//			{
//				printf("显示对应的指令\r\n");
//				//给传感器数据结构体Sensor_Data.value_name_0赋值
//				//执行操作，简单的
//			}
//			else if(value == 2)
//			{
//				//同上
//			}
//		}
		
//		if(strstr(json_string->valuestring,"Vehicle_condition")!=NULL)
//		{
//			if(value==1)
//			{
//				printf("开锁命令！\r\n");
//				Sensor_Data.Vehicle_condition=1;
//				BEEP1=0;       //蜂鸣器响0.2s，代表开锁
//				delay_ms(200);
//				BEEP1=1;
//			}
//			else if (value==0)
//			{
//				printf("关锁命令！\r\n");
//				Sensor_Data.Vehicle_condition=0;
//				BEEP1=0;       //蜂鸣器响0.1s，代表开锁
//				delay_ms(100);
//				BEEP1=1;
//				delay_ms(100);
//				BEEP1=0;       //蜂鸣器响0.1s，代表开锁
//				delay_ms(100);
//				BEEP1=1;
//			}

//		}
		
		
//		if(strstr(json_string->valuestring,"value_name_1")!=NULL)
//		{
//			//如果是直接赋值的值，像温度阈值之类的，本地定义变量对其进行赋值
//			
//		}
		
		
		
		if(strstr(json_string->valuestring,"SetIlluminationMax")!=NULL)//设置光照度阈值
		{
			Illuminancedata=value;
			printf("光照阈值：%d\r\n",Illuminancedata);
		}
		if(strstr(json_string->valuestring,"SetTempMax")!=NULL)//设置温度阈值
		{
			TempMax=value;
			printf("温度阈值：%d\r\n",TempMax);
		}
		if(strstr(json_string->valuestring,"Time")!=NULL)
		{
			MyRTC_GetTime(value);  //获取时间戳
			printf("时间戳：%d\r\n",value);
			BEEP1=0;
			delay_ms(150);
			BEEP1=1;
		}
	}
	
	cJSON_Delete(json); //一定记得释放内存,否则几次之后就会出错！

	NET_DEVICE_ClrData();  //清空接收缓存

}
