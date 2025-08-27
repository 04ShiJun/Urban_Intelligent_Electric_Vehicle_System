#include "stm32f10x.h"                  // Device header
#include "stmflash.h" 
//硬件驱动
#include "usart.h" 
//API
#include "Get_SensorData.h"
#include "DataMemory.h"
//C库
#include "string.h"
#include "stdlib.h"
#include <cJson.h>
int Parsestring(char *AData)
{
	int longer;
	int i;  //i 用于控制循环，longer用于获取字符串的大小
	int numz = 0;
	char *flag;
//解析出字符串中的数字 -- 指针实现
	longer = strlen(AData);
	flag = AData;
	for(i = 0 ; i < longer ; i++)
	{
		if((*flag >= '0')&&( *flag <= '9')) 
		{
			numz = numz*10 + *flag - '0';//这里是用字符的ASCLL码值进行比较，要减去0的ASCLL码值即为实际的数字
		}
		flag++;
	}
	//printf(" num = %d \r\n",numz);
	return numz;

}
 u8 flash_buf[APISIZE];		//要写入Flash数据的缓冲区
u8 datatemp[APISIZE];				//读flash存储的缓冲区

void Flash_ToString(char *buf,Flash_DataStream *FlashData,u8 i)
{
	memset(buf, 0, sizeof(buf));
	switch(FlashData[i].DataTpye)
	{
		case FLASHTYPE_BOOL:
			snprintf(buf, 48, "%d", *(_Bool *)FlashData[i].value);
		break;
		
		case FLASHTYPE_CHAR:
			snprintf(buf, 48, "%s", (char *)FlashData[i].value);
		break;
		
		case FLASHTYPE_UCHAR:
			snprintf(buf, 48, "%s", (unsigned char *)FlashData[i].value);
		break;
		
		case FLASHTYPE_SHORT:
			snprintf(buf, 48, "%d", *(short *)FlashData[i].value);
		break;	
		
		case FLASHTYPE_USHORT:
			snprintf(buf, 48, "%d", *(unsigned short *)FlashData[i].value);
		break;	
		
		case FLASHTYPE_INT:
			snprintf(buf, 48, "%d", *(int *)FlashData[i].value);
		break;
		
		case FLASHTYPE_UINT:
			snprintf(buf, 48, "%d", *(unsigned int *)FlashData[i].value);
		break;
		
		case FLASHTYPE_LONG:
			snprintf(buf, 48, "%ld", *(long *)FlashData[i].value);
		break;
		
		case FLASHTYPE_ULONG:
			snprintf(buf, 48, "%ld", *(unsigned long *)FlashData[i].value);
		break;
			
		case FLASHTYPE_FLOAT:
			snprintf(buf, 48, "%f", *(float *)FlashData[i].value);
		break;
		
		case FLASHTYPE_DOUBLE:
			snprintf(buf, 48, "%f", *(double *)FlashData[i].value);
		break;
	}
	
}

/*
功	 能： 保存数据到flash中
入口参数：u8 offset 地址偏移量-写入一次数据SIZE大小的倍数
		  char*DataName	 要写入的数据名字
		  int DataValue  写入整型的数据
*/
void Memory_WriteData(u8 offset,Flash_DataStream *FlashData,u8 count)
{
	char data_buf[64];
	
	memset((u8*)flash_buf,0,APISIZE);				//写之前清除缓存
	
	Flash_ToString(data_buf,FlashData,count);   		   //将相应类型转换为字符串
	
	snprintf((char*)flash_buf,APISIZE,"{\"Name\":\"%s\",\"data\":\"%s\"}",FlashData[count].name,data_buf);
	
	STMFLASH_Write(FLASH_SAVE_ADDR+(offset*APISIZE),(u16*)flash_buf,APISIZE);	//写flash	
	
	printf("写一次数据=%s\r\n",flash_buf);
}

/*
功	 能：读取flash中“整型”数据
入口参数：u8 offset 地址偏移量-读取一次数据SIZE大小的倍数
*/
int Memory_ReadIntData(u8 offset)
{
	int value;   					//读取数据的值
	char *AData;  					//获取有效数据
	memset(datatemp,0,sizeof(flash_buf));			//读之前清除缓存
	
	STMFLASH_Read(FLASH_SAVE_ADDR+(offset*APISIZE),(u16*)datatemp,sizeof(flash_buf));
	
    AData=strstr((const char*)datatemp,(const char*)"data");

    value=Parsestring(AData);
	
    printf("value=%d\r\n",value);
	return value;
}

//读char字符串类型数据
void Memory_ReadCharData(char*datavalue,u8 offset)
{
	cJSON *json;
	cJSON *jsonValue;
					//获取有效数据
	memset(datatemp,0,APISIZE);			//读之前清除缓存
	
	STMFLASH_Read(FLASH_SAVE_ADDR+(offset*APISIZE),(u16*)datatemp,APISIZE);
	json=cJSON_Parse((const char*)(datatemp));
	if(!json)
	{
		printf("Error before:[%s]\n\r",cJSON_GetErrorPtr());
	}
	else
	{
		jsonValue=cJSON_GetObjectItem(json,"data");
		sprintf((char*)datavalue,jsonValue->valuestring);
	}
	printf("value=%s\r\n",datavalue);
	cJSON_Delete(json);//释放内存
}

//读float类型数据
float Memory_ReadFloatData(u8 offset)
{
	const char* ValueTemp;
	char *temp; 
	float value;
	
	memset(datatemp,0,APISIZE);			//读之前清除缓存
	
	STMFLASH_Read(FLASH_SAVE_ADDR+(offset*APISIZE),(u16*)datatemp,APISIZE);
		
    ValueTemp=strstr((const char*)datatemp,(const char*)"data");
	
	value=strtof(ValueTemp,&temp);
	
	printf("ReadData=%f\r\n",value);
	
	return value;

}

double Memory_ReadDoubleData(u8 offset)
{
	const char* ValueTemp;
	char *temp; 
	double value;
	
	memset(datatemp,0,APISIZE);			//读之前清除缓存
	
	STMFLASH_Read(FLASH_SAVE_ADDR+(offset*APISIZE),(u16*)datatemp,APISIZE);
		
    ValueTemp=strstr((const char*)datatemp,(const char*)"data");
	
	value=strtof(ValueTemp,&temp);
	
	printf("ReadData=%f\r\n",value);
	return value;
}

//按数据流顺序依次写flash
//len-数据流长度  FlashData-结构体
void SendFlashData(u8 len,Flash_DataStream *FlashData)
{
	u8 write;
	
	for(write=0;write<len;write++)
	{
		Memory_WriteData(write,FlashData,write);
	}
	
	printf("写Flash完成！\r\n");
}

//按数据流依次读flash数据 0代表数据流第一个数据包
void ReadFlashData(void)
{
	//按顺序写一定要按顺序读	!
	Sensor_Data.Vehicle_ID=Memory_ReadIntData(0);	

	Memory_ReadCharData(Sensor_Data.Battery_ID,1);
	
//	Sensor_Data.GPS_position=Memory_ReadIntData(2);

//	Sensor_Data.Vehicle_condition=Memory_ReadIntData(3);

//	Sensor_Data.breakdown=Memory_ReadIntData(4);	
}


