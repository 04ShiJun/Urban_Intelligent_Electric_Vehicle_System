//单片机头文件
#include "stm32f10x.h"
//OS
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

//网络设备
#include "net_device.h"

//协议
#include "onenet.h"
#include "fault.h"

//硬件驱动
#include "led.h"
#include "lcd.h"
#include "delay.h"
#include "key.h"
#include "usart.h"
#include "i2c.h"
#include "iwdg.h"
#include "stmflash.h"
#include "selfcheck.h"
#include "beep.h"
#include "MyRTC.h"

//API文件
#include "Get_SensorData.h"
#include "LCD_ShowData.h"
#include "local_key.h"
#include "actuator.h"
#include "DataMemory.h"

//C库
#include <string.h>


//看门狗任务
#define IWDG_TASK_PRIO		11
#define IWDG_STK_SIZE		64
TaskHandle_t IWDG_Task_Handler;
void IWDG_Task(void *pvParameters);

//串口任务
#define USART_TASK_PRIO		10
#define USART_STK_SIZE		256
TaskHandle_t USART_Task_Handler;
void USART_Task(void *pvParameters);

//心跳任务
#define STATUS_TASK_PRIO	9
#define STATUS_STK_SIZE		256
TaskHandle_t STATUS_Task_Handler;
void STATUS_Task(void *pvParameters);

//故障处理任务
#define FAULT_TASK_PRIO		8 //
#define FAULT_STK_SIZE		256
TaskHandle_t FAULT_Task_Handler;
void FAULT_Task(void *pvParameters);

//传感器任务
#define SENSOR_TASK_PRIO	7
#define SENSOR_STK_SIZE		256
TaskHandle_t SENSOR_Task_Handler;
void SENSOR_Task(void *pvParameters);

//数据发送任务
#define SEND_TASK_PRIO		6
#define SEND_STK_SIZE		1024
TaskHandle_t SEND_Task_Handler;
void SEND_Task(void *pvParameters);

//按键任务
#define KEY_TASK_PRIO		5
#define KEY_STK_SIZE		128
TaskHandle_t KEY_Task_Handler;
void KEY_Task(void *pvParameters);

//网络初始化任务
#define NET_TASK_PRIO		4 //
#define NET_STK_SIZE		512
TaskHandle_t NET_Task_Handler;
void NET_Task(void *pvParameters);

//数据反馈任务
#define DATA_TASK_PRIO		3 //
#define DATA_STK_SIZE		1024
TaskHandle_t DATA_Task_Handler;
void DATA_Task(void *pvParameters);

//flash存储任务
#define FLASH_TASK_PRIO		2 //
#define FLASH_STK_SIZE		128
TaskHandle_t FLASH_Task_Handler;
void FLASH_Task(void *pvParameters);


#define NET_COUNT		7 //错误计数

TimerHandle_t t1_Thdl;
extern ALTER_INFO alterInfo;

//数据流
DATA_STREAM dataStream[] = {
								{"Vehicle_ID", &Sensor_Data.Vehicle_ID, TYPE_INT, 1},
								{"Battery_ID", &Sensor_Data.Battery_ID, TYPE_UCHAR, 1},
//								{"Illuminance", &Sensor_Data.Illuminance, TYPE_INT, 1},
//								{"GPS_position", &Sensor_Data.GPS_position, TYPE_INT, 1},
//								{"Vehicle_condition",&Sensor_Data.Vehicle_condition, TYPE_INT, 1},
//								{"Control_speed",&Sensor_Data.Control_speed, TYPE_INT, 1},
//								{"I_Vehicle", &Sensor_Data.I_Vehicle, TYPE_FLOAT, 1},
//								{"V_Star", &Sensor_Data.V_Star, TYPE_FLOAT, 1},
//								{"V_work", &Sensor_Data.V_work, TYPE_FLOAT, 1},
//								{"V_Difference", &Sensor_Data.V_Difference, TYPE_FLOAT, 1},
//								{"Temp_work", &Sensor_Data.Temp_work, TYPE_INT, 1},
//								{"Temp_Difference", &Sensor_Data.Temp_Difference, TYPE_INT, 1},
//								{"humi", &Sensor_Data.humi, TYPE_FLOAT, 1},
//								{"breakdown", &Sensor_Data.breakdown, TYPE_INT, 1},
							};

unsigned char dataStreamLen = sizeof(dataStream) / sizeof(dataStream[0]);

							
Flash_DataStream FlashData[]=
{
	{"Vehicle_ID", &Sensor_Data.Vehicle_ID,FLASHTYPE_INT},
	{"Battery_ID", &Sensor_Data.Battery_ID,FLASHTYPE_UCHAR},
//	{"GPS_position", &Sensor_Data.GPS_position,FLASHTYPE_INT},
//	{"Vehicle_condition",&Sensor_Data.Vehicle_condition,FLASHTYPE_INT},
//	{"breakdown", &Sensor_Data.breakdown,FLASHTYPE_INT},
};
unsigned char dataflashStreamLen = sizeof(FlashData) / sizeof(FlashData[0]);

void Hardware_Init(void)
{
	Sensor_Data.Vehicle_ID=1234;  //本次
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);					//中断控制器分组设置
	
	uart_init(115200); 												//初始化串口   115200bps

	delay_init();													//systick初始化
	
	MyRTC_Init();													//RTC实时时钟
	
	key_board_exti_init();											//按键初始化
	
	BEEP_Init();													//蜂鸣器初始化	
	
	Senor_Init();                                                   //传感器初始化			重点需要完成部分
	
	LCD_Init();														//LCD初始化
	
	LCD_Chinese_Init();                                             //字库初始化
	
	LCD_ShowUI();													//LCD界面初始化			更改LCD显示函数
	
	actuator_init();                                                //执行器初始化			不同项目执行器不同，需要自己写
	
	Check_PowerOn(); 												//上电自检
	
	ReadFlashData();												//读flash				不同的项目定义的数据不一样，读的也就不一样
	
	if(RCC_GetFlagStatus(RCC_FLAG_IWDGRST) == SET) 								//如果是看门狗复位则提示
	{
		printf( "WARN:	IWDG Reboot\r\n");
		
		RCC_ClearFlag();														//清除看门狗复位标志位
		
		faultTypeReport = faultType = FAULT_REBOOT; 							//标记为重启错误
		
	}
	
	Iwdg_Init(4, 1250); 														//64分频，每秒625次，重载1250次，2s
	
	printf( "3.Hardware init OK\r\n");							//提示初始化完成

}


//软件定时器任务。定时检查网络状态，若持续超过设定时间无网络连接，则进行平台重连
void OS_TimerCallBack(TimerHandle_t xTimer)
{

	
	if(oneNetInfo.errCount >= NET_COUNT)							//如果发送错误计数达到7次
	{
		printf( "Tips:		Timer Check Err\r\n");					//网络设备复位
			
		checkInfo.NET_DEVICE_OK = 0;								//置设备未检测标志
			
		NET_DEVICE_ReConfig(0);										//设备初始化步骤设置为开始状态
			
		oneNetInfo.netWork = 0;										//网络断开
	}

}


int main(void)
{
	
	Hardware_Init();								//硬件初始化
	//创建应用任务
	portENTER_CRITICAL();
	xTaskCreate((TaskFunction_t)IWDG_Task,
								"IWDG",
								IWDG_STK_SIZE,
								NULL, 
								IWDG_TASK_PRIO, 
								(TaskHandle_t*)&IWDG_Task_Handler);
	
	xTaskCreate((TaskFunction_t)USART_Task,
								"USART",
								USART_STK_SIZE,
								NULL,
								USART_TASK_PRIO,
								(TaskHandle_t*)&USART_Task_Handler);
	
	xTaskCreate((TaskFunction_t)STATUS_Task,
								"STATUS",
								STATUS_STK_SIZE,
								NULL, 
								STATUS_TASK_PRIO,
								(TaskHandle_t*)&STATUS_Task_Handler);
	
	xTaskCreate((TaskFunction_t)FAULT_Task,
								"FAULT", 
								FAULT_STK_SIZE,
								NULL, 
								FAULT_TASK_PRIO, 
								(TaskHandle_t*)&FAULT_Task_Handler);
	
	xTaskCreate((TaskFunction_t)SENSOR_Task,
								"SENSOR",
								SENSOR_STK_SIZE, 
								NULL, 
								SENSOR_TASK_PRIO,
								(TaskHandle_t*)&SENSOR_Task_Handler);
	
	xTaskCreate((TaskFunction_t)SEND_Task,
								"SEND", 
								SEND_STK_SIZE,
								NULL, 
								SEND_TASK_PRIO, 
								(TaskHandle_t*)&SEND_Task_Handler);
	
	xTaskCreate((TaskFunction_t)KEY_Task,
								"KEY",
								KEY_STK_SIZE,
								NULL, 
								KEY_TASK_PRIO,
								(TaskHandle_t*)&KEY_Task_Handler);
	
	xTaskCreate((TaskFunction_t)NET_Task,
								"NET", 
								NET_STK_SIZE, 
								NULL, 
								NET_TASK_PRIO, 
								(TaskHandle_t*)&NET_Task_Handler);
	
	xTaskCreate((TaskFunction_t)DATA_Task,
								"DATA", 
								DATA_STK_SIZE,
								NULL,
								DATA_TASK_PRIO,
								(TaskHandle_t*)&DATA_Task_Handler);
	
	xTaskCreate((TaskFunction_t)FLASH_Task,
								"FLASH",
								FLASH_STK_SIZE,
								NULL, 
								FLASH_TASK_PRIO,
								(TaskHandle_t*)&FLASH_Task_Handler);
	//周期定时器,200系统时钟节拍
	t1_Thdl = xTimerCreate("Timer1", 200, pdTRUE, (void *)1, (TimerCallbackFunction_t)OS_TimerCallBack);//软件定时器
	xTimerStart(t1_Thdl, 1);				
	
	portEXIT_CRITICAL();//退出临界区
	
	printf( "4.FreeRTOSTASK-Start\r\n");		//提示任务开始执行
	
	vTaskStartScheduler();							//开始任务调度
	
	return 0;

}


//看门狗任务,清除看门狗
void IWDG_Task(void *pdata)
{
	
	while(1)
	{
		Iwdg_Feed(); 		//喂狗
		
		vTaskDelay(50); 	//挂起任务50ms
	
	}

}

//需要自己写的，这个是最多也是最重要的部分
//扫描按键是否按下，如果有按下，进行对应的处理
void KEY_Task(void *pdata)
{

	while(1)
	{
		//按键任务在key模块中的外部中断函数中
		actuator_run();			//执行器任务
		
		vTaskDelay(10); 								//挂起任务10ms
	}

}


//心跳任务,状态检测,发送心跳请求并等待心跳响应，若在设定时间内没有响应则会进行平台重连
void STATUS_Task(void *pdata)
{
	
	while(1)
	{
		
		OneNet_Status();
		
		vTaskDelay(4000);		//挂起任务4s
	}

}

//数据发送任务,上传传感器数据
void SEND_Task(void *pdata)
{

	while(1)
	{	
		
		OneNet_SendData(dataStreamLen);		//上传数据到平台
		
		vTaskDelay(3000);					//挂起任务3s
		
	}

}


//串口接收任务。在数据模式下时，等待APP结果返回,处理平台下发的命令
void USART_Task(void *pdata)
{
	
	unsigned char *dataPtr;														//数据指针
	
	while(1)
	{
		
		if(oneNetInfo.netWork && NET_DEVICE_Get_DataMode() == DEVICE_DATA_MODE)	//当有网络 且 在命令接收模式时
		{
			dataPtr = NET_DEVICE_GetIPD(0);										//不等待，获取平台下发的数据
			if(dataPtr != NULL)													//如果数据指针不为空，则代表收到了数据
			{
				OneNet_Event(dataPtr);        //数据处理函数
			}
		}
		vTaskDelay(2);														//挂起任务2ms
	
	}

}


//传感器数据采集任务。进行外接传感器的数据采集、读取、显示
void SENSOR_Task(void *pdata)
{
	
	while(1)
	{
		
		Senor_Data();				//获取传感器数据			不同模块对应的传感器不同，需要自己写
		
		LCD_ShowData();				//LCD显示数据			不同数据的显示排版也不一样，需要自己写
		
		vTaskDelay(100); 			//挂起任务100ms
	}

}


//数据反馈任务。这是平台下发指令后的反馈函数，透传模式的时候收到之后立即返回，非透传模式因为需要检索'>'符号，所以使用任务的方式来反馈。
void DATA_Task(void *pdata)
{
	
	while(1)
	{

		if(oneNetInfo.sendData == 1)		//如果数据反馈标志位被设置
		{
			oneNetInfo.sendData = OneNet_SendData(dataStreamLen);	//上传数据到平台
		}
		
		vTaskDelay(10);					//挂起任务10ms
	
	}

}


//故障处理任务。当发生网络错误、设备错误时，会标记对应标志位，然后集中进行处理,网络状态错误处理
void FAULT_Task(void *pdata)
{
	
	while(1)
	{
		if(faultType != FAULT_NONE)									//如果错误标志被设置
		{
			printf( "WARN:	Fault Process\r\n");
			Fault_Process();										//进入错误处理函数
		}
		
		vTaskDelay(10);											//挂起任务50ms
	
	}

}


//网络连接任务任务。会在心跳检测里边检测网络连接状态，如果有错，会标记状态，然后在这里进行重连网络连接、平台接入
void NET_Task(void *pdata)
{
	
	NET_DEVICE_IO_Init();													//网络设备IO初始化
	NET_DEVICE_Reset();														//网络设备复位
	NET_DEVICE_Set_DataMode(DEVICE_CMD_MODE);								//设置为命令收发模式(例如ESP8266要区分AT的返回还是平台下发数据的返回)
	NET_DEVICE_Init();
	
	
	while(1)
	{
		if(!oneNetInfo.netWork && (checkInfo.NET_DEVICE_OK == DEV_OK))		//当没有网络 且 网络模块检测到时
		{
			NET_DEVICE_Set_DataMode(DEVICE_CMD_MODE);						//设置为命令收发模式
			
			if(!NET_DEVICE_Init())			//初始化网络设备，能连入网络
			{
				printf( "Tips:	NetWork OK\r\n");
		
				oneNetInfo.netWork = 1;
				NET_DEVICE_Set_DataMode(DEVICE_DATA_MODE); //网络设备数据模式
				
				Send_DeviceKey(); //连接成功就发送设备鉴权！避免下载复位后被服务器踢掉后不能再重新鉴权
				
				BEEP1=0;          //网络连接成功，蜂鸣器响一下
				vTaskDelay(100); 
				BEEP1=1;
						
			}
		}
		
		if(checkInfo.NET_DEVICE_OK == DEV_ERR) 								//当网络设备未做检测
		{
			NET_DEVICE_Set_DataMode(DEVICE_CMD_MODE);						//设置为命令收发模式
			
			if(oneNetInfo.errCount >= NET_COUNT)
			{
				oneNetInfo.errCount = 0;
		
				NET_DEVICE_Reset();											//网络设备复位
			}
			
			if(!NET_DEVICE_Exist())											//网络设备检测
			{
				printf( "NET Device :Ok\r\n");
				checkInfo.NET_DEVICE_OK = DEV_OK;							//检测到网络设备，标记
				NET_DEVICE_Set_DataMode(DEVICE_DATA_MODE);					//设置为数据收发模式
			}
			else
				printf( "NET Device :Error\r\n");
		}
		
		vTaskDelay(5);													//挂起任务25ms
	
	}

}


//网络断开，自动保存数据到flash，每隔一定时间写一次flash，作为保存历史数据
void FLASH_Task(void *pdata)
{
    while(1)
    {
		
		SendFlashData(dataflashStreamLen,FlashData);
		vTaskDelay(20000);   									//挂起任务30s
    }
}
