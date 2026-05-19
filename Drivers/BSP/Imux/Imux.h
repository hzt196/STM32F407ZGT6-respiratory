#ifndef _IMU_H_
#define	_IMU_H_
#include "main.h"
/******************************************************************************
							全局函数声明
*******************************************************************************/
void IMUupdate_1(float gx, float gy, float gz, float ax, float ay, float az);
void Get_Eulerian_Angle_1(struct _out_angle *Angle);
void stateInit_1(void);

void IMUupdate(float gx, float gy, float gz, float ax, float ay, float az);
void Get_Eulerian_Angle(struct _out_angle *Angle);
void stateInit(void);
#endif

