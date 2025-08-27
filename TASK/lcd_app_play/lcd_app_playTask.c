#include "FreeRTOS.h"
#include "task.h"
#include "delay.h"
#include "lcd_app_playTask.h"
#include "lcd.h"
#include "Get_Sensors_DataTask.h"
#include "usart.h"
#include "malloc.h"
#include "sdio_sdcard.h"  
#include "w25qxx.h"    
#include "ff.h"  
#include "exfuns.h"   
#include "text.h"
#include "Timer.h"
u8 lcd_data[12];			//存放LCD ID字符串
extern Sensor_Data_t Last_Sensor_Data;
extern 	char usernumber[32] ;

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
void lcd_app_darw_main(void )
{

     POINT_COLOR=RED;
     printf("lcddev_id:%04X",lcddev.id);//将LCD ID打印到lcd_id数组。
     LCD_Clear(WHITE);	

	 Show_Str(48,0,200,24,"热饮水机",24,0);
	
	 POINT_COLOR=BLACK;
	Show_Str(0,16*2,200,16,"本地时间：",16,0);//本地时间
	
	Show_Str(0,16*3,200,16,"饮水机ID：",16,0);//饮水机ID
	
	Show_Str(0,16*4,200,16,"饮水机状态：",16,0);//饮水机状态
	
	Show_Str(0,16*5,200,16,"校园卡ID：",16,0);//校园卡ID
	
	Show_Str(0,16*6,200,16,"常温温度：",16,0);//水温
	
	Show_Str(0,16*7,200,16,"热水温度：",16,0);//水温
	
	Show_Str(0,16*8,200,16,"水质：",16,0);//水质
	
	Show_Str(0,16*9,200,16,"出水状态：",16,0);//出水状态
	
	Show_Str(0,16*10,200,16,"饮水量：",16,0);//饮水量
	
	Show_Str(0,16*11,200,16,"水位状态：",16,0);//水位状态

	Show_Str(0,16*12,200,16,"开始加热温度：",16,0);//开始加热温度
	
	Show_Str(0,16*13,200,16,"停止加热温度：",16,0);//停止加热温度

	Show_Str(0,16*14,200,16,"故障警告：",16,0);//故障警告
	
	Show_Str(0,16*15,200,16,"网络：",16,0);//网络
  }



 ///////////////////////LCD数据刷新///////////////////////////

void lcd_app_play_TASK(Sensor_Data_t *Sensor_Data)
	{
		printf("lcd_app_play_TASK\r\n");
	while(1)
	{
			
				//本地时间
		  LCD_ShowString(80,16*2,64,16,16,"  :  :  ");
	      LCD_ShowxNum(80,16*2,Sensor_Data->hour,2,16,0x80);  //显示小时
		  LCD_ShowxNum(104,16*2,Sensor_Data->min,2,16,0x80);  //显示分钟
		  LCD_ShowxNum(128,16*2,Sensor_Data->sec,2,16,0x80);  //显示秒

				//饮水机ID
	       LCD_ShowxNum(104,16*3,Sensor_Data->Water_ID,4,16,0x00);  //显示
		     
		
				//饮水机状态	
		if(Sensor_Data->Water_state==0)
		{
			LCD_ShowString(104,16*4,200,16,16,"RST     ");
		}
		else if(Sensor_Data->Water_state==1)
		{
			LCD_ShowString(104,16*4,200,16,16,"STOP    ");
		}
		else if(Sensor_Data->Water_state==2)
		{
			LCD_ShowString(104,16*4,200,16,16,"RUN    ");
		}
		
				//校园卡ID
	      LCD_ShowString(104,16*5,64,16,16,(unsigned char*)Sensor_Data->campus_ID);
				
				//水温
	      LCD_ShowxNum(104,16*6,Sensor_Data->Temp1,2,16,0x80);  //显示 数字	
				
		//热水
		POINT_COLOR=RED;
		  LCD_ShowxNum(104,16*7,Sensor_Data->Temp2,2,16,0x80);  
		POINT_COLOR=BLACK;	
				//水质
	      LCD_ShowxNum(104,16*8,Sensor_Data->Water_drink,3,16,0x80);  //显示 数字实际
		
		    //出水状态
		if(Sensor_Data->Water_hot==1)
		{
			LCD_ShowString(104,16*9,200,16,16,"HOT        ");
		}
		else if(Sensor_Data->Water_normal==1)
		{
			LCD_ShowString(104,16*9,200,16,16,"Water      ");
		}
		else if(Sensor_Data->Water_hot==0&&Sensor_Data->Water_normal==0)
		{
			LCD_ShowString(104,16*9,200,16,16,"STOP Water ");
		}
		
				//饮水量
	      LCD_ShowxNum(104,16*10,Sensor_Data->Water_Speed,5,16,0x80);  //显示 数字
				
				//水位状态
		if(Sensor_Data->Water_level==1)
		{
			LCD_ShowString(104,16*11,200,16,16,"Under  ");
		}
		else if(Sensor_Data->Water_level==2)
		{
			LCD_ShowString(104,16*11,200,16,16,"High   ");
		}
		else
		{
			LCD_ShowString(104,16*11,200,16,16,"Normal ");
		}

				
				//开始加热温度
	      LCD_ShowxNum(104,16*12,(u32)Sensor_Data->TempL_Water,2,16,0x80);  //显示 数字
				
				//停止加热温度
	      LCD_ShowxNum(104,16*13,(u32)Sensor_Data->TempH_Water,2,16,0x80);  //显示 数字
				
			   //故障警告
	
				
				//故障
				if(Sensor_Data->Water_level==1||Sensor_Data->Water_level==2)//水位不正常发出警告
				{
					LCD_ShowString(104,16*14,64,16,16,(u8*)Sensor_Data->Water_breakdown);
				}
				else if(Sensor_Data->Water_level==0)
				{
					LCD_ShowString(104,16*14,200,16,16,"OK       ");
				}
				else if(Sensor_Data->Water_drink>100)//水质大于100发出警告
				{
					LCD_ShowString(104,16*14,64,16,16,(u8*)Sensor_Data->Water_breakdown1);
				}
				else
				{
					LCD_ShowString(104,16*14,64,16,16,"OK       ");
				}
				//网络
				if(Sensor_Data->connect)
				{
					LCD_Fill(104, 16*15, 120, 16*16, GREEN);                   //填充单色
				}
				else
				{
					LCD_Fill(104, 16*15, 120, 16*16, BLACK);                   //填充单色
				}     
				vTaskDelay(10);				
	 }

}

