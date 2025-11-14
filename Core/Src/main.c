/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : 主程序体
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* 包含文件 ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "i2c2.h"
#include "gpio.h"
#include "stm32f1xx.h"
#include "bsp_debug_usart.h"
#include "bsp_adc_potentiometer.h"
#include "bsp_SysTick.h"

/* 私有包含 ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdatomic.h>
#include <string.h>

#include "oled.h"
#include "buzzer.h"
#include "mpu6050.h"
/* USER CODE END Includes */

/* 私有类型定义 -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* 私有定义 ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* 私有宏 -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* 私有变量 ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* 私有函数原型 -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* 私有用户代码 ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU 配置--------------------------------------------------------*/

  /* 复位所有外设，初始化 Flash 接口和 Systick。 */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* 配置系统时钟 */
  SystemClock_Config();

  /* 初始化USART1 配置模式为 115200 8-N-1 */
  DEBUG_USART_Config();

  /* 配置SysTick 为1ms中断一次 */
  SysTick_Init();

  /* 电位器ADC初始化 */
  Potentiometer_ADC_Init();
  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* 初始化所有配置的外设 */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_I2C2_Init();  // 初始化I2C2用于MPU6050
  /* USER CODE BEGIN 2 */

  /* 初始化蜂鸣器 */
  Buzzer_Init();

  /* 初始化 OLED 屏幕 */
  OLED_Init();

  /* 显示欢迎信息 */
  OLED_ShowString(80, 48, "P", 16);
  OLED_RefreshGram();
  HAL_Delay(1);
  OLED_ShowString(70, 42, "PR", 16);
  OLED_RefreshGram();
  HAL_Delay(1);
  OLED_ShowString(60, 36, "PRO", 16);
  OLED_RefreshGram();
  HAL_Delay(1);
  OLED_ShowString(50, 30, "PROJ", 16);
  OLED_RefreshGram();
  HAL_Delay(1);
  OLED_ShowString(40, 24, "PROJE", 16);
  OLED_RefreshGram();
  HAL_Delay(1);
  OLED_ShowString(30, 18, "PROJEC", 16);
  OLED_RefreshGram();
  HAL_Delay(1);
  OLED_ShowString(20, 12, "PROJECT", 16);
  OLED_RefreshGram();
  HAL_Delay(1);
  OLED_ShowString(10, 6, "PROJECT-", 16);
  OLED_RefreshGram();
  HAL_Delay(1);
  OLED_ShowString(0, 0, "PROJECT-L", 16);
  OLED_RefreshGram();

  /* 播放开机音乐 */
  Buzzer_PlayStartupMusic();

  /* 扫描I2C2总线查找MPU6050 */
  Usart_SendString("\r\n正在扫描I2C2总线...\r\n");
  MPU6050_Scan(&hi2c2);

  /* 初始化MPU6050 */
  const uint8_t mpu_status = MPU6050_Init(&hi2c2);
  if(mpu_status != 0)
  {
    Usart_SendString("[错误] MPU6050初始化失败！\r\n");
  }

  /* USER CODE END 2 */

  /* 无限循环 */
  /* USER CODE BEGIN WHILE */
  uint32_t count = 0; // 计数器
  uint8_t maxDc = 0; // 最大阻尼力
  uint8_t change = 0;

  /* MPU6050数据变量 */
  MPU6050_Data_t mpu_data;
  MPU6050_Physical_t mpu_physical;
  Usart_SendString("test");

  /* 清屏 */
  OLED_Clear();
  while (1)
  {
    const int dc = Potentiometer_ADC_Task();

    if(count % 10 == 0)
    {
      MPU6050_ReadData(&hi2c2, &mpu_data);
      MPU6050_ConvertData(&mpu_data, &mpu_physical);

      // 通过串口打印MPU6050数据
      char buffer[200];  // 用于格式化字符串

      Usart_SendString("\r\n===== MPU6050数据 =====\r\n");
      Usart_SendString("加速度计 (g):\r\n");
      sprintf(buffer, "  X: %.3f  Y: %.3f  Z: %.3f\r\n",
             mpu_physical.Accel_X, mpu_physical.Accel_Y, mpu_physical.Accel_Z);
      Usart_SendString(buffer);

      Usart_SendString("陀螺仪 (°/s):\r\n");
      sprintf(buffer, "  X: %.3f  Y: %.3f  Z: %.3f\r\n",
             mpu_physical.Gyro_X, mpu_physical.Gyro_Y, mpu_physical.Gyro_Z);
      Usart_SendString(buffer);

      sprintf(buffer, "温度: %.2f ℃\r\n", mpu_physical.Temperature);
      Usart_SendString(buffer);

      Usart_SendString("====================\r\n\r\n");
    }

    if (dc > maxDc) {
      maxDc = dc;
    }

    /* 显示标题 */
    if (change == 0) {
      char result[20];
      strcpy(result, "");
      for (int i = 0; i < 5 - count % 10; i++) {
        strcat(result, ".");
      }
      strcat(result, "SUPER-MRC");
      for (int i = 0; i < count % 10; i++) {
        strcat(result, ".");
      }
      OLED_ShowString(0, 0, result, 16);
      if (count % 10 == 4) {
        change ++;
      }
    } else {
      char result[20];
      strcpy(result, "");
      for (int i = 0; i < count % 10 - 5; i++) {
        strcat(result, ".");
      }
      strcat(result, "SUPER-MRC");
      for (int i = 0; i < 5 - (count % 10 - 5); i++) {
        strcat(result, ".");
      }
      OLED_ShowString(0, 0, result, 16);
      if (count % 10 == 9) {
        change --;
      }
    }

    OLED_ShowString(0, 16, "NOW-DC:", 16);
    OLED_ShowNum(60, 16, dc, 3, 16);
    OLED_ShowString(85, 16, "%", 16);
    /* 显示最大阻尼 */
    OLED_ShowString(0, 32, "MAX-DC:", 16);
    OLED_ShowNum(60, 32, maxDc, 3, 16);
    OLED_ShowString(85, 32, "%", 16);

    /* 刷新显示 */
    OLED_RefreshGram();

    /* 计数蜂鸣 */
    // if (count % 100 == 0 && count > 0)
    // {
    //   Buzzer_Beep(50);  // 短鸣50ms
    // }

    /* 计数器递增 */
    count++;
    if (count > 99999) {
      count = 0;
    }
  }
  /* USER CODE END 3 */
}

/**
  * @brief 系统时钟配置
  * @retval 无
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** 根据 RCC_OscInitTypeDef 结构体中指定的参数
  * 初始化 RCC 振荡器。
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** 初始化 CPU、AHB 和 APB 总线时钟
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  在发生错误时执行此函数。
  * @retval 无
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* 用户可以添加自己的实现来报告 HAL 错误返回状态 */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  报告发生 assert_param 错误的源文件名和行号
  * @param  file: 指向源文件名的指针
  * @param  line: assert_param 错误行号
  * @retval 无
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* 用户可以添加自己的实现来报告文件名和行号，
     例如：printf("错误的参数值：文件 %s 第 %d 行\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
