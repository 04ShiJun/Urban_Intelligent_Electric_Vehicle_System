#include "FreeRTOS.h"
#include "task.h"
#include "Get_Sensors_DataTask.h"
#include "dht11.h"
#include "adc.h"
#include "rc522.h" 
#include "lcd.h"
#include "lcd_app_playTask.h"
#include "led.h"
#include "ds18b20.h"
#include "Timer.h"
#include "String.h"	
#include "usart.h"	
#include "stdio.h"
#include "stdint.h"
#include "string.h"
#include "stmflash.h"
#include "text.h"
//传感器数据
  Sensor_Data_t Sensor_Data;
  Sensor_Data_t Last_Sensor_Data;
  int start=1;
  char RFID_status;
	uint8_t RxBuffer[4];
	
const u8 *TEXT_Buffer[12];


extern u8  TIM2CH1_CAPTURE_STA;		//输入捕获状态
extern u16	TIM2CH1_CAPTURE_VAL;	//输入捕获值
u32 get_Hall2_value(void )  //输入捕获霍尔开关
{
		u32 temp=0; 
		delay_ms(10);
		TIM_SetCompare1(TIM1,TIM_GetCapture1(TIM1)+1);
		if(TIM_GetCapture1(TIM1)==300)TIM_SetCompare1(TIM1,0);		 
		if(TIM2CH1_CAPTURE_STA&0X80)//成功捕获到了一次高电平
		{
			temp=TIM2CH1_CAPTURE_STA&0X3F;
			temp*=65536;					//溢出时间总和
			temp+=TIM2CH1_CAPTURE_VAL;		//得到总的高电平时间
		//	printf("HIGH:%d us\r\n",temp);	//打印总的高点平时间
 			TIM2CH1_CAPTURE_STA=0;			//开启下一次捕获
 		}
		return temp;
	
}

void Sensor_Flash(Sensor_Data_t *Sensor_Data)
{
	sprintf((char *)TEXT_Buffer,"%d%d",Sensor_Data->TempL_Water,Sensor_Data->TempH_Water);

	STMFLASH_Write(FLASH_SAVE_ADDR,(u16*)TEXT_Buffer,SIZE);	//发送数据到Flash
	
	printf("写入flash数据成功！\r\n");
	
}

/*
功能：读取写入flash内存中的数据
参数：dest-存放数据的字符变量，start-需要读取写入数据的起始位置，
	  len-读取的长度，是否要将字符串数据转换为整型数据 0-不转化，1-转化为整型
输出：要转为整型的数据   0-无输出
		"asdgasj1122"  Flash_Read(dest,2,2,0)  dest="dg"  
*/
int Flash_Read(char* dest,u8 start,u8 len,u8 shuzi)
{
	char datatemp[SIZE];
	
	STMFLASH_Read(FLASH_SAVE_ADDR,(u16*)datatemp,sizeof(dest));
	strncpy((char*)dest,(char*)(datatemp)+start,len);

	if(shuzi)
	{
		return atoi(dest);
	}
	else
		return 0;
}


void sensor_app_init(void)
{
	 	
	adc_gpio_init();//ADC_IO初始化
	adc_init();  //ADC初始化
	TIM5_Init(10000-1,7200-1);					//饮水机时钟
	DS18B20_Init();       //ds18b20温度初始化
	while(DHT11_Init())	//DHT11初始化	//DHT11初始化
	{		
		printf("DHT11_INIT error \r\n"); 
	}		
	printf("DHT11_INIT success \r\n");
	
	//tim3_cap_init(0XFFFF,72-1);//每计一个数1us   每溢出一次10ms
    TIM2_Cap_Init(0XFFFF,72-1);		//以1Mhz的频率计数。用于霍尔
}

char Card_ID[4];  //必须为全局变量，存在静态区，才可对地址操作。
void RFID_ID(void)  //RFID产品溯源
{
	PCD_Request(PICC_REQALL, RxBuffer);
    RFID_status=PCD_Anticoll(RxBuffer);
    sprintf(Card_ID,"%x%x%x%x",RxBuffer[0],RxBuffer[1],RxBuffer[2],RxBuffer[3]);
    if(RFID_status==PCD_OK)   			//寻找校园卡
	{
	  printf("ID=%s\r\n",Card_ID);
	}
}
	

extern u8  USART_RX_GPS[USART_REC_LEN];

void Get_Sensors_Data_TASK(Sensor_Data_t *Sensor_Data)
{	
	
	printf("Get_Sensors_Data_TASK Start\r\n");
	while(1)
 {		
	u8 temp,humi;
	 char Flash_Buf[5];
	Sensor_Data->Water_ID=2001;		//车辆ID，1234
	 
//	printf("%d\r\n",Flash_Read(Flash_Buf,0,2,1));
	 
	sscanf((const char *)USART_RX_GPS,"%9d",&(Sensor_Data->GPS_position));//取指定的字符长度
	
	Sensor_Data->Water_source=110*(5-read_adc_value(0x01)/read_adc_value(0x01));		//水源水质	
	
	Sensor_Data->Water_drink=50;//110*(5-read_adc_value(0x01)/read_adc_value(0x01));			//饮水水质
	
		
	DHT11_Read_Data(&temp,&humi);  //DHT11获取温度,湿度

	Sensor_Data->Temp1=temp;			//常温
	Sensor_Data->Temp2=DS18B20_Get_Temp()/10; //获获取热水温度

	  RC522_SPI_Init();//刷卡器的io初始化
	  PCD_Init();//刷卡器的电路初始化
	  RFID_ID();  //获取ID
	  
	  sprintf(Sensor_Data->campus_ID,"%x%x%x%x",RxBuffer[0],RxBuffer[1],RxBuffer[2],RxBuffer[3]);
	  
	  if(RFID_status==PCD_OK) //重新将冲突的引脚权交回LCD
	  {
		LCD_Init();
		font_init();	  
		lcd_app_darw_main();
	  }
//	  	int i=get_Hall2_value();
//		if(i!=0)
//		{
//			printf("higth:%d us\r\n",i);	//打印总的高点平时间
//		}
	 vTaskDelay(100);

 }
}


