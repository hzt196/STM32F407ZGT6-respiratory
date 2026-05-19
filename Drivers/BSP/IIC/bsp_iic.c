/************************************************************************************************************************
  * @file     	bsp_iic.c
  * @author   	He Liu
  * @version	V1.3
  * @date    	2024-11-26
  * @brief   	GPIO模拟IIC(For STM32F4)
  ***********************************************************************************************************************
  * @details
  *  基础数字输入输出
  *  \n
  * @htmlonly 
  * <span style="font-weight: bold">History</span> 
  * @endhtmlonly 
  * Version|    Author   |   Date   |  Describe
  * -------|-------------|----------|------------ 
  *    V1.0|He Liu		 |2024-03-12|Create File
  *    V1.1|He Liu		 |2024-05-06|移植到PCB-INT2-04-V01
  *    V1.2|He Liu		 |2024-11-20|移植到HAL库，添加PCB-INT2-09-V01
  *    V1.3|He Liu		 |2024-11-26|加入read, write
  *
  * <h2><center>&copy;COPYRIGHT 医疗机器人小组 All Rights Reserved.</center></h2>
************************************************************************************************************************/
#include "bsp_iic.h"

/*
************************************************************************************************************************
*	                                                      宏定义
************************************************************************************************************************
*/
#define BSP_VERSION_MAJOR_MINOR(major,minor) (((major) << 8) | (minor))
#define BSP_IIC_VERSION  BSP_VERSION_MAJOR_MINOR(1, 3) /* driver version */
/* 读写SCL和SDA的宏 */
#define IIC_SCL_1()      GPIO_IIC_SCL_Port->BSRR = GPIO_IIC_SCL_Pin				      	/* SCL = 1 */
#define IIC_SCL_0()      GPIO_IIC_SCL_Port->BSRR = ((uint32_t)GPIO_IIC_SCL_Pin << 16U) 	/* SCL = 0 */

#define IIC_SDA_1()      GPIO_IIC_SDA_Port->BSRR = GPIO_IIC_SDA_Pin				      	/* SDA = 1 */
#define IIC_SDA_0()      GPIO_IIC_SDA_Port->BSRR = ((uint32_t)GPIO_IIC_SDA_Pin << 16U) 	/* SDA = 0 */

#define IIC_SDA_READ()  ((GPIO_IIC_SDA_Port->IDR & GPIO_IIC_SDA_Pin) != 0)				/* 读SDA口线状态 */
#define IIC_SCL_READ()  ((GPIO_IIC_SCL_Port->IDR & GPIO_IIC_SCL_Pin) != 0)				/* 读SCL口线状态 */
/* I2C 引脚定义 */
#define SDA_PIN GPIO_PIN_9
#define SCL_PIN GPIO_PIN_8
#define SDA_GPIO_PORT GPIOB
#define SCL_GPIO_PORT GPIOB


/*
************************************************************************************************************************
*                                      内部函数作为结构体成员变量，供外部调用
************************************************************************************************************************
*/
 uint16_t iic_version_get			(void);
 void 	iic_init				(void);
 void 	iic_start				(void);
 void 	iic_stop   				(void);
 void 	iic_ack					(void);
 void 	iic_nack				(void);
 void 	iic_sendbyte			(uint8_t _ucByte);
 uint8_t 	iic_readbyte			(void);
// uint8_t 	iic_waitack				(void);
// uint8_t 	iic_checkdevice			(uint8_t _Address);



/*
************************************************************************************************************************
*	                                                     全局变量
************************************************************************************************************************
*/
bsp_iic_t bsp_iic=
{
	.version_get 	= iic_version_get,
	.init 			= iic_init,
	
	.start			= iic_start,
	.stop			= iic_stop,
	.ack			= iic_ack,
	.nAck			= iic_nack,
	.SendByte		= iic_sendbyte,
	.ReadByte		= iic_readbyte,
//	.WaitAck		= iic_waitack,
//	.CheckDevice 	= iic_checkdevice,

	
};

/*
************************************************************************************************************************
*	                                                     内部函数
************************************************************************************************************************
*/
 void iic_delay(void);


/************************************************************************************************************************
  * @brief	 获取驱动版本
  * @par     修改记录
  * 			2022-04-23 创建
************************************************************************************************************************/
 uint16_t iic_version_get(void)
{
    return BSP_IIC_VERSION;
}


/************************************************************************************************************************
  * @brief	 DIO初始化
  * @par     修改记录
  * 			2024-03-12 创建
  *				2024-05-06 移植到PCB-INT2-04-V01
************************************************************************************************************************/
 void iic_init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	
	/* 启动时钟 */
	ALL_IIC_GPIO_CLK_ENABLE();
	
	/* 输出配置 */
	GPIO_InitStructure.Mode 	= GPIO_MODE_OUTPUT_OD;
    GPIO_InitStructure.Speed	= GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStructure.Pull 	= GPIO_NOPULL;
	
	GPIO_InitStructure.Pin      = GPIO_IIC_SCL_Pin;
	HAL_GPIO_Init(GPIO_IIC_SCL_Port, &GPIO_InitStructure);
	
	GPIO_InitStructure.Pin		= GPIO_IIC_SDA_Pin;
	HAL_GPIO_Init(GPIO_IIC_SDA_Port, &GPIO_InitStructure);
	
}


/************************************************************************************************************************
  * @brief		I2C总线位延迟，最快400KHz
  * @par 修改记录
  *
************************************************************************************************************************/


#include "stm32f4xx_hal.h"

// I2C延时函数，延时10ms
 void iic_delay(void) {
    HAL_Delay(1);
}


/************************************************************************************************************************
  * @brief		CPU发起I2C总线启动信号
  * @par 修改记录
  *
************************************************************************************************************************/
 void iic_start(void)
{
	/* 当SCL高电平时，SDA出现一个下跳沿表示I2C总线启动信号 */
	IIC_SDA_1();
	
	IIC_SCL_1();
    
	iic_delay();
	IIC_SDA_0();
    
	iic_delay();	
	IIC_SCL_0();
    
	iic_delay();
}


/************************************************************************************************************************
  * @brief		CPU发起I2C总线停止信号
  * @par 修改记录
  *
************************************************************************************************************************/
 void iic_stop(void)
{
	/* 当SCL高电平时，SDA出现一个上跳沿表示I2C总线停止信号 */
	IIC_SCL_0();
	IIC_SDA_0();
    
	iic_delay();
	IIC_SCL_1();
    
	iic_delay();
	IIC_SDA_1();
    
	iic_delay();
}


/************************************************************************************************************************
  * @brief		CPU产生一个ACK信号
  * @par 修改记录
  *
************************************************************************************************************************/
 void iic_ack(void)
{
	IIC_SDA_0();	/* CPU驱动SDA = 0 */
    
	iic_delay();
	IIC_SCL_1();	/* CPU产生1个时钟 */
    
	iic_delay();
	IIC_SCL_0();
    
	iic_delay();

}


/************************************************************************************************************************
  * @brief		CPU产生1个NACK信号
  * @par 修改记录
  *
************************************************************************************************************************/
 void iic_nack(void)
{
	IIC_SDA_1();	/* CPU驱动SDA = 1 */
    
	iic_delay();
	IIC_SCL_1();	/* CPU产生1个时钟 */
    
	iic_delay();
	IIC_SCL_0();
    
	iic_delay();
}


/************************************************************************************************************************
  * @brief		CPU向I2C总线设备发送8bit数据
  * @param[in]	_ucByte  等待发送的字节
  * @par 修改记录
  *
************************************************************************************************************************/
 void iic_sendbyte(uint8_t _ucByte)
{
	uint8_t i;

	/* 先发送字节的高位bit7 */
	for (i = 0; i < 8; i++)
	{
		IIC_SCL_0();
		iic_delay();
		if (_ucByte & 0x80)
		{
			IIC_SDA_1();
			iic_delay();
		}
		else
		{
			IIC_SDA_0();
			iic_delay();
		}
        
		iic_delay();
		IIC_SCL_1();
        
		iic_delay();
		IIC_SCL_0();
		//IIC_SCL_0();	/* 2019-03-14 针对GT811电容触摸，添加一行，相当于延迟几十ns */
		
        if (i == 7)
		{
			 IIC_SDA_1(); // 释放总线
		}
		_ucByte <<= 1;	/* 左移一个bit */	
	}
}


/************************************************************************************************************************
  * @brief		CPU从I2C总线设备读取8bit数据
  * @retval 读到的数据
  * @par 修改记录
  *
************************************************************************************************************************/
 uint8_t iic_readbyte(void)
{
	uint8_t i;
	uint8_t value;

	/* 读到第1个bit为数据的bit7 */
	value = 0;
    
	
	for (i = 0; i < 8; i++)
	{
		value <<= 1;
        IIC_SCL_0();
		iic_delay();
		
		IIC_SCL_1();
        
		iic_delay();        
		if (IIC_SDA_READ())
		{
			value++;
		}
        
		IIC_SCL_0();
        
		iic_delay();
	}
	return value;
}


/************************************************************************************************************************
  * @brief		CPU产生一个时钟，并读取器件的ACK应答信号
  * @retval 0  表示正确应答
  * @retval 1  表示无器件响应
  * @par 修改记录
  *
/************************************************************************************************************************/
// uint8_t iic_waitack(void)
//{
//	uint8_t re;

//	IIC_SDA_1();	/* CPU释放SDA总线 */
//    
//	iic_delay();
//	IIC_SCL_1();	/* CPU驱动SCL = 1, 此时器件会返回ACK应答 */
//    
//	iic_delay();
//	if (IIC_SDA_READ())	/* CPU读取SDA口线状态 */
//	{
//		re = 1;
//	}
//	else
//	{
//		re = 0;
//	}
//    
//	IIC_SCL_0();
//	iic_delay();
//	return re;
//}


/************************************************************************************************************************
  * @brief		检测I2C总线设备，CPU向发送设备地址，然后读取设备应答来判断该设备是否存在
  * @param[in]	_Address  设备的I2C总线地址
  * @retval 0 表示正确
  * @retval 1 表示未探测到
  * @par 修改记录
  *
************************************************************************************************************************/
// uint8_t iic_checkdevice(uint8_t _Address)
//{
//	uint8_t ucAck;

//	if(1)
//	// if (IIC_SDA_READ() && IIC_SCL_READ())
//	{
//		iic_start();		/* 发送启动信号 */

//		/* 发送设备地址+读写控制bit（0 = w， 1 = r) bit7 先传 */
//		iic_sendbyte(_Address | I2C_WR);
//        
//		ucAck = iic_waitack();			/* 检测设备的ACK应答 */

//		iic_stop();			/* 发送停止信号 */

//		return ucAck;
//	}
//	return 2;	/* I2C总线异常 */
//}




//uint16_t flow_sensor_read(void)
//{
//    uint8_t data[2];
//	uint16_t result;
//    uint8_t i;
//	iic_init ();
//    iic_start();                        /* 启动 I2C 通信 */
//    iic_sendbyte(0xA1); 
//	data[0] = iic_readbyte();
//	iic_ack();
//	data[1] = iic_readbyte();
//    iic_nack();
////	for (i = 0; i < 2; i++)
////    {
////        data[i] = iic_readbyte();
////        if (i < 1)
////            iic_ack();
////        else
////            iic_nack();
////    }
//    iic_stop();
//    // 将两个字节合并为一个 16 位的值
//    result = ((uint16_t)data[0] << 8) | data[1];
//    return result;
//	
//}
