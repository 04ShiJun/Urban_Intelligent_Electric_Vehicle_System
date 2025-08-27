#ifndef __KEY_H_
#define __KEY_H_
//ÁÐ
#define  LINE_GPIO_PORT  GPIOF

#define  LINE1_GPIO_PIN  GPIO_Pin_0
#define  LINE2_GPIO_PIN  GPIO_Pin_1
#define  LINE3_GPIO_PIN  GPIO_Pin_2
#define  LINE4_GPIO_PIN  GPIO_Pin_3

#define  ROW1_GPIO_PIN   GPIO_Pin_4
#define  ROW2_GPIO_PIN   GPIO_Pin_5
#define  ROW3_GPIO_PIN   GPIO_Pin_6
#define  ROW4_GPIO_PIN	 GPIO_Pin_7

//ÐÐ
#define  ROW_GPIO_PORT   GPIOF


#define in_1 GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_0)
#define in_2 GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_1)
#define in_3 GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_2)
#define in_4 GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_3)


void key_board_exti_init(void);

u8 Get_keyValue(void);
#endif
