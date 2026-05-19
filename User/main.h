/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
struct Vector3i
{
	int16_t x;
	int16_t y;
	int16_t z;
};
struct Vector3f
{
	float x;
	float y;
	float z;
};
struct _out_angle
{
	float roll;
	float pitch;
	float yaw;
};
typedef struct {
 struct Vector3i  offset_acc;	
 struct Vector3i  offset_gyro;
 struct Vector3i  offset_mag;
 float hys;
 float hzs;	
 int16_t data_x
} conf_t;
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern struct Vector3i  raw_acc_1,raw_gyro_1,raw_mag_1;
extern struct Vector3f  acc_1,gyro_1,mag_1;
extern struct Vector3f  out_acc_1,out_gyro_1,out_mag_1;
extern struct Vector3f gyro_rad_1,gyro_deg_1;
extern conf_t conf_1;
extern struct _out_angle out_angle_1;

extern struct Vector3i  raw_acc,raw_gyro,raw_mag;
extern struct Vector3f  acc,gyro,mag;
extern struct Vector3f  out_acc,out_gyro,out_mag;
extern struct Vector3f gyro_rad,gyro_deg;
extern conf_t conf;
extern struct _out_angle out_angle;



/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
