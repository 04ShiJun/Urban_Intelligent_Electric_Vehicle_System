#ifndef __LED_H
#define __LED_H	 
#include "sys.h"

#define LED0 PBout(5)// PB5    //此引脚为开发板上的LED
#define LED1 PEout(5)// PE5	


#define my_LED0_PIN_PORT		GPIOE
#define my_LED0_PIN_PORT_CLK	RCC_APB2Periph_GPIOE
#define my_LED0_PIN				GPIO_Pin_0
#define my_LED0_IN_Init			my_LED0_PIN_PORT_CLK,\
								my_LED0_PIN_PORT,\
								my_LED0_PIN,GPIO_Speed_50MHz,GPIO_Mode_Out_PP
#define my_LED0						PEout(0)

#define my_LED1_PIN_PORT		GPIOE
#define my_LED1_PIN_PORT_CLK	RCC_APB2Periph_GPIOE
#define my_LED1_PIN				GPIO_Pin_1
#define my_LED1_IN_Init			my_LED1_PIN_PORT_CLK,\
								my_LED1_PIN_PORT,\
								my_LED1_PIN,GPIO_Speed_50MHz,GPIO_Mode_Out_PP
#define my_LED1						PEout(1)

#define my_LED2_PIN_PORT		GPIOE
#define my_LED2_PIN_PORT_CLK	RCC_APB2Periph_GPIOE
#define my_LED2_PIN				GPIO_Pin_2
#define my_LED2_IN_Init			my_LED2_PIN_PORT_CLK,\
								my_LED2_PIN_PORT,\
								my_LED2_PIN,GPIO_Speed_50MHz,GPIO_Mode_Out_PP
#define my_LED2						PEout(2)


#define my_LED3_PIN_PORT		GPIOE
#define my_LED3_PIN_PORT_CLK	RCC_APB2Periph_GPIOE
#define my_LED3_PIN				GPIO_Pin_6
#define my_LED3_IN_Init			my_LED3_PIN_PORT_CLK,\
								my_LED3_PIN_PORT,\
								my_LED3_PIN,GPIO_Speed_50MHz,GPIO_Mode_Out_PP
#define my_LED3						PEout(6)

void my_LED_Init(void);
void LED_Init(void);//初始化

		 				    
#endif
