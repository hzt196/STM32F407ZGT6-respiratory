//#ifndef __SPI_H
//#define __SPI_H
//#include "./SYSTEM/sys/sys.h"
////////////////////////////////////////////////////////////////////////////////////	 

////SPI 驱动代码	   
////STM32F4工程模板-库函数版本
////淘宝店铺：http://mcudev.taobao.com									  
//////////////////////////////////////////////////////////////////////////////////// 	
// 	    													  
//void SPI1_Init(void);			 //初始化SPI1口 
//u8 SPI1_ReadWriteByte(u8 TxData);//SPI1总线读写一个字节

//void SPI1_ByteWrite(u16 GPIO_Pin_CS,u8 regAddr,u8 data);
//u8 SPI1_ByteRead(u16 GPIO_Pin_CS,u8 regAddr);
//void SPI1_BufferWrite(u16 GPIO_Pin_CS,u8 regAddr,u8 *pBuffer,u16 NumByteToWrite);
//void SPI1_BufferRead(u16 GPIO_Pin_CS,u8 regAddr,u8 *pBuffer,u16 NumByteToRead);
//#endif

#ifndef __SPI_H
#define __SPI_H

#include "stm32f4xx_hal.h"
#include "./SYSTEM/sys/sys.h"
// 声明 SPI 全局句柄，供外部调用
extern SPI_HandleTypeDef hspi2;

// 初始化 SPI1
void SPI2_Init(void);

// 使用 SPI1 读写一个字节
uint8_t SPI2_ReadWriteByte(uint8_t TxData);

// 片选 + 写寄存器
void SPI2_ByteWrite(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t data);
// 片选 + 读寄存器
uint8_t SPI2_ByteRead(uint16_t GPIO_Pin_CS, uint8_t regAddr);

// 连续写
void SPI2_BufferWrite(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t *pBuffer, uint16_t NumByteToWrite);
// 连续读
void SPI2_BufferRead(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t *pBuffer, uint16_t NumByteToRead);

extern SPI_HandleTypeDef hspi1;

// 初始化 SPI1
void SPI1_Init(void);

// 使用 SPI1 读写一个字节
uint8_t SPI1_ReadWriteByte(uint8_t TxData);

// 片选 + 写寄存器
void SPI1_ByteWrite(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t data);
// 片选 + 读寄存器
uint8_t SPI1_ByteRead(uint16_t GPIO_Pin_CS, uint8_t regAddr);

// 连续写
void SPI1_BufferWrite(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t *pBuffer, uint16_t NumByteToWrite);
// 连续读
void SPI1_BufferRead(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t *pBuffer, uint16_t NumByteToRead);



#endif /* __SPI_H */
