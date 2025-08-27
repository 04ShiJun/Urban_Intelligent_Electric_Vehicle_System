#include "FreeRTOS.h"
#include "task.h"
#include "key1.h"
#include "user_app_playTask.h"
#include "Get_Sensors_DataTask.h"
#include "usart.h"
#include "led.h"
#include "beep.h"
int direction_mode=0;
int water_mode1=0;
int water_mode2=0;
void user_app_init(void)
{
	// KEY_Init();
	//EXTIX_Init();   //初始化外部中断按键输入 
	 key_init();
	
}
void user_app_play_TASK(Sensor_Data_t *Sensor_Data)  //动作全部在exti.c的中断函数中
{
	printf("user_app_play_TASK\r\n");
	  while(1)
  {
		keyType keyValueTemp = noneKey;			
		keyValueTemp=KEY_ScanTriggerOnce();	
		if(keyValueTemp != noneKey)
		printf("keyValueTemp = %d\r\n",keyValueTemp);	
		if(Sensor_Data->Water_state==2)		//饮水机正常状态
		{
			if(keyValueTemp==s106)//按下了s1键 -水位
			{
				direction_mode++;
				direction_mode%=3;
				printf("水位状态：%d",direction_mode);
				if(direction_mode==0)
				{
					Sensor_Data->Water_level=0;//水位正常
				}
				if(direction_mode==1)
				{
					Sensor_Data->Water_level=1;  //低水位
				}
				if(direction_mode==2)
				{
					Sensor_Data->Water_level=2;  //高水位
				}
			}
			if(keyValueTemp==s116)//按下了s5键 -水流量计
				{
					Sensor_Data->Water_Speed++;
				}
			if(keyValueTemp==s121)//按下了s9键 -出温水
				{
					water_mode1++;
					water_mode1%=2;
					
					if(water_mode1==1)
					{
						Sensor_Data->Water_normal=1;//开温水
						Sensor_Data->Water_hot=0;//关热水
						printf("温水\r\n");
					}
					if(water_mode1==0)
					{
						Sensor_Data->Water_normal=0;//关温水
					}
				}
			if(keyValueTemp==s120)//按下了s13键 -出热水 同时温水关
				{
					
					water_mode2++;
					water_mode2%=2;
					if(water_mode2==1)
					{
						Sensor_Data->Water_hot=1;//开热水
						Sensor_Data->Water_normal=0;//关温水
						printf("热水\r\n");
					}
					if(water_mode2==0)
					{
						Sensor_Data->Water_hot=0;//关热水
					}
				}
		}
		vTaskDelay(10);
	}
}

