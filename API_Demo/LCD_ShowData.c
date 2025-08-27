//单片机头文件
#include "stm32f10x.h"                  // Device header

//硬件驱动
#include "lcd.h"
#include "usart.h"
#include "malloc.h"
#include "sdio_sdcard.h"  
#include "w25qxx.h" 
#include "ff.h"  
#include "exfuns.h"   
#include "text.h"
#include "oneNet.h"
#include "MyRTC.h"
//API文件
#include "Get_SensorData.h"


extern Sensor_Data_t Last_Sensor_Data;

void LCD_Chinese_Init(void)
{
	u8 key;
	W25QXX_Init();				//初始化W25Q128
 	my_mem_init(SRAMIN);		//初始化内部内存池
	exfuns_init();				//为fatfs相关变量申请内存  
	f_mount(fs[0],"0:",1); 		//挂载SD卡 
 	f_mount(fs[1],"1:",1); 		//挂载FLASH.
	while(font_init()) 			//检查字库
	{
		printf("需要更新字库!\r\n");
		while(SD_Init());			//检SD卡
		key=update_font(20,110,16,"0:");//更新字库
		while(key)//更新失败		
		{			 		  
			printf("字库更新失败！");
		} 		         
	}
	printf("已有字库！\r\n");
}

void LCD_ShowUI(void)
{
     POINT_COLOR=RED;
     printf("lcddev_id:%04X",lcddev.id);//将LCD ID打印到lcd_id数组。
     LCD_Clear(WHITE);	

	 Show_Str(64,0,200,16,"智能电车",16,0);
	
	 POINT_COLOR=BLACK;
	Show_Str(0,16*1,200,16,"车辆ID：",16,0);				//车辆ID
	
	Show_Str(0,16*2,200,16,"电池ID：",16,0);				//电池ID
	
	Show_Str(0,16*3,200,16,"光照度：",16,0);				//光照度，判断附近是否有车
	
	Show_Str(0,16*4,200,16,"电池电压：",16,0);			//电池电压
//	
	Show_Str(0,16*5,200,16,"电池温度：",16,0);			//电池温度
//	
	Show_Str(0,16*6,200,16,"电量占比：",16,0);			//电池剩余电量
//	
	Show_Str(0,16*7,200,16,"灯光状态：",16,0);			//灯光状态，近，远，关
//	
//	Show_Str(0,16*8,200,16,"：",16,0);//出水状态
//	
//	Show_Str(0,16*9,200,16,"运行电压：",16,0);//饮水量
//	
//	Show_Str(0,16*10,200,16,"电压波动：",16,0);//水位状态

//	Show_Str(0,16*11,200,16,"启动温度：",16,0);//开始加热温度
//	
//	Show_Str(0,16*12,200,16,"运行温度：",16,0);//停止加热温度

//	Show_Str(0,16*13,200,16,"温度波动：",16,0);//故障警告
//	
//	Show_Str(0,16*14,200,16,"故障：",16,0);
//	
//	Show_Str(0,16*15,200,16,"车灯：",16,0);
//	
//	Show_Str(0,16*16,200,16,"转向：",16,0);
//	
	Show_Str(0,16*17,200,16,"网络：",16,0);
//	
//	Show_Str(0,16*18,200,16,"是否接近：",16,0);
////	
//	Show_Str(0,16*19,200,16,"湿度数据：",16,0);
	
	LCD_ShowString(130,16*2,200,16,16,"Time:  :  :");
}

void LCD_ShowData(void)
{
		MyRTC_ReadTime();
		LCD_ShowxNum(168,16*2,MyRTC_Time[3],2,16,0x80);
		LCD_ShowxNum(192,16*2,MyRTC_Time[4],2,16,0x80);
		LCD_ShowxNum(216,16*2,MyRTC_Time[5],2,16,0x80);

			//本车ID
		LCD_ShowxNum(60,16*1,(u32)Sensor_Data.Vehicle_ID,4,16,0x00);  //显示 数字

			//电池ID
		LCD_ShowString(60, 16*2, 64, 16, 16, (unsigned char*)Sensor_Data.Battery_ID);  //显示
	
			//光照度				
		LCD_ShowxNum(80,16*3,(u32)Sensor_Data.Illuminance,4,16,0x00);  //显示 数字
	
			//电池电压
		LCD_ShowxNum(80,16*4,(u32)Sensor_Data.Battery_V,1,16,0x00);  //显示 数字
//			
			//电池温度
		LCD_ShowxNum(80,16*5,(u32)Sensor_Data.Battery_T,1,16,0x00);  //显示 数字			
			
			//电量占比
		LCD_ShowxNum(80,16*6,(u32)Sensor_Data.Battery_Rest_Volume,1,16,0x00);  //显示 数字实际
		
			//灯光状态
		LCD_Fill(80, 16*7, 96, 16*8, GRAY);                   //擦除上一次的				
		if(Sensor_Data.Light==1)//zhuoyou
			Show_Str(80,7*16,200,16,"近",16,0);
		if(Sensor_Data.Light==2)
			Show_Str(80,7*16,200,16,"远",16,0);
		if(Sensor_Data.Light==0)
			Show_Str(80,7*16,200,16,"关",16,0);
//		LCD_ShowxNum(160,16*6,(u32)Sensor_Data.Light_State,4,16,0x00);  //显示 数字设置
//	
//			//车辆电流
//		LCD_ShowFloat(80,16*7,16,(float)Sensor_Data.I_Vehicle,1,1);  //显示 数字

//			//启动电压
//		LCD_ShowFloat(80,16*8,16,(float)Sensor_Data.V_Star,1,1);
//			
//			//运行电压
//		LCD_ShowFloat(80,16*9,16,(float)Sensor_Data.V_work,1,1);
//			
//			//电压波动
//		LCD_ShowFloat(80,16*10,16,(float)Sensor_Data.V_Difference,1,1);
//			
//			//启动温度
//		LCD_ShowxNum(80,16*11,(u32)Sensor_Data.Temp_Star,2,16,0x00);  //显示 数字
//			
//			//运行温度
//		LCD_ShowxNum(80,16*12,(u32)Sensor_Data.Temp_work,2,16,0x00);  //显示 数字
//			
//			//温度波动
//		LCD_ShowxNum(80,16*13,(u32)Sensor_Data.Temp_Difference,2,16,0x00);  //显示 数字
//			
//			//湿度
//		LCD_ShowFloat(80,16*19 - 1,16,(float)Sensor_Data.humi,2,2);
//			
//			//接近
//		LCD_ShowxNum(80,16*18,(u32)Sensor_Data.exist,4,16,0x00);  //显示 数字
//			
//			//故障
//		if(Sensor_Data.breakdown)
//		LCD_Fill(80, 16*14, 96, 16*15, RED);                   //填充单色
//		else
//		LCD_Fill(80, 16*14, 96, 16*15, GREEN);                   //填充单色
//		
//			//车灯
//		if(Sensor_Data.lighting)
//		LCD_Fill(80, 16*15, 96, 16*16, YELLOW);                   //亮黄
//		else
//		LCD_Fill(80, 16*15, 96, 16*16, BLACK);                   //黑色

//			
//			//转向 
//		LCD_Fill(80, 16*16, 96, 16*18, GRAY);                   //擦除上一次的				
//		if(Sensor_Data.turn_to==1)//zhuoyou
//			Show_Str(80,16*16,200,16,"左",16,0);
//		if(Sensor_Data.turn_to==2)
//			Show_Str(80,16*16,200,16,"右",16,0);
//		if(Sensor_Data.turn_to==0)
//			Show_Str(80,16*16,200,16,"正",16,0);
//			
			//网络
		if(oneNetInfo.netWork)
		{
			LCD_Fill(80, 16*17, 96, 16*18, GREEN);                   //填充单色
		}
		
		else
		{
			LCD_Fill(80, 16*17, 96, 16*18, BLACK);                   //填充单色
		}  

 }



