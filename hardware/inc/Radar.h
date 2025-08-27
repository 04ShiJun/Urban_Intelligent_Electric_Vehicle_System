#ifndef __RADAR_H_
#define __RADAR_H_

#define  Radar_PIN_PORT_CLK  RCC_APB2Periph_GPIOG
#define  Radar_PIN_PORT		 GPIOG
#define  Radar_PIN			 GPIO_Pin_3

void Radar_Init(void);
u8 Radar_GetValue(void);

#endif

