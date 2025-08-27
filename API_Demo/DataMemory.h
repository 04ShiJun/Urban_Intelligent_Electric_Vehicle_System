#ifndef __DATAMEMORY_H_
#define __DATAMEMORY_H_
 
#define  APISIZE    64   //一次写入或读flash的字节大小

typedef enum
{
	FLASHTYPE_BOOL = 0,
	
	FLASHTYPE_CHAR,
	FLASHTYPE_UCHAR,
	
	FLASHTYPE_SHORT,
	FLASHTYPE_USHORT,
	
	FLASHTYPE_INT,
	FLASHTYPE_UINT,
	
	FLASHTYPE_LONG,
	FLASHTYPE_ULONG,
	
	FLASHTYPE_FLOAT,
	FLASHTYPE_DOUBLE,
	
	FLASHTYPE_GPS,

} FALSH_DATA_TYPE;



typedef struct
{
	char *name;
	
	void* value;
	
	FALSH_DATA_TYPE DataTpye;	
	
	
}Flash_DataStream;




int Parsestring(char *AData);

void Flash_ToString(char *buf,Flash_DataStream *FlashData,u8 i);

void Memory_WriteData(u8 offset,Flash_DataStream *FlashData,u8 count);

void SendFlashData(u8 len,Flash_DataStream *FlashData);

int Memory_ReadIntData(u8 offset);

void Memory_ReadCharData(char*datavalue,u8 offset);

float Memory_ReadFloatData(u8 offset);

double Memory_ReadDoubleData(u8 offset);

void ReadFlashData(void);

#endif



