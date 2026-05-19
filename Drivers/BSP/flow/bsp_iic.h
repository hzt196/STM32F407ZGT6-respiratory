/************************************************************************************************************************
  * @file     	bsp_iic.h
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
#ifndef __BSP_IIC_H__
#define __BSP_IIC_H__

#include "stm32f4xx.h"

//#include "ir_macro.h"

//#include "bsp_dwt.h"

/*
************************************************************************************************************************
*	                                                      宏定义
************************************************************************************************************************
*/


//=========================================================================================================//
//=========================================      引脚分配      ============================================//
//=========================================================================================================//
#if (MACRO_IR_PCB == MACRO_PCB_INT2_04_V01) || (MACRO_IR_PCB == MARCO_PCB_INT2_09_V01)
//=======================================     PCB-INT2-04-V01    ==========================================//
//=======================================     PCB-INT2-09-V01    ==========================================//
#define ALL_IIC_GPIO_CLK_ENABLE() { \
    __HAL_RCC_GPIOB_CLK_ENABLE(); \
    };
	
/* SCL，PB8*/
#define GPIO_IIC_SCL_Port	GPIOB
#define GPIO_IIC_SCL_Pin	GPIO_PIN_8
	
/* SDA，PB9*/
#define GPIO_IIC_SDA_Port	GPIOB
#define GPIO_IIC_SDA_Pin	GPIO_PIN_9


#else
	#error "Undefine pin in bsp_dio.h"
#endif
	
#define I2C_WR	0		/* 写控制bit */
#define I2C_RD	1		/* 读控制bit */

#define STATUS_IIC_ERR_ACK 0x01

	
	

/************************************************************************************************************************
  * @brief BSP结构体——DIO
  * @par   修改记录
  * 2024-03-12 新增
************************************************************************************************************************/
typedef struct
{   
	uint16_t (*version_get)	(void); 						/*!< 当前版本号 */
	void 	 (*init       )	(void); 						/*!< 初始化 */
    void     (*start      ) (void); 						/*!< CPU发起I2C总线启动信号 */
    void     (*stop       ) (void); 						/*!< CPU发起I2C总线停止信号 */
    void     (*ack        ) (void); 						/*!< CPU产生一个ACK信号 */
    void     (*nAck       ) (void); 						/*!< CPU产生1个NACK信号 */
	void     (*SendByte   ) (uint8_t _ucByte); 				/*!< CPU向I2C总线设备发送8bit数据 */
    uint8_t  (*ReadByte   ) (void); 						/*!< CPU从I2C总线设备读取8bit数据 */
    uint8_t  (*WaitAck    ) (void); 						/*!< CPU产生一个时钟，并读取器件的ACK应答信号 */
    uint8_t  (*CheckDevice) (uint8_t _Address); 			/*!< 检测I2C总线设备，CPU向发送设备地址，然后读取设备应答来判断该设备是否存在 */
	
//	/*!< 读寄存器 */
//	uint16_t (*read)		(uint8_t deviceAddr, uint8_t regAddr, uint16_t len, uint8_t *buf);
//	
//	/*!< 读寄存器 */
//	uint16_t (*write)		(uint8_t deviceAddr, uint8_t regAddr, uint16_t len, uint8_t *buf);
		
} bsp_iic_t;

/** 全局变量：已经创建实体，外部可直接调用 */
extern bsp_iic_t bsp_iic;

#endif

/******************************************* 医疗机器人小组 (END OF FILE) **********************************************/
