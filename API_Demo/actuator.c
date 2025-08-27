//单片机头文件
#include "stm32f10x.h"                  // Device header

#include "Timer.h"
#include "beep.h"
#include "delay.h"
#include "led.h"
#include "my_usart.h"
#include "usart.h"

#include "Get_SensorData.h"
u16 count=0;

extern int Illuminancedata;

#define Range_Illuminance  Illuminancedata
void actuator_init(void)
{
	TIM3_PWM_Init(899,0);  	//马达PWM初始化
	Motor_Init();			//电机初始化，可正转反转
	Usart3_Init(115200);    //蓝牙串口3
	my_LED_Init();			//LED初始化
}

void actuator_run(void)
{
//	if(Sensor_Data.Vehicle_condition==1)
//	{
//		TIM_SetCompare2(TIM3,Sensor_Data.Control_speed/10);  //PB5,0-300变化，led0
//	}
//	if(Sensor_Data.Vehicle_condition==0)
//	{
//		TIM_SetCompare2(TIM3,899);  //PB5,0-300变化，led0
//	}
//	
//	if((Sensor_Data.Illuminance)<Range_Illuminance||(Sensor_Data.lighting)== 1 )  //光照度太低了
//	{	
//		PEout(6)=1; //开照明灯
//	}
//	if((Sensor_Data.Illuminance)>=Range_Illuminance&&Sensor_Data.lighting==0) 
//	{
//		PEout(6)=0; //熄照明灯
//	}
//	
//	if((Sensor_Data.turn_to)==0)  //没有转向
//	{
//		PEout(1)=0; //熄左转向灯
//		PEout(2)=0; //熄右转向灯
//	} 
//	if((Sensor_Data.turn_to)==1)  //左转向
//	{		
//		PEout(2)=0; //熄右转向灯
//		PEout(1)=1; //开左转向灯
//		delay_ms(700);
//		PEout(1)=0; //关左转向灯
//	    delay_ms(200);
//	}
//	if((Sensor_Data.turn_to)==2) //右转向
//	{
//		PEout(1)=0; //熄左转向灯
//		PEout(2)=1; //开右转向灯
//		delay_ms(700);
//		PEout(2)=0; //关右转向灯
//		delay_ms(200);
//	}
//	if(Sensor_Data.breakdown==1||Sensor_Data.Beep==1)
//	{
//		BEEP=1;	
//	}
//	if(Sensor_Data.breakdown==0&&Sensor_Data.Beep==0)
//	{
//		BEEP=0;
//	}

	if(++count>200)//每隔三秒发送一次数据
	{
//			printf("Enter Usrat_SendData\r\n\r\n");
			count=0;
			U3_printf("Vehicle_ID:%d\r\n",Sensor_Data.Vehicle_ID);  //蓝牙输出
			U3_printf("Battery_ID:%s\r\n",Sensor_Data.Battery_ID);
//			U3_printf("GPS_position:%d\r\n",Sensor_Data.GPS_position);
//			U3_printf("breakdown:%d\r\n",Sensor_Data.breakdown);
//			U3_printf("connect:%d\r\n",Sensor_Data.connect);
//			U3_printf("V_Star:%.1f\r\n",Sensor_Data.V_Star);
//			U3_printf("Temp_Star:%d\r\n",Sensor_Data.Temp_Star);
	}
}
