#include "stm32f10x.h"                  // Device header
#include "Radar.h"

void Radar_Init(void)
{
	RCC_APB2PeriphClockCmd(Radar_PIN_PORT_CLK,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin=Radar_PIN;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(Radar_PIN_PORT,&GPIO_InitStructure);
}

u8 Radar_GetValue(void)
{
	if(GPIO_ReadInputDataBit(Radar_PIN_PORT,Radar_PIN)==1)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}
