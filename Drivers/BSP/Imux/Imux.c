#include "Imux.h"
#include "math.h"
#include "mpu9250.h"
#include "./SYSTEM/delay/delay.h"
float q0=1, q1=0, q2=0, q3=0;     	// 四元数
float exInt = 0, eyInt = 0, ezInt = 0;// 误差积分累计值
// ==================================================================================
// 描述:
// 必须定义'halfT '为周期的一半，以及滤波器的参数Kp和Ki
// 四元数'q0', 'q1', 'q2', 'q3'定义为全局变量
// 需要在每一个采样周期调用'IMUupdate()'函数
// 陀螺仪数据单位是弧度/秒，加速度计的单位无关重要，因为会被规范化
// ==================================================================================
#define Kp 	1.0f    // 比例常数
#define Ki 	0.001f  // 积分常数
#define halfT 0.001f//半周期
#define T	0.002f  // 周期为2ms
// ================================================================================== 
// ==================================================================================
// 函数原型：void IMUupdate(float gx, float gy, float gz, float ax, float ay, float az) 
// 功        能：互补滤波进行姿态解算
// 输        入：陀螺仪数据及加速度计数据
// ==================================================================================
void IMUupdate_1(float gx, float gy, float gz, float ax, float ay, float az) 
{	float norm;
	float vx, vy, vz;
	float ex, ey, ez;	
  //四元数积分，求得当前的姿态
	float q0_last = q0;	
	float q1_last = q1;	
	float q2_last = q2;	
	float q3_last = q3;	

	//把加速度计的三维向量转成单位向量
	norm = sqrtf(ax*ax + ay*ay + az*az);
	ax = ax/norm;
	ay = ay/norm;
	az = az/norm;

	//估计重力加速度方向在飞行器坐标系中的表示，为四元数表示的旋转矩阵的第三行
	vx = 2*(q1*q3 - q0*q2);
	vy = 2*(q0*q1 + q2*q3);
	vz = q0*q0 - q1*q1 - q2*q2 + q3*q3;

	//加速度计读取的方向与重力加速度方向的差值，用向量叉乘计算
	ex = ay*vz - az*vy;
	ey = az*vx - ax*vz;
	ez = ax*vy - ay*vx;

	//误差累积，已与积分常数相乘
	exInt = exInt + ex*Ki;
	eyInt = eyInt + ey*Ki;
	ezInt = ezInt + ez*Ki;

	//用叉积误差来做PI修正陀螺零偏，即抵消陀螺读数中的偏移量	
	gx = gx + Kp*ex + exInt;
	gy = gy + Kp*ey + eyInt;
	gz = gz + Kp*ez + ezInt;
	//一阶近似算法
	q0 = q0_last + (-q1_last*gx - q2_last*gy - q3_last*gz)*halfT;
	q1 = q1_last + ( q0_last*gx + q2_last*gz - q3_last*gy)*halfT;
	q2 = q2_last + ( q0_last*gy - q1_last*gz + q3_last*gx)*halfT;
	q3 = q3_last + ( q0_last*gz + q1_last*gy - q2_last*gx)*halfT; 

//	//二阶近似算法
//	float delta2 = (gx*gx + gy*gy + gz*gz)*T*T;
//	q0 = q0_last*(1-delta2/8) + (-q1_last*gx - q2_last*gy - q3_last*gz)*halfT;
//	q1 = q1_last*(1-delta2/8) + ( q0_last*gx + q2_last*gz - q3_last*gy)*halfT;
//	q2 = q2_last*(1-delta2/8) + ( q0_last*gy - q1_last*gz + q3_last*gx)*halfT;
//	q3 = q3_last*(1-delta2/8) + ( q0_last*gz + q1_last*gy - q2_last*gx)*halfT;
			
	//四元数规范化
	norm = sqrtf(q0*q0 + q1*q1 + q2*q2 + q3*q3);
	q0 = q0/norm;
	q1 = q1/norm;
	q2 = q2/norm;
	q3 = q3/norm;	
}
/******************************************************************************
函数原型：	void Get_Eulerian_Angle(struct _out_angle *angle)
功    能：	四元数转欧拉角
*******************************************************************************/ 
void Get_Eulerian_Angle_1(struct _out_angle *Angle)
{	float p,r,Mx,My;
	float amagx,amagy,amagz;
	float mag_yaw,err0;
	static float K=0.1;
  static float last_yaw,dt=0.002f;
	Angle->roll  =  atan2(2.0f*(q0*q1 + q2*q3),q0*q0 - q1*q1 - q2*q2 + q3*q3)*57.3f;
	Angle->pitch =  asin (2.0f*(q0*q2 - q1*q3))*57.3f;
//  Angle->yaw   =  atan2(2.0f*(q0*q3 + q1*q2),q0*q0 + q1*q1 - q2*q2 - q3*q3)*57.3f;
	
	p=Angle->pitch/57.3f;
	r=Angle->roll/57.3f;
	amagx=out_mag_1.y;  //坐标轴转换，地磁坐标轴转加速度坐标轴，针对mpu9250,其他型号需要看硬件轴向
	amagy=out_mag_1.x;
	amagz=-out_mag_1.z; //坐标轴转换，地磁坐标轴转加速度坐标轴，针对mpu9250,其他型号需要看硬件轴向
	Mx=cos(p)*amagx+sin(p)*sin(r)*amagy+sin(p)*cos(r)*amagz;
	My=cos(r)*amagy-sin(r)*amagz;
	mag_yaw  = atan2(Mx,My)*57.3f;
	
	err0=mag_yaw-last_yaw;
  if(err0>=356||err0<=-356)Angle->yaw=-Angle->yaw;     
  Angle->yaw=(1-K)*(Angle->yaw+gyro_deg_1.z*dt)+K*mag_yaw;
  last_yaw=mag_yaw;
}
void stateInit_1(void)
{ int i;
	for(i=0;i<500;i++)
	{	 READ_MPU9250_1();	
	   sensor_data_prepare_1();
	  // delay_ms(1);
	}
}



void IMUupdate(float gx, float gy, float gz, float ax, float ay, float az) 
{	float norm;
	float vx, vy, vz;
	float ex, ey, ez;	
  //四元数积分，求得当前的姿态
	float q0_last = q0;	
	float q1_last = q1;	
	float q2_last = q2;	
	float q3_last = q3;	

	//把加速度计的三维向量转成单位向量
	norm = sqrtf(ax*ax + ay*ay + az*az);
	ax = ax/norm;
	ay = ay/norm;
	az = az/norm;

	//估计重力加速度方向在飞行器坐标系中的表示，为四元数表示的旋转矩阵的第三行
	vx = 2*(q1*q3 - q0*q2);
	vy = 2*(q0*q1 + q2*q3);
	vz = q0*q0 - q1*q1 - q2*q2 + q3*q3;

	//加速度计读取的方向与重力加速度方向的差值，用向量叉乘计算
	ex = ay*vz - az*vy;
	ey = az*vx - ax*vz;
	ez = ax*vy - ay*vx;

	//误差累积，已与积分常数相乘
	exInt = exInt + ex*Ki;
	eyInt = eyInt + ey*Ki;
	ezInt = ezInt + ez*Ki;

	//用叉积误差来做PI修正陀螺零偏，即抵消陀螺读数中的偏移量	
	gx = gx + Kp*ex + exInt;
	gy = gy + Kp*ey + eyInt;
	gz = gz + Kp*ez + ezInt;
	//一阶近似算法
	q0 = q0_last + (-q1_last*gx - q2_last*gy - q3_last*gz)*halfT;
	q1 = q1_last + ( q0_last*gx + q2_last*gz - q3_last*gy)*halfT;
	q2 = q2_last + ( q0_last*gy - q1_last*gz + q3_last*gx)*halfT;
	q3 = q3_last + ( q0_last*gz + q1_last*gy - q2_last*gx)*halfT; 

//	//二阶近似算法
//	float delta2 = (gx*gx + gy*gy + gz*gz)*T*T;
//	q0 = q0_last*(1-delta2/8) + (-q1_last*gx - q2_last*gy - q3_last*gz)*halfT;
//	q1 = q1_last*(1-delta2/8) + ( q0_last*gx + q2_last*gz - q3_last*gy)*halfT;
//	q2 = q2_last*(1-delta2/8) + ( q0_last*gy - q1_last*gz + q3_last*gx)*halfT;
//	q3 = q3_last*(1-delta2/8) + ( q0_last*gz + q1_last*gy - q2_last*gx)*halfT;
			
	//四元数规范化
	norm = sqrtf(q0*q0 + q1*q1 + q2*q2 + q3*q3);
	q0 = q0/norm;
	q1 = q1/norm;
	q2 = q2/norm;
	q3 = q3/norm;	
}
/******************************************************************************
函数原型：	void Get_Eulerian_Angle(struct _out_angle *angle)
功    能：	四元数转欧拉角
*******************************************************************************/ 
void Get_Eulerian_Angle(struct _out_angle *Angle)
{	float p,r,Mx,My;
	float amagx,amagy,amagz;
	float mag_yaw,err0;
	static float K=0.1;
  static float last_yaw,dt=0.002f;
	Angle->roll  =  atan2(2.0f*(q0*q1 + q2*q3),q0*q0 - q1*q1 - q2*q2 + q3*q3)*57.3f;
	Angle->pitch =  asin (2.0f*(q0*q2 - q1*q3))*57.3f;
//  Angle->yaw   =  atan2(2.0f*(q0*q3 + q1*q2),q0*q0 + q1*q1 - q2*q2 - q3*q3)*57.3f;
	
	p=Angle->pitch/57.3f;
	r=Angle->roll/57.3f;
	amagx=out_mag.y;  //坐标轴转换，地磁坐标轴转加速度坐标轴，针对mpu9250,其他型号需要看硬件轴向
	amagy=out_mag.x;
	amagz=-out_mag.z; //坐标轴转换，地磁坐标轴转加速度坐标轴，针对mpu9250,其他型号需要看硬件轴向
	Mx=cos(p)*amagx+sin(p)*sin(r)*amagy+sin(p)*cos(r)*amagz;
	My=cos(r)*amagy-sin(r)*amagz;
	mag_yaw  = atan2(Mx,My)*57.3f;
	
	err0=mag_yaw-last_yaw;
  if(err0>=356||err0<=-356)Angle->yaw=-Angle->yaw;     
  Angle->yaw=(1-K)*(Angle->yaw+gyro_deg.z*dt)+K*mag_yaw;
  last_yaw=mag_yaw;
}
void stateInit(void)
{ int i;
	for(i=0;i<500;i++)
	{	 READ_MPU9250();	
	   sensor_data_prepare();
	  // delay_ms(1);
	}
}

