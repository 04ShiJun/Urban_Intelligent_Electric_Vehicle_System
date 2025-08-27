//单片机头文件
#include "stm32f10x.h"                  // Device header
#include "key.h"   
#include "usart.h"
#include "delay.h"  
//API文件
#include "Get_SensorData.h"
#include "local_key.h"

u8 key_value = 0;					  
u8 repeat_flag = 0;

void key_1_init(void){
	
//	printf("Enter key_1_init\r\n");
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOF,ENABLE);
 
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;  
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOF,&GPIO_InitStruct);             //初始化PF 0134 为上拉输入
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;
	GPIO_Init(GPIOF,&GPIO_InitStruct);
 
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
	GPIO_Init(GPIOF,&GPIO_InitStruct);
 
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
	GPIO_Init(GPIOF,&GPIO_InitStruct);	
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4;
	GPIO_Init(GPIOF,&GPIO_InitStruct);             //初始化PF 5678 为推挽输出
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5;
	GPIO_Init(GPIOF,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
	GPIO_Init(GPIOF,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
	GPIO_Init(GPIOF,&GPIO_InitStruct);
	
	GPIO_ResetBits(GPIOF,GPIO_Pin_4);
	GPIO_ResetBits(GPIOF,GPIO_Pin_5);
	GPIO_ResetBits(GPIOF,GPIO_Pin_6);
	GPIO_ResetBits(GPIOF,GPIO_Pin_7);
	
}
 
void key_board_exti_init(void)
{	
//	printf("Enter key_board_exti_init\r\n");
	
	key_1_init();
	
	EXTI_InitTypeDef EXTI_InitStruct;
	NVIC_InitTypeDef NVIC_InitStruct;	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	
	EXTI_ClearITPendingBit(EXTI_Line0);
	EXTI_ClearITPendingBit(EXTI_Line1);
	EXTI_ClearITPendingBit(EXTI_Line2);
	EXTI_ClearITPendingBit(EXTI_Line3);
	
	//中断初始化
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOF,GPIO_PinSource0);
	EXTI_InitStruct.EXTI_Line = EXTI_Line0;
	EXTI_InitStruct.EXTI_LineCmd = ENABLE;
	EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&EXTI_InitStruct);


	GPIO_EXTILineConfig(GPIO_PortSourceGPIOF,GPIO_PinSource1);
	EXTI_InitStruct.EXTI_Line = EXTI_Line1;
	EXTI_Init(&EXTI_InitStruct);
 
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOF,GPIO_PinSource2);
	EXTI_InitStruct.EXTI_Line = EXTI_Line2;
	EXTI_Init(&EXTI_InitStruct);
 
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOF,GPIO_PinSource3);
	EXTI_InitStruct.EXTI_Line = EXTI_Line3;
	EXTI_Init(&EXTI_InitStruct);
 
	//优先级
	NVIC_InitStruct.NVIC_IRQChannel = EXTI0_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 3;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NVIC_InitStruct);
	
	NVIC_InitStruct.NVIC_IRQChannel = EXTI1_IRQn;
	NVIC_Init(&NVIC_InitStruct);
	
	NVIC_InitStruct.NVIC_IRQChannel = EXTI2_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 3;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NVIC_InitStruct);
	
	NVIC_InitStruct.NVIC_IRQChannel = EXTI3_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=3;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&NVIC_InitStruct);
 
}
 
void key_2_init(void){
	
//	printf("Enter key_2_init\r\n");
	GPIO_InitTypeDef GPIO_InitStruct;

    //初始化PF 0123 为推挽输出
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;  
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOF,&GPIO_InitStruct);             
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;
	GPIO_Init(GPIOF,&GPIO_InitStruct);
 
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
	GPIO_Init(GPIOF,&GPIO_InitStruct);
 
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
	GPIO_Init(GPIOF,&GPIO_InitStruct);	
	
	//初始化PF 4567 为上拉输出
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4;
	GPIO_Init(GPIOF,&GPIO_InitStruct);             
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5;
	GPIO_Init(GPIOF,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
	GPIO_Init(GPIOF,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
	GPIO_Init(GPIOF,&GPIO_InitStruct);
	
	GPIO_ResetBits(GPIOF,GPIO_Pin_0);
	GPIO_ResetBits(GPIOF,GPIO_Pin_1);
	GPIO_ResetBits(GPIOF,GPIO_Pin_2);
	GPIO_ResetBits(GPIOF,GPIO_Pin_3);
}
 
u8 Get_keyValue(void)
{
//	printf("Enter Get_keyValue");
	static u8 key_valueTemp=0;
	static u8 key_valueOld=0;
	
	key_valueTemp=key_value;
	if(key_valueOld != key_valueTemp)  //如果不一样就交换键值
	{
		key_valueOld=key_valueTemp;
	}
	else
	{
		key_valueTemp=0;
	}
	return key_valueTemp;
}
 
void EXTI0_IRQHandler(void)
{
	delay_xms(10);    //消抖
	if(in_1==0){
//		printf("Enter EXTI0_IRQHandler\r\n");
		key_2_init();
		
		if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_4)==0)
			key_value = 13;      //按键13
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_5)==0)
			key_value = 9;      //按键9
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_6)==0)
			key_value = 5;      //按键5
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_7)==0)
			key_value = 1;      //按键1
		key_1_init();
	}
	Local_Key();     //获取按键执行相关操作，中断里面尽量只执行赋值操作，不要做打印或者其他复杂执行操作
	key_value=0;     //获取按键值后清零
	EXTI_ClearITPendingBit(EXTI_Line0); //清除中断标志位
}

void EXTI1_IRQHandler(void)
{
	delay_xms(10);    //消抖
	if(in_2==0)
	{
//		printf("Enter EXTI1_IRQHandler\r\n");
		key_2_init();
		
		if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_4)==0)
			key_value = 14;      //按键13
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_5)==0)
			key_value = 10;      //按键9
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_6)==0)
			key_value = 6;      //按键5
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_7)==0)
			key_value = 2;      //按键1
		key_1_init();
	}
	Local_Key();
	key_value=0;
	EXTI_ClearITPendingBit(EXTI_Line1); //清除中断标志位
}

void EXTI2_IRQHandler(void)
{
	delay_xms(10);    //消抖
	if(in_3==0){
//		printf("Enter EXTI2_IRQHandler\r\n");
		key_2_init();
		
		if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_4)==0)
			key_value = 15;      //按键13
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_5)==0)
			key_value = 11;      //按键9
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_6)==0)
			key_value = 7;      //按键5
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_7)==0)
			key_value = 3;      //按键1
		key_1_init();
	}
	Local_Key();
	key_value=0;
	EXTI_ClearITPendingBit(EXTI_Line2); //清除中断标志位
}

void EXTI3_IRQHandler(void)
{
	delay_xms(10);    //消抖
	if(in_4==0){
//		printf("Enter EXTI3_IRQHandler\r\n");
		key_2_init();
		
		if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_4)==0)
			key_value = 16;      //按键13
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_5)==0)
			key_value = 12;      //按键9
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_6)==0)
			key_value = 8;      //按键5
		else if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_7)==0)
			key_value = 4;      //按键1
		key_1_init();
	}
	Local_Key();
	key_value=0;
	EXTI_ClearITPendingBit(EXTI_Line3); //清除中断标志位
}

