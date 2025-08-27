#ifndef __WIFI_APP_PLAYTASK_H
#define __WIFI_APP_PLAYTASK_H			   
#include "sys.h" 
#include "Get_Sensors_DataTask.h"

#define PING_REQ "$#AT#\r"//心跳请求
#define PING_RSP "$OK##\r"//心跳响应

  


void wifi_app_init(Sensor_Data_t *Sensor_Data);
void wifi_connect(Sensor_Data_t *Sensor_Data);
void wifi_app_play_TASK(Sensor_Data_t *Sensor_Data);
int8_t ESP8266_SendSensor(char *TimeStr,Sensor_Data_t *Sensor_Data);

#endif

