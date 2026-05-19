//#ifndef __MPU9250_H
//#define __MPU9250_H
//#include "stm32f4xx.h"
//// 定义MPU9250内部地址
////****************************************
//#define	SMPLRT_DIV		0x19	//陀螺仪采样率，典型值：0x07(125Hz)
//#define	CONFIG			0x1A	//低通滤波频率，典型值：0x06(5Hz)
//#define	GYRO_CONFIG		0x1B	//陀螺仪自检及测量范围，典型值：0x18(不自检，2000deg/s)
//#define	ACCEL_CONFIG	0x1C	//加速计自检、测量范围及高通滤波频率，典型值：0x01(不自检，2G，5Hz)
//#define ACCEL_CONFIG_2  0x1D
//#define LP_ACCEL_ODR    0x1E

//#define I2C_MST_CTRL  0x24
//#define I2C_SLV0_ADDR 0x25
//#define I2C_SLV0_REG  0x26
//#define I2C_SLV0_CTRL 0x27

//#define INT_PIN_CFG 0x37
//#define	ACCEL_XOUT_H	0x3B
//#define EXT_SENS_DATA_00    0x49

//#define I2C_SLV0_DO  0x63
//#define I2C_MST_DELAY_CTRL  0x67
//#define USER_CTRL     0x6A
//#define	PWR_MGMT_1		0x6B	//电源管理，典型值：0x00(正常启用)
//#define	WHO_AM_I		  0x75	//IIC地址寄存器(默认数值0x71，只读)

//#define	MPU9250_CS     GPIO_Pin_6



////*********************************************************
//#define MAG_ID        0x00
//#define MAG_XOUT_L		0x03
//#define MAG_ST2           0x09
//#define MAG_CNTL1         0x0A
//#define MAG_CNTL2         0x0B
//#define MAG_ADDRESS    0x0C   //磁场地址


//void Init_MPU9250(void);
//void READ_MPU9250(void);
//struct Vector3i
//{
//	int16_t x;
//	int16_t y;
//	int16_t z;
//};

//#endif

#ifndef __MPU9250_H
#define __MPU9250_H

#include "stm32f4xx_hal.h"


/* MPU9250 内部寄存器地址 */
#define SMPLRT_DIV_1    0x19
#define CONFIG_1          0x1A
#define GYRO_CONFIG_1     0x1B
#define ACCEL_CONFIG_1    0x1C
#define ACCEL_CONFIG_2_1  0x1D
#define LP_ACCEL_ODR_1    0x1E
#define I2C_MST_CTRL_1    0x24
#define I2C_SLV0_ADDR_1   0x25
#define I2C_SLV0_REG_1    0x26
#define I2C_SLV0_CTRL_1   0x27

#define INT_PIN_CFG_1    0x37
#define ACCEL_XOUT_H_1    0x3B
#define EXT_SENS_DATA_00_1 0x49

#define I2C_SLV0_DO_1     0x63
#define I2C_MST_DELAY_CTRL_1 0x67
#define USER_CTRL_1       0x6A
#define PWR_MGMT_1_1      0x6B
#define WHO_AM_I_1        0x75

// 片选脚(根据你的硬件实际接法：原代码是 GPIOB Pin_6)
#define MPU9250_CS_1      GPIO_PIN_1

/* 磁力计相关寄存器 */
#define MAG_ID_1          0x00
#define MAG_XOUT_L_1      0x03
#define MAG_ST2_1         0x09
#define MAG_CNTL1_1       0x0A
#define MAG_CNTL2_1       0x0B
#define MAG_ADDRESS_1     0x0C  // 磁力计 I2C 地址

/* 数据结构 */


void Init_MPU9250_1(void);
void READ_MPU9250_1(void);
void Do_ACC_GYRO_Offset_1(void);
void Do_MAG_Offset_1(void);
void sensor_data_prepare_1(void);




/* MPU9250 内部寄存器地址 */
#define SMPLRT_DIV      0x19
#define CONFIG          0x1A
#define GYRO_CONFIG     0x1B
#define ACCEL_CONFIG    0x1C
#define ACCEL_CONFIG_2  0x1D
#define LP_ACCEL_ODR    0x1E
#define I2C_MST_CTRL    0x24
#define I2C_SLV0_ADDR   0x25
#define I2C_SLV0_REG    0x26
#define I2C_SLV0_CTRL   0x27

#define INT_PIN_CFG     0x37
#define ACCEL_XOUT_H    0x3B
#define EXT_SENS_DATA_00 0x49

#define I2C_SLV0_DO     0x63
#define I2C_MST_DELAY_CTRL 0x67
#define USER_CTRL       0x6A
#define PWR_MGMT_1      0x6B
#define WHO_AM_I        0x75

// 片选脚(根据你的硬件实际接法：原代码是 GPIOB Pin_6)
#define MPU9250_CS      GPIO_PIN_6

/* 磁力计相关寄存器 */
#define MAG_ID          0x00
#define MAG_XOUT_L      0x03
#define MAG_ST2         0x09
#define MAG_CNTL1       0x0A
#define MAG_CNTL2       0x0B
#define MAG_ADDRESS     0x0C  // 磁力计 I2C 地址

/* 数据结构 */


void Init_MPU9250(void);
void READ_MPU9250(void);
void Do_ACC_GYRO_Offset(void);
void Do_MAG_Offset(void);
void sensor_data_prepare(void);

#endif /* __MPU9250_H */





