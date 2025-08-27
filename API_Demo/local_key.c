//单片机头文件
#include "stm32f10x.h"                  // Device header

#include "usart.h"
#include "key.h"
#include "beep.h"

//API
#include "Get_SensorData.h"
extern u8 key_value;
int direction_model=0;
int light_model=0;
u8 breakdown_mode=0;
u8 beep_mode=0;
void Local_Key(void)
{
	if(key_value==1)//按下了s1键 
	{
		printf("key_value=%d\r\n",key_value);
//		breakdown_mode++;
//		if(breakdown_mode==1)
//		{
//			Sensor_Data.breakdown=1;    //车辆故障
//		}
//		if(breakdown_mode==2)
//		{
//			Sensor_Data.breakdown=0;
//			breakdown_mode=0;
//		}
	}
	if(key_value==2)//按下了s2键 -车灯
	{   
		printf("key_value=%d\r\n",key_value);
//		 light_model++;
//		if(light_model==1)
//		{
//			Sensor_Data.lighting=1;//开
//		}
//		if(light_model==2)
//		{
//			Sensor_Data.lighting=0;//关
//			light_model=0;	
//		}					
	}
	if(key_value==3)//按下了s3键 -转向
	{
		printf("key_value=%d\r\n",key_value);
//		direction_model++;
//		direction_model=direction_model%3;
//		if(direction_model==0)
//		{
//			Sensor_Data.turn_to=0;			//转向否 1-转，0-不转，2右转
//		}
//		if(direction_model==1)
//		{
//			Sensor_Data.turn_to=1;			//转向否 1-转，0-不转，2右转
//		}
//		if(direction_model==2)
//		{
//			Sensor_Data.turn_to=2;			//转向否 1-转，0-不转，2右转
//		}
	}
	if(key_value==4)//按下了s4键 -蜂鸣器 
	{
		printf("key_value=%d\r\n",key_value);
//		beep_mode++;
//		if(beep_mode==1)
//		{
//			Sensor_Data.Beep=1;
//		}
//		if(beep_mode==2)
//		{
//			beep_mode=0;
//			Sensor_Data.Beep=0;
//		}
		
	}
}
