#ifndef __GET_SENSORS_DATATASK_h_
#define __GET_SENSORS_DATATASK_h_
#include "sys.h"
#define Range_Illuminance  2000
typedef struct
{	
	int Water_ID;		//饮水机ID，2001
	char campus_ID[32]; //电池ID，5678
	u8 Water_state;    //饮水机状态  0-复位  1-暂停  2-正常
	u8 Water_level;    //低水位-0  高水位-1
	int Illuminance;		//光照度
	u8 hour;           //饮水机时间
	u8 min;
	u8 sec;
	int GPS_position;		//GPS定位
	u8 Water_normal;		// 0-关温水  1-常温水 
	u8 Water_hot;			// 0-关热水  1-热水  
	u32 Water_Speed;		//饮水流量计
	int Water_source;		//水源水质
	int Water_drink;		//饮水水质
	u8 TempL_Water;			//水加热阈值   低于TH加热，高于TH停止加热
	u8 TempH_Water;			//水加热阈值   低于TH加热，高于TH停止加热
	u8 Temp1;				//常温温度
	u8 Temp2;				//加热温度
	char Water_breakdown[10];//设备故障   Error1-水位不正常
	char Water_breakdown1[10];//设备故障   Warning1-水质问题
	u8 Water_Plight;			//热饮水加热器指示灯  0-停止加热 1-加热
	u8 connect;			//网络否 1-连上了，0-断开了
}Sensor_Data_t;



void sensor_app_init(void);
void RFID_ID(void);  //RFID
void Get_Sensors_Data_TASK(Sensor_Data_t *Sensor_Data);
void Sensor_Flash(Sensor_Data_t *Sensor_Data);
int Flash_Read(char* dest,u8 start,u8 len,u8 shuzi);

#endif
