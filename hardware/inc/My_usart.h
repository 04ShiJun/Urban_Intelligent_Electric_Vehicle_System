#ifndef __MY_USART_H_
#define __MY_USART_H_


#define USART2_TXBUFF_SIZE   128    //串口2最大发送缓冲区
#define USART2_REC_LEN  		200  	//定义最大接收字节数 200 

#define USART3_REC_LEN  		200  	//定义最大接收字节数 200 


extern u8  MY_USART_RX_BUF[USART2_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern u16 MY_USART_RX_STA;         		//接收状态标记	

void Usart2_Init(u32 bound);	//串口2初始化
void U2_printf(char* fmt,...);   //串口2格式化输出
	

void Usart3_Init(u32 bound);	//串口3初始化
void Usart_SendString(USART_TypeDef *USARTx,char *str, unsigned short len);
void U3_printf(char* fmt,...); 

void Usart4_Init(u32 bound);	//串口4初始化

void Usart5_Init(u32 bound);	//串口5初始化



#endif

