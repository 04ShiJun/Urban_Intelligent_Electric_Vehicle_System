#ifndef __GET_SENSORDTATA_H_
#define __GET_SENSORDTATA_H_

typedef struct
{	
	int Vehicle_ID;							//车辆ID，1234
	char Battery_ID[32]; 					//电池ID，5678
	float Battery_V;							//电池电压
	float Battery_T;							//电池温度
	float Battery_Rest_Volume;				//电池剩余电量百分比
	int Light;								//上位机下发的指令
	int Light_State;						//灯光控制
	int Illuminance;						//光照强度，用来检查开远近光灯
	int Temp_MAX;							//电池温度最大阈值
	int Temp_Min;							//电池温度最小阈值
	int Battery_Min;						//电池最小电压比
	
//	int Illuminance;		//光照度
//	int GPS_position;			//GPS定位
//	int Vehicle_condition;		//车锁 1-开，0-关
//	int Control_speed;  //油门大小
//	u32 speed_Wheel;			//车轮速度
//	float I_Vehicle;			//车辆电流
//	float V_Star;			//启动前电压
//	float V_work;			//工作电压
//	float V_Difference;			//电压差值
//	int Temp_Star;			//启动前温度
//	int Temp_work;			//工作温度
//	int Temp_Difference;			//温度差值
//	float humi;                 //湿度
//	int breakdown;			//故障否 1-有，0-无
//	int lighting;			//亮灯否 1-亮，0-灭
//	int Beep;				//喇叭  1-响 ，0不响
//	int turn_to;			//转向否 1-转，0-不转，2右转
//	int connect;			//网络否 1-连上了，0-断开了
//	int exist;        //是否有人
}Sensor_Data_t;



extern Sensor_Data_t Sensor_Data;

void RFID_ID(void);
void  Senor_Init(void);
void Senor_Data(void);



#endif
