#include "./BSP/mpu9250/mpu9250.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/spi/spi.h"
#include "main.h"

uint8_t accID_1  = 0;
uint8_t magID_1  = 0;
uint8_t magCntl_1= 0;

/* 内部函数声明 */
static void Mag_write_1(uint8_t reg, uint8_t value);
static uint8_t Mag_read_1(uint8_t reg);
static void Mag_config_1(void);


uint8_t	ACC_GYRO_Offset1_1 = 0;//不自动校正
uint8_t MAG_Offset1_1=0;



/**
  * @brief  初始化 MPU9250
  * @note   包含对磁力计的初始化
  */
void Init_MPU9250_1(void)
{
  // 复位
  SPI2_ByteWrite(MPU9250_CS_1, PWR_MGMT_1_1, 0x80);
  delay_ms(200);

  // 读取 MPU9250 的 WHO_AM_I
  accID_1 = SPI2_ByteRead(MPU9250_CS_1, WHO_AM_I_1);

  // 配置采样率、滤波等
  SPI2_ByteWrite(MPU9250_CS_1, SMPLRT_DIV_1, 0x00);      delay_ms(1);
  SPI2_ByteWrite(MPU9250_CS_1, CONFIG_1, 0x04);         delay_ms(1);
  SPI2_ByteWrite(MPU9250_CS_1, GYRO_CONFIG_1, 0x18);    delay_ms(1);
  SPI2_ByteWrite(MPU9250_CS_1, ACCEL_CONFIG_1, 0x18);   delay_ms(1);
  SPI2_ByteWrite(MPU9250_CS_1, ACCEL_CONFIG_2_1, 0x04); delay_ms(1);

  // I2C 主机控制相关
  SPI2_ByteWrite(MPU9250_CS_1, I2C_MST_CTRL_1, 0x0d);    delay_ms(1);
  SPI2_ByteWrite(MPU9250_CS_1, USER_CTRL_1, 0x20);      delay_ms(1);

  // 初始化磁力计
  Mag_write_1(MAG_CNTL1_1, 0x16);
  magCntl_1 = Mag_read_1(MAG_CNTL1_1);
  magID_1   = Mag_read_1(MAG_ID_1);

  Mag_config_1(); 
}

/**
  * @brief  读取 MPU9250 的加速度、陀螺仪、磁力计数据
  *         使用 SPI 连续读寄存器的方式
  */
void READ_MPU9250_1(void)
{
  uint8_t tmpBuffer[21] = {0};

  // 连续读取 21 个字节：
  //   [0..5]: accel x/y/z
  //   [6..7]: 温度 (如果需要可解析)
  //   [8..13]: gyro x/y/z
  //   [14..20]: 磁力计 x/y/z + 状态位 (若配置为连续读取)
  SPI2_BufferRead(MPU9250_CS_1, ACCEL_XOUT_H_1, tmpBuffer, 21);

  // 加速度
  raw_acc_1.x  = (int16_t)((tmpBuffer[0] << 8) | tmpBuffer[1]);
  raw_acc_1.y  = (int16_t)((tmpBuffer[2] << 8) | tmpBuffer[3]);
  raw_acc_1.z  = (int16_t)((tmpBuffer[4] << 8) | tmpBuffer[5]);

  // 陀螺仪
  raw_gyro_1.x = (int16_t)((tmpBuffer[8]  << 8) | tmpBuffer[9]);
  raw_gyro_1.y = (int16_t)((tmpBuffer[10] << 8) | tmpBuffer[11]);
  raw_gyro_1.z = (int16_t)((tmpBuffer[12] << 8) | tmpBuffer[13]);

  // 磁力计 (注意：如果你的寄存器映射不同，可能需要调整顺序)
  raw_mag_1.x  = (int16_t)((tmpBuffer[15] << 8) | tmpBuffer[14]);
  raw_mag_1.y  = (int16_t)((tmpBuffer[17] << 8) | tmpBuffer[16]);
  raw_mag_1.z  = (int16_t)((tmpBuffer[19] << 8) | tmpBuffer[18]);
}

/* ------------------ 以下是内部静态函数 ------------------ */

/**
  * @brief  向磁力计的寄存器写入一个字节
  */
static void Mag_write_1(uint8_t reg, uint8_t value)
{
  SPI2_ByteWrite(MPU9250_CS_1, I2C_SLV0_ADDR_1, MAG_ADDRESS_1);    delay_us(200);
  SPI2_ByteWrite(MPU9250_CS_1, I2C_SLV0_REG_1,  reg);            delay_us(200);
  SPI2_ByteWrite(MPU9250_CS_1, I2C_SLV0_DO_1,   value);          delay_us(200);
  SPI2_ByteWrite(MPU9250_CS_1, I2C_SLV0_CTRL_1, 0x81);           delay_ms(2);   // 启用写
}

/**
  * @brief  从磁力计的寄存器读取一个字节
  */
static uint8_t Mag_read_1(uint8_t reg)
{
  SPI2_ByteWrite(MPU9250_CS_1, I2C_SLV0_ADDR_1, (MAG_ADDRESS_1 | 0x80)); delay_us(200);
  SPI2_ByteWrite(MPU9250_CS_1, I2C_SLV0_REG_1,  reg);                  delay_us(200);
  SPI2_ByteWrite(MPU9250_CS_1, I2C_SLV0_CTRL_1, 0x81);                 delay_ms(2);  // 启用读
  return SPI2_ByteRead(MPU9250_CS_1, EXT_SENS_DATA_00_1);
}

/**
  * @brief  配置磁力计为连续读模式
  */
static void Mag_config_1(void)
{
  SPI2_ByteWrite(MPU9250_CS_1, I2C_SLV0_ADDR_1, (MAG_ADDRESS_1 | 0x80)); delay_us(200);
  SPI2_ByteWrite(MPU9250_CS_1, I2C_SLV0_REG_1,  MAG_XOUT_L_1);           delay_us(200);
  SPI2_ByteWrite(MPU9250_CS_1, I2C_SLV0_CTRL_1, 0x87);                 delay_ms(4); // 连续读取 7 字节
}



void Do_ACC_GYRO_Offset_1(void)
{
	ACC_GYRO_Offset1_1=1;
}
void Do_MAG_Offset_1(void)
{
  MAG_Offset1_1=1;
} 
void ACC_GYRO_Offset_1(void)
{   static int32_t ACC_1_X=0,ACC_1_Y=0,ACC_1_Z=0;
    static int32_t GYRO_1_X=0,GYRO_1_Y=0,GYRO_1_Z=0;
    static uint8_t count_acc_gyro_1=0;    
	if(ACC_GYRO_Offset1_1)
	{ if(count_acc_gyro_1==0)
		{ 
			conf_1.offset_acc.x = 0;conf_1.offset_gyro.x = 0;
			conf_1.offset_acc.y = 0;conf_1.offset_gyro.y = 0;
			conf_1.offset_acc.z = 0;conf_1.offset_gyro.z = 0;
			ACC_1_X = 0;GYRO_1_X = 0;
			ACC_1_Y = 0;GYRO_1_Y = 0;
			ACC_1_Z = 0;GYRO_1_Z = 0;
			count_acc_gyro_1 = 1;
		}
		else
		{
			count_acc_gyro_1++;
			ACC_1_X += acc_1.x;GYRO_1_X += gyro_1.x;
			ACC_1_Y += acc_1.y;GYRO_1_Y += gyro_1.y;
			ACC_1_Z += acc_1.z-2048;GYRO_1_Z += gyro_1.z;
		}
		if(count_acc_gyro_1==251)
		{	count_acc_gyro_1--;
			conf_1.offset_acc.x = ACC_1_X/count_acc_gyro_1;conf_1.offset_gyro.x = GYRO_1_X/count_acc_gyro_1;
			conf_1.offset_acc.y = ACC_1_Y/count_acc_gyro_1;conf_1.offset_gyro.y = GYRO_1_Y/count_acc_gyro_1;
			conf_1.offset_acc.z = ACC_1_Z/count_acc_gyro_1;conf_1.offset_gyro.z = GYRO_1_Z/count_acc_gyro_1;
//			SPIROM_SAVE();  
			count_acc_gyro_1 = 0;
      ACC_GYRO_Offset1_1 = 0;
      				
		}	  
	}
}
void MAG_Offset_1(void)
{ static int16_t X_max_1,X_min_1,Y_max_1,Y_min_1,Z_max_1,Z_min_1;
  static uint16_t count_mag_1=0;
  if(MAG_Offset1_1)
    { if(count_mag_1==0)
       {  
				 X_max_1=X_min_1=Y_max_1=Y_min_1=Z_max_1=Z_min_1=0;
          count_mag_1=1;
        }
       else
       {  count_mag_1++;
          if(mag_1.x>X_max_1) X_max_1=mag_1.x;
          if(mag_1.x<X_min_1) X_min_1=mag_1.x;
          if(mag_1.y>Y_max_1) Y_max_1=mag_1.y;
          if(mag_1.y<Y_min_1) Y_min_1=mag_1.y;
				  if(mag_1.z>Z_max_1) Z_max_1=mag_1.z;
          if(mag_1.z<Z_min_1) Z_min_1=mag_1.z;
//          if(count_mag%200==0) LED2=!LED2;				 
       }
      if(count_mag_1==32000)
       {  conf_1.hys=(float)(X_max_1-X_min_1)/(Y_max_1-Y_min_1);
				  conf_1.hzs=(float)(X_max_1-X_min_1)/(Z_max_1-Z_min_1);
          conf_1.offset_mag.x =(X_max_1+X_min_1)/2;
          conf_1.offset_mag.y =(Y_max_1+Y_min_1)/2;	
          conf_1.offset_mag.z =(Z_max_1+Z_min_1)/2;				 
          count_mag_1=0;MAG_Offset1_1=0;
//				  SPIROM_SAVE();
//				  LED2=0;       			  
       }      
    }
}

#define GYR_FILTER 0.25f
#define ACC_FILTER 0.25f
#define MAG_FILTER 0.012f
static float gyr_fx_1[4],gyr_fy_1[4],gyr_fz_1[4];
static float acc_fx_1[4],acc_fy_1[4],acc_fz_1[4];
void sensor_data_prepare_1(void)
{
	gyr_fx_1[3]=raw_gyro_1.x; gyr_fy_1[3]=raw_gyro_1.y; gyr_fz_1[3]=raw_gyro_1.z;
	acc_fx_1[3]=raw_acc_1.x;  acc_fy_1[3]=raw_acc_1.y;  acc_fz_1[3]=raw_acc_1.z;
	for(uint8_t j=3;j>0;j--)
	{
		gyr_fx_1[j-1]+=GYR_FILTER*(gyr_fx_1[j]-gyr_fx_1[j-1]);
		gyr_fy_1[j-1]+=GYR_FILTER*(gyr_fy_1[j]-gyr_fy_1[j-1]);
		gyr_fz_1[j-1]+=GYR_FILTER*(gyr_fz_1[j]-gyr_fz_1[j-1]);
		acc_fx_1[j-1]+=ACC_FILTER*(acc_fx_1[j]-acc_fx_1[j-1]);	
		acc_fy_1[j-1]+=ACC_FILTER*(acc_fy_1[j]-acc_fy_1[j-1]);
		acc_fz_1[j-1]+=ACC_FILTER*(acc_fz_1[j]-acc_fz_1[j-1]);
	}
	gyro_1.x=gyr_fx_1[0]; gyro_1.y=gyr_fy_1[0]; gyro_1.z=gyr_fz_1[0];
	acc_1.x=acc_fx_1[0];  acc_1.y=acc_fy_1[0];  acc_1.z=acc_fz_1[0];
	mag_1.x=mag_1.x+MAG_FILTER*(raw_mag_1.x-mag_1.x);
	mag_1.y=mag_1.y+MAG_FILTER*(raw_mag_1.y-mag_1.y);
	mag_1.z=mag_1.z+MAG_FILTER*(raw_mag_1.z-mag_1.z);
	
	out_acc_1.x=acc_1.x-conf_1.offset_acc.x;
	out_acc_1.y=acc_1.y-conf_1.offset_acc.y;
	out_acc_1.z=acc_1.z-conf_1.offset_acc.z;
	out_gyro_1.x=gyro_1.x-conf_1.offset_gyro.x;
	out_gyro_1.y=gyro_1.y-conf_1.offset_gyro.y;
	out_gyro_1.z=gyro_1.z-conf_1.offset_gyro.z;
	out_mag_1.x= mag_1.x-conf_1.offset_mag.x;
	out_mag_1.y=(mag_1.y-conf_1.offset_mag.y)*conf_1.hys;
	out_mag_1.z=(mag_1.z-conf_1.offset_mag.z)*conf_1.hzs;
	ACC_GYRO_Offset_1();MAG_Offset_1();
	gyro_deg_1.x=out_gyro_1.x*0.0610351f; gyro_deg_1.y=out_gyro_1.y*0.0610351f; gyro_deg_1.z=out_gyro_1.z*0.0610351f;
	gyro_rad_1.x=gyro_deg_1.x*0.01745f;   gyro_rad_1.y=gyro_deg_1.y*0.01745f;   gyro_rad_1.z=gyro_deg_1.z*0.01745f;
}




uint8_t accID  = 0;
uint8_t magID  = 0;
uint8_t magCntl= 0;

/* 内部函数声明 */
static void Mag_write(uint8_t reg, uint8_t value);
static uint8_t Mag_read(uint8_t reg);
static void Mag_config(void);


uint8_t	ACC_GYRO_Offset1 = 0;//不自动校正
uint8_t MAG_Offset1=0;



/**
  * @brief  初始化 MPU9250
  * @note   包含对磁力计的初始化
  */
void Init_MPU9250(void)
{
  // 复位
  SPI1_ByteWrite(MPU9250_CS, PWR_MGMT_1, 0x80);
  delay_ms(200);

  // 读取 MPU9250 的 WHO_AM_I
  accID = SPI1_ByteRead(MPU9250_CS, WHO_AM_I);

  // 配置采样率、滤波等
  SPI1_ByteWrite(MPU9250_CS, SMPLRT_DIV, 0x00);      delay_ms(1);
  SPI1_ByteWrite(MPU9250_CS, CONFIG, 0x04);         delay_ms(1);
  SPI1_ByteWrite(MPU9250_CS, GYRO_CONFIG, 0x18);    delay_ms(1);
  SPI1_ByteWrite(MPU9250_CS, ACCEL_CONFIG, 0x18);   delay_ms(1);
  SPI1_ByteWrite(MPU9250_CS, ACCEL_CONFIG_2, 0x04); delay_ms(1);

  // I2C 主机控制相关
  SPI1_ByteWrite(MPU9250_CS, I2C_MST_CTRL, 0x0d);    delay_ms(1);
  SPI1_ByteWrite(MPU9250_CS, USER_CTRL, 0x20);      delay_ms(1);

  // 初始化磁力计
  Mag_write(MAG_CNTL1, 0x16);
  magCntl = Mag_read(MAG_CNTL1);
  magID   = Mag_read(MAG_ID);

  Mag_config(); 
}

/**
  * @brief  读取 MPU9250 的加速度、陀螺仪、磁力计数据
  *         使用 SPI 连续读寄存器的方式
  */
void READ_MPU9250(void)
{
  uint8_t tmpBuffer[21] = {0};

  // 连续读取 21 个字节：
  //   [0..5]: accel x/y/z
  //   [6..7]: 温度 (如果需要可解析)
  //   [8..13]: gyro x/y/z
  //   [14..20]: 磁力计 x/y/z + 状态位 (若配置为连续读取)
  SPI1_BufferRead(MPU9250_CS, ACCEL_XOUT_H, tmpBuffer, 21);

  // 加速度
  raw_acc.x  = (int16_t)((tmpBuffer[0] << 8) | tmpBuffer[1]);
  raw_acc.y  = (int16_t)((tmpBuffer[2] << 8) | tmpBuffer[3]);
  raw_acc.z  = (int16_t)((tmpBuffer[4] << 8) | tmpBuffer[5]);

  // 陀螺仪
  raw_gyro.x = (int16_t)((tmpBuffer[8]  << 8) | tmpBuffer[9]);
  raw_gyro.y = (int16_t)((tmpBuffer[10] << 8) | tmpBuffer[11]);
  raw_gyro.z = (int16_t)((tmpBuffer[12] << 8) | tmpBuffer[13]);

  // 磁力计 (注意：如果你的寄存器映射不同，可能需要调整顺序)
  raw_mag.x  = (int16_t)((tmpBuffer[15] << 8) | tmpBuffer[14]);
  raw_mag.y  = (int16_t)((tmpBuffer[17] << 8) | tmpBuffer[16]);
  raw_mag.z  = (int16_t)((tmpBuffer[19] << 8) | tmpBuffer[18]);
}

/* ------------------ 以下是内部静态函数 ------------------ */

/**
  * @brief  向磁力计的寄存器写入一个字节
  */
static void Mag_write(uint8_t reg, uint8_t value)
{
  SPI1_ByteWrite(MPU9250_CS, I2C_SLV0_ADDR, MAG_ADDRESS);    delay_us(200);
  SPI1_ByteWrite(MPU9250_CS, I2C_SLV0_REG,  reg);            delay_us(200);
  SPI1_ByteWrite(MPU9250_CS, I2C_SLV0_DO,   value);          delay_us(200);
  SPI1_ByteWrite(MPU9250_CS, I2C_SLV0_CTRL, 0x81);           delay_ms(2);   // 启用写
}

/**
  * @brief  从磁力计的寄存器读取一个字节
  */
static uint8_t Mag_read(uint8_t reg)
{
  SPI1_ByteWrite(MPU9250_CS, I2C_SLV0_ADDR, (MAG_ADDRESS | 0x80)); delay_us(200);
  SPI1_ByteWrite(MPU9250_CS, I2C_SLV0_REG,  reg);                  delay_us(200);
  SPI1_ByteWrite(MPU9250_CS, I2C_SLV0_CTRL, 0x81);                 delay_ms(2);  // 启用读
  return SPI1_ByteRead(MPU9250_CS, EXT_SENS_DATA_00);
}

/**
  * @brief  配置磁力计为连续读模式
  */
static void Mag_config(void)
{
  SPI1_ByteWrite(MPU9250_CS, I2C_SLV0_ADDR, (MAG_ADDRESS | 0x80)); delay_us(200);
  SPI1_ByteWrite(MPU9250_CS, I2C_SLV0_REG,  MAG_XOUT_L);           delay_us(200);
  SPI1_ByteWrite(MPU9250_CS, I2C_SLV0_CTRL, 0x87);                 delay_ms(4); // 连续读取 7 字节
}



void Do_ACC_GYRO_Offset(void)
{
	ACC_GYRO_Offset1=1;
}
void Do_MAG_Offset(void)
{
  MAG_Offset1=1;
} 
void ACC_GYRO_Offset(void)
{   static int32_t ACC_X=0,ACC_Y=0,ACC_Z=0;
    static int32_t GYRO_X=0,GYRO_Y=0,GYRO_Z=0;
    static uint8_t count_acc_gyro=0;    
	if(ACC_GYRO_Offset1)
	{ if(count_acc_gyro==0)
		{ 
			conf.offset_acc.x = 0;conf.offset_gyro.x = 0;
			conf.offset_acc.y = 0;conf.offset_gyro.y = 0;
			conf.offset_acc.z = 0;conf.offset_gyro.z = 0;
			ACC_X = 0;GYRO_X = 0;
			ACC_Y = 0;GYRO_Y = 0;
			ACC_Z = 0;GYRO_Z = 0;
			count_acc_gyro = 1;
		}
		else
		{
			count_acc_gyro++;
			ACC_X += acc.x;GYRO_X += gyro.x;
			ACC_Y += acc.y;GYRO_Y += gyro.y;
			ACC_Z += acc.z-2048;GYRO_Z += gyro.z;
		}
		if(count_acc_gyro==251)
		{	count_acc_gyro--;
			conf.offset_acc.x = ACC_X/count_acc_gyro;conf.offset_gyro.x = GYRO_X/count_acc_gyro;
			conf.offset_acc.y = ACC_Y/count_acc_gyro;conf.offset_gyro.y = GYRO_Y/count_acc_gyro;
			conf.offset_acc.z = ACC_Z/count_acc_gyro;conf.offset_gyro.z = GYRO_Z/count_acc_gyro;
//			SPIROM_SAVE();  
			count_acc_gyro = 0;
      ACC_GYRO_Offset1 = 0;
      				
		}	  
	}
}
void MAG_Offset(void)
{ static int16_t X_max,X_min,Y_max,Y_min,Z_max,Z_min;
  static uint16_t count_mag=0;
  if(MAG_Offset1)
    { if(count_mag==0)
       {  
				 X_max=X_min=Y_max=Y_min=Z_max=Z_min=0;
          count_mag=1;
        }
       else
       {  count_mag++;
          if(mag.x>X_max) X_max=mag.x;
          if(mag.x<X_min) X_min=mag.x;
          if(mag.y>Y_max) Y_max=mag.y;
          if(mag.y<Y_min) Y_min=mag.y;
				  if(mag.z>Z_max) Z_max=mag.z;
          if(mag.z<Z_min) Z_min=mag.z;
//          if(count_mag%200==0) LED2=!LED2;				 
       }
      if(count_mag==32000)
       {  conf.hys=(float)(X_max-X_min)/(Y_max-Y_min);
				  conf.hzs=(float)(X_max-X_min)/(Z_max-Z_min);
          conf.offset_mag.x =(X_max+X_min)/2;
          conf.offset_mag.y =(Y_max+Y_min)/2;	
          conf.offset_mag.z =(Z_max+Z_min)/2;				 
          count_mag=0;MAG_Offset1=0;
//				  SPIROM_SAVE();
//				  LED2=0;       			  
       }      
    }
}

#define GYR_FILTER 0.25f
#define ACC_FILTER 0.25f
#define MAG_FILTER 0.012f
static float gyr_fx[4],gyr_fy[4],gyr_fz[4];
static float acc_fx[4],acc_fy[4],acc_fz[4];
void sensor_data_prepare(void)
{
	gyr_fx[3]=raw_gyro.x; gyr_fy[3]=raw_gyro.y; gyr_fz[3]=raw_gyro.z;
	acc_fx[3]=raw_acc.x;  acc_fy[3]=raw_acc.y;  acc_fz[3]=raw_acc.z;
	for(uint8_t j=3;j>0;j--)
	{
		gyr_fx[j-1]+=GYR_FILTER*(gyr_fx[j]-gyr_fx[j-1]);
		gyr_fy[j-1]+=GYR_FILTER*(gyr_fy[j]-gyr_fy[j-1]);
		gyr_fz[j-1]+=GYR_FILTER*(gyr_fz[j]-gyr_fz[j-1]);
		acc_fx[j-1]+=ACC_FILTER*(acc_fx[j]-acc_fx[j-1]);	
		acc_fy[j-1]+=ACC_FILTER*(acc_fy[j]-acc_fy[j-1]);
		acc_fz[j-1]+=ACC_FILTER*(acc_fz[j]-acc_fz[j-1]);
	}
	gyro.x=gyr_fx[0]; gyro.y=gyr_fy[0]; gyro.z=gyr_fz[0];
	acc.x=acc_fx[0];  acc.y=acc_fy[0];  acc.z=acc_fz[0];
	mag.x=mag.x+MAG_FILTER*(raw_mag.x-mag.x);
	mag.y=mag.y+MAG_FILTER*(raw_mag.y-mag.y);
	mag.z=mag.z+MAG_FILTER*(raw_mag.z-mag.z);
	
	out_acc.x=acc.x-conf.offset_acc.x;
	out_acc.y=acc.y-conf.offset_acc.y;
	out_acc.z=acc.z-conf.offset_acc.z;
	out_gyro.x=gyro.x-conf.offset_gyro.x;
	out_gyro.y=gyro.y-conf.offset_gyro.y;
	out_gyro.z=gyro.z-conf.offset_gyro.z;
	out_mag.x= mag.x-conf.offset_mag.x;
	out_mag.y=(mag.y-conf.offset_mag.y)*conf.hys;
	out_mag.z=(mag.z-conf.offset_mag.z)*conf.hzs;
	ACC_GYRO_Offset();MAG_Offset();
	gyro_deg.x=out_gyro.x*0.0610351f; gyro_deg.y=out_gyro.y*0.0610351f; gyro_deg.z=out_gyro.z*0.0610351f;
	gyro_rad.x=gyro_deg.x*0.01745f;   gyro_rad.y=gyro_deg.y*0.01745f;   gyro_rad.z=gyro_deg.z*0.01745f;
}
