#include "FreeRTOS.h"
#include "task.h"
#include "actuator_app_playTask.h"
#include "gpio.h"
#include "Timer.h"
#include "led.h"
#include "my_usart.h"
#include "beep.h"
#include "delay.h"
#include "Get_Sensors_DataTask.h"


void actuator_app_init(void)
{
	TIM3_PWM_Init(899,0);  	//马达PWM初始化
	Motor_Init();			//电机初始化，可正转反转
	Usart2_Init(115200);  	//蓝牙串口初始化
	my_LED_Init();
}


void actuator_app_play_TASK(Sensor_Data_t *Sensor_Data)  
{
	u8 count=0;
	printf("actuator_app_play_TASK Start\r\n");
	while(1)
	{
		if(Sensor_Data->Water_state==2)		//饮水机正常状态
		{
			if(Sensor_Data->Water_level==1)  //低水位，电机自驱动
			{
				TIM_SetCompare2(TIM3,450);  //PB5,0-900变化，led0
			}
			if(Sensor_Data->Water_level==0||Sensor_Data->Water_level==2)
			{
				TIM_SetCompare2(TIM3,900);	//关电机
			}
			if(Sensor_Data->Water_level==1||Sensor_Data->Water_level==2)//水位不正常发出警告
			{
				sprintf((Sensor_Data->Water_breakdown),"Error1");
				BEEP=1;
				delay_xms(400);
				BEEP=0;
				delay_xms(600);
			}
			if(Sensor_Data->Water_level==0)
			{
				sprintf((Sensor_Data->Water_breakdown),"Normal");
			}
			
			
			if(Sensor_Data->Water_drink>100)//水质大于100发出警告
			{
				sprintf((Sensor_Data->Water_breakdown1),"Warning1");
				BEEP=1;
				delay_xms(100);
				BEEP=0;
				delay_xms(900);
				
			}
			else if(Sensor_Data->Water_drink<100)
			{
				sprintf((Sensor_Data->Water_breakdown1),"Normal");
			}
			
			
			if(Sensor_Data->Temp2<Sensor_Data->TempL_Water)
			{
				my_LED3=1;			//饮水器加热指示灯-红灯  PE6
				Sensor_Data->Water_Plight=1;
			}			
			else if(Sensor_Data->Temp2>Sensor_Data->TempH_Water)
			{
				my_LED3=0; //熄指示灯灯
				Sensor_Data->Water_Plight=0;
			}
			
			if((Sensor_Data->Water_hot)==0&&Sensor_Data->Water_normal==0)  //没有出水
			{
				my_LED1=0; //熄温水黄灯  PE1
				my_LED2=0; //熄热水红灯	 PE2
			} 
			if((Sensor_Data->Water_normal)==1)  //开温水
			{
				my_LED1=1; //开温水
				my_LED2=0; //关热水
				Sensor_Data->Water_Speed++;    //出水时水流量自动加
			}
			if((Sensor_Data->Water_hot)==1) //开热水
			{
				my_LED2=1; //开热水
				my_LED1=0; //关温水
				Sensor_Data->Water_Speed++;    //出水时水流量自动加
			}
		}
		else  // 饮水机暂停
		{
			TIM_SetCompare2(TIM3,900);	//关电机
			Sensor_Data->Water_hot=0;
			Sensor_Data->Water_normal=0;
			my_LED2=0; //熄热水红灯	 PE2
			my_LED1=0; //关温水
		}
		if(++count>30)//每隔三秒发送一次数据
		{
			count=0;
			U2_printf("饮水机ID:%d\r\n",Sensor_Data->Water_ID);  //蓝牙输出
			U2_printf("校园卡ID:%s\r\n",Sensor_Data->campus_ID);
			U2_printf("饮水量:%d\r\n",Sensor_Data->Water_Speed);
			U2_printf("水位状态:%s\r\n",Sensor_Data->Water_breakdown);
			U2_printf("水质状况:%s\r\n",Sensor_Data->Water_breakdown1);
			U2_printf("饮水机时间:%d:%d:%d\r\n",Sensor_Data->hour,Sensor_Data->min,Sensor_Data->sec);
			U2_printf("热水温度:%d\r\n",Sensor_Data->Temp2);
		}
		vTaskDelay(10);
	}
	
}

