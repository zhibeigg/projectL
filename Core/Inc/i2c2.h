/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    i2c2.h
  * @brief   此文件包含 i2c2.c 文件的所有函数原型
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* 防止递归包含 -------------------------------------*/
#ifndef __I2C2_H__
#define __I2C2_H__

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 ------------------------------------------------------------------*/
#include "main.h"

#define MPU6050_ADDR 0xD0  // MPU6050 I2C地址 (AD0=0时为0x68，左移1位后为0xD0)
#define I2C2_TIMEOUT 100

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern I2C_HandleTypeDef hi2c2;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

void MX_I2C2_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __I2C2_H__ */
