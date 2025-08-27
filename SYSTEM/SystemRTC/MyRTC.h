#ifndef __MYRTC_H_
#define __MYRTC_H_

extern uint16_t MyRTC_Time[];


void MyRTC_SetTime(void);

void MyRTC_GetTime(uint32_t time_Cnt);

void MyRTC_Init(void);

void MyRTC_ReadTime(void);

#endif
