//单片机头文件
#include "stm32f10x.h"

//硬件驱动
#include "gy30.h"
#include "i2c.h"
#include "delay.h"


GY30_INFO gy30Info;



//GY30初始化
void GY30_Init(void)
{

	delay_us(5);
	
	I2C_WriteByte(BH1750FVI_ADDR, BH1750_ON, (void *)0);			//power on
    delay_us(2);
	
	I2C_WriteByte(BH1750FVI_ADDR, BH1750_RSET, (void *)0);			//clear
    delay_us(40);
	
	I2C_WriteByte(BH1750FVI_ADDR, BH1750_Con_High_RM, (void *)0);	//连续H分辨率模式，至少120ms，之后自动断电模式
    delay_us(40);

}

/*
*	函数功能：	读取光照强度
*	返回参数：	读取结果
*	说明：		0-成功		1-失败
				单位LX，勒克斯
*/
_Bool GY30_GetValue(void)
{
	
    unsigned char addr;
    unsigned char data[2];
    unsigned short result = 0;
	
    float result_lx = 0;
	
	addr = BH1750FVI_ADDR << 1;		//地址左移  0x23<<1->0100 0110==0x46 写信号
	
    IIC_Start();
	
    IIC_SendByte(addr);
	if(IIC_WaitAck(50))				//等待应答
		return 1;
	
	IIC_Start();

    IIC_SendByte(addr + 1);    //读信号
	if(IIC_WaitAck(50))			//等待应答
		return 1;
	
	data[0] = IIC_RecvByte();
	IIC_Ack();
	data[1] = IIC_RecvByte();
	IIC_NAck();
	
	IIC_Stop();
	
    result = (unsigned short)((data[0] << 8) + data[1]);	//合成数据，即光照数据
    result_lx = (float)result / 1.2;						//除以1.2为光照强度
	
    gy30Info.lightVal = (unsigned short)result_lx;
	
	return 0;
	
}
