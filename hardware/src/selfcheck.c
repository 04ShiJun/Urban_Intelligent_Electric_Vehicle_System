//硬件驱动
#include "selfcheck.h"
#include "i2c.h"
#include "usart.h"
#include "delay.h"


CHECK_INFO checkInfo = {DEV_ERR, DEV_ERR, DEV_ERR, DEV_ERR, DEV_ERR};



/*
************************************************************
*	函数名称：	Check_PowerOn
*
*	函数功能：	外接设备检测
*
*	入口参数：	无
*
*	返回参数：	无
*
*	说明：		IIC设备可以读取寄存器来查看响应情况
*				主要检查sht20、adxl345、gy30、eeprom
************************************************************
*/
void Check_PowerOn(void)
{



}
