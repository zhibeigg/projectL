/**
  ******************************************************************************
  * @file    mpu6050.h
  * @brief   MPU6050六轴传感器驱动头文件
  ******************************************************************************
  * @attention
  *
  * MPU6050寄存器地址和功能定义
  * 支持加速度计、陀螺仪数据读取
  *
  ******************************************************************************
  */

#ifndef __MPU6050_H
#define __MPU6050_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

/* MPU6050 I2C地址 (AD0引脚接GND时为0x68) */
#define MPU6050_ADDR        0xD0    // 0x68 << 1 (7位地址左移1位)

/* MPU6050寄存器地址 */
#define MPU6050_REG_SMPLRT_DIV      0x19    // 采样率分频器
#define MPU6050_REG_CONFIG          0x1A    // 配置寄存器
#define MPU6050_REG_GYRO_CONFIG     0x1B    // 陀螺仪配置
#define MPU6050_REG_ACCEL_CONFIG    0x1C    // 加速度计配置
#define MPU6050_REG_INT_ENABLE      0x38    // 中断使能
#define MPU6050_REG_ACCEL_XOUT_H    0x3B    // 加速度X轴高字节
#define MPU6050_REG_ACCEL_XOUT_L    0x3C    // 加速度X轴低字节
#define MPU6050_REG_ACCEL_YOUT_H    0x3D    // 加速度Y轴高字节
#define MPU6050_REG_ACCEL_YOUT_L    0x3E    // 加速度Y轴低字节
#define MPU6050_REG_ACCEL_ZOUT_H    0x3F    // 加速度Z轴高字节
#define MPU6050_REG_ACCEL_ZOUT_L    0x40    // 加速度Z轴低字节
#define MPU6050_REG_TEMP_OUT_H      0x41    // 温度高字节
#define MPU6050_REG_TEMP_OUT_L      0x42    // 温度低字节
#define MPU6050_REG_GYRO_XOUT_H     0x43    // 陀螺仪X轴高字节
#define MPU6050_REG_GYRO_XOUT_L     0x44    // 陀螺仪X轴低字节
#define MPU6050_REG_GYRO_YOUT_H     0x45    // 陀螺仪Y轴高字节
#define MPU6050_REG_GYRO_YOUT_L     0x46    // 陀螺仪Y轴低字节
#define MPU6050_REG_GYRO_ZOUT_H     0x47    // 陀螺仪Z轴高字节
#define MPU6050_REG_GYRO_ZOUT_L     0x48    // 陀螺仪Z轴低字节
#define MPU6050_REG_PWR_MGMT_1      0x6B    // 电源管理1
#define MPU6050_REG_WHO_AM_I        0x75    // 器件ID寄存器

/* MPU6050数据结构 */
typedef struct {
    int16_t Accel_X;        // 加速度X轴原始数据
    int16_t Accel_Y;        // 加速度Y轴原始数据
    int16_t Accel_Z;        // 加速度Z轴原始数据
    int16_t Gyro_X;         // 陀螺仪X轴原始数据
    int16_t Gyro_Y;         // 陀螺仪Y轴原始数据
    int16_t Gyro_Z;         // 陀螺仪Z轴原始数据
    int16_t Temperature;    // 温度原始数据
} MPU6050_Data_t;

/* 换算后的物理量 */
typedef struct {
    float Accel_X;          // 加速度X (g)
    float Accel_Y;          // 加速度Y (g)
    float Accel_Z;          // 加速度Z (g)
    float Gyro_X;           // 角速度X (°/s)
    float Gyro_Y;           // 角速度Y (°/s)
    float Gyro_Z;           // 角速度Z (°/s)
    float Temperature;      // 温度 (℃)
} MPU6050_Physical_t;

/* 函数声明 */
uint8_t MPU6050_Init(I2C_HandleTypeDef *hi2c);
uint8_t MPU6050_ReadByte(I2C_HandleTypeDef *hi2c, uint8_t reg);
void MPU6050_WriteByte(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t data);
void MPU6050_ReadData(I2C_HandleTypeDef *hi2c, MPU6050_Data_t *data);
void MPU6050_ConvertData(MPU6050_Data_t *raw, MPU6050_Physical_t *physical);
void MPU6050_Scan(I2C_HandleTypeDef *hi2c);

#endif /* __MPU6050_H */
