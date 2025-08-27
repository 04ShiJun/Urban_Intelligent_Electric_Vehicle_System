#ifndef __TIMER_H_
#define __TIMER_H_
void TIM2_Cap_Init(u16 arr,u16 psc);    //定时器2输入捕获函数

void TIM3_Init(u16 arr,u16 psc);        //定时器3初始化
void TIM3_PWM_Init(u16 arr,u16 psc);	//定时器3PWM初始化
void Motor_Init(void);					//电机驱动

void TIM5_Init(u16 arr,u16 psc);		//定时器5初始化

void TIM7_Init(u16 arr,u16 psc);    //定时器7初始化

uint16_t Timer_GetCount(void);
#endif
