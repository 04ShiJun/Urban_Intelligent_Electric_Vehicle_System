//单片机头文件
#include "stm32f10x.h"                  // Device header
#include "FreeRTOS.h"
#include "task.h"
//硬件驱动
#include "dht11.h"
#include "adc.h"
#include "rc522.h" 
#include "ds18b20.h"
#include "I2C.h"
#include "gy30.h"
#include "Timer.h"
#include "usart.h"
//API
#include "Get_SensorData.h"

char Card_ID[4];  //必须为全局变量，存在静态区，才可对地址操作。
uint8_t RxBuffer[4];
char RFID_status;
extern u8  USART_RX_GPS[USART_REC_LEN]; 

void RFID_ID(void)  //RFID产品溯源
{
//	printf("Enter RFID_ID\r\n\r\n");
	PCD_Request(PICC_REQALL, RxBuffer);
    RFID_status=PCD_Anticoll(RxBuffer);
    if(RFID_status==PCD_OK)   			//寻找ID卡
	{
	  sprintf(Card_ID,"%x%x%x%x",RxBuffer[0],RxBuffer[1],RxBuffer[2],RxBuffer[3]);
	  sprintf(Sensor_Data.Battery_ID,Card_ID);
	  printf("ID=%s\r\n",Card_ID);
	}
}

void  Senor_Init(void)
{
	adc_gpio_init();	//ADC_IO初始化
	ADCx_Init(ADC1,0);//ADC1初始化
	
	DHT11_Init();     //温湿度初始化
//	DS18B20_Init();       //ds18b20温度初始化
	IIC_Init();			//I2C初始化
	GY30_Init();		//光照模块初始化
	RC522_SPI_Init();//刷卡器的io初始化
	PCD_Init();//刷卡器的电路初始化	
}


void Senor_Data(void)
{
	u8 temp = 0,humi = 0;
	//Sensor_Data.Illuminance=10240000/(1.1*ADCx_GetValue(ADC1,ADC_Channel_10))-2500;
	
//	sscanf((const char *)USART_RX_GPS,"%9d",&(Sensor_Data.GPS_position));
	
//	if(Sensor_Data.Vehicle_condition)  //如果开锁状态，测工作电压的电流
//	{ 
//		Sensor_Data.V_Star=0;
//		Sensor_Data.I_Vehicle=Sensor_Data.V_work/5;			//车辆电流
//	}
//	
//	else
//	{
//		Sensor_Data.V_work=0;
//		Sensor_Data.I_Vehicle=Sensor_Data.V_Star/5;			//车辆电流
//	}
//	
//	if(Sensor_Data.Vehicle_condition)     //如果开锁状态，测工作电压
//	{
//		Sensor_Data.V_Star=0;
//		Sensor_Data.V_work=ADCx_GetValue(ADC1,ADC_Channel_1)*(3.3/4096);			//工作电压	
//	  Sensor_Data.V_Difference=Sensor_Data.V_work-Sensor_Data.V_Star;			//电压差值
//		
//	}
//	
//	else
//	{
//		Sensor_Data.V_work=0;
//		Sensor_Data.V_Star = ADCx_GetValue(ADC1,ADC_Channel_1)*(3.3/4096);		//启动前电压	
//		Sensor_Data.V_Difference=Sensor_Data.V_Star-Sensor_Data.V_work;			//电压差值
//	}	
//	 Sensor_Data.V_Difference=Sensor_Data.V_Star-Sensor_Data.V_work;			//电压差值
	
	portENTER_CRITICAL();//进入临界区
	DHT11_Read_Data(&temp,&humi);  //DHT11获取温度
	
	if(!GY30_GetValue())     //获取光照强度  一定要放入临界区，软件I2C不能被打断
	{
		Sensor_Data.Illuminance= gy30Info.lightVal;
	}
	
//	if(temp)
//		Sensor_Data.Temp_work=temp;
//	if(humi)
//		Sensor_Data.humi=humi;      //湿度百分比
	
	
	portEXIT_CRITICAL();//退出临界区
	

	
//	if(Sensor_Data.Vehicle_condition)//开锁时，测工作温度	
//	{
//		if(temp)
//			Sensor_Data.Temp_work=temp;			//工作温度

//		Sensor_Data.Temp_Difference=Sensor_Data.Temp_work-Sensor_Data.Temp_Star;			//温度差值	
//	}
//	
//	else
//	{
//		if(temp)
//			Sensor_Data.Temp_Star=temp;			//启动前温度
//		Sensor_Data.Temp_Difference=Sensor_Data.Temp_Star-Sensor_Data.Temp_work;			//温度差值			
//	}
	
//	Sensor_Data.Control_speed = ADCx_GetValue(ADC1,ADC_Channel_10);

	RFID_ID();  //获取ID
}
