/**
  ******************************************************************************
  * @file    mpu6050.c
  * @brief   MPU6050六轴传感器驱动实现
  ******************************************************************************
  */

#include "mpu6050.h"
#include "bsp_debug_usart.h"  // 用于串口输出
#include <stdio.h>  // 用于sprintf

/**
  * @brief  MPU6050初始化
  * @param  hi2c: I2C句柄指针
  * @retval 0-成功, 1-失败
  */
uint8_t MPU6050_Init(I2C_HandleTypeDef *hi2c)
{
    char buffer[100];  // 用于sprintf格式化

    Usart_SendString("\r\n=== MPU6050初始化开始 ===\r\n");

    // 检查WHO_AM_I寄存器，应该返回0x68
    uint8_t check = MPU6050_ReadByte(hi2c, MPU6050_REG_WHO_AM_I);
    sprintf(buffer, "WHO_AM_I寄存器: 0x%02X (应为0x68)\r\n", check);
    Usart_SendString(buffer);

    if(check == 0x68)
    {
        Usart_SendString("MPU6050检测成功！\r\n");

        // 1. 唤醒MPU6050（默认处于睡眠模式）
        uint8_t data = 0x00;  // 清除SLEEP位
        MPU6050_WriteByte(hi2c, MPU6050_REG_PWR_MGMT_1, data);
        HAL_Delay(10);
        Usart_SendString("MPU6050已唤醒\r\n");

        // 2. 配置采样率分频器 (1kHz / (1 + 7) = 125Hz)
        data = 0x07;
        MPU6050_WriteByte(hi2c, MPU6050_REG_SMPLRT_DIV, data);
        Usart_SendString("采样率设置: 125Hz\r\n");

        // 3. 配置数字低通滤波器
        data = 0x06;  // 5Hz带宽
        MPU6050_WriteByte(hi2c, MPU6050_REG_CONFIG, data);
        Usart_SendString("低通滤波器: 5Hz\r\n");

        // 4. 配置加速度计量程 ±2g
        data = 0x00;  // ±2g
        MPU6050_WriteByte(hi2c, MPU6050_REG_ACCEL_CONFIG, data);
        Usart_SendString("加速度计量程: ±2g\r\n");

        // 5. 配置陀螺仪量程 ±250°/s
        data = 0x00;  // ±250°/s
        MPU6050_WriteByte(hi2c, MPU6050_REG_GYRO_CONFIG, data);
        Usart_SendString("陀螺仪量程: ±250°/s\r\n");

        // 6. 禁用中断
        data = 0x00;
        MPU6050_WriteByte(hi2c, MPU6050_REG_INT_ENABLE, data);

        Usart_SendString("=== MPU6050初始化完成 ===\r\n\r\n");
        return 0;
    }
    else
    {
        Usart_SendString("[错误] MPU6050未响应或地址错误！\r\n");
        Usart_SendString("请检查:\r\n");
        Usart_SendString("  1. I2C连接是否正确 (SDA-PB11, SCL-PB10)\r\n");
        Usart_SendString("  2. MPU6050电源是否连接\r\n");
        Usart_SendString("  3. AD0引脚是否接地 (地址0x68)\r\n");
        Usart_SendString("=== MPU6050初始化失败 ===\r\n\r\n");
        return 1;
    }
}

/**
  * @brief  从MPU6050读取一个字节
  * @param  hi2c: I2C句柄指针
  * @param  reg: 寄存器地址
  * @retval 读取的数据
  */
uint8_t MPU6050_ReadByte(I2C_HandleTypeDef *hi2c, uint8_t reg)
{
    uint8_t data;
    HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, HAL_MAX_DELAY);
    return data;
}

/**
  * @brief  向MPU6050写入一个字节
  * @param  hi2c: I2C句柄指针
  * @param  reg: 寄存器地址
  * @param  data: 要写入的数据
  */
void MPU6050_WriteByte(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t data)
{
    HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, HAL_MAX_DELAY);
}

/**
  * @brief  从MPU6050读取所有传感器数据
  * @param  hi2c: I2C句柄指针
  * @param  data: 数据结构指针
  */
void MPU6050_ReadData(I2C_HandleTypeDef *hi2c, MPU6050_Data_t *data)
{
    uint8_t buffer[14];

    // 从0x3B开始连续读取14个字节
    // 加速度X,Y,Z (6字节) + 温度 (2字节) + 陀螺仪X,Y,Z (6字节)
    HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, MPU6050_REG_ACCEL_XOUT_H,
                     I2C_MEMADD_SIZE_8BIT, buffer, 14, HAL_MAX_DELAY);

    // 组合高低字节（大端序）
    data->Accel_X = (int16_t)(buffer[0] << 8 | buffer[1]);
    data->Accel_Y = (int16_t)(buffer[2] << 8 | buffer[3]);
    data->Accel_Z = (int16_t)(buffer[4] << 8 | buffer[5]);
    data->Temperature = (int16_t)(buffer[6] << 8 | buffer[7]);
    data->Gyro_X = (int16_t)(buffer[8] << 8 | buffer[9]);
    data->Gyro_Y = (int16_t)(buffer[10] << 8 | buffer[11]);
    data->Gyro_Z = (int16_t)(buffer[12] << 8 | buffer[13]);
}

/**
  * @brief  转换原始数据为物理量
  * @param  raw: 原始数据指针
  * @param  physical: 物理量数据指针
  */
void MPU6050_ConvertData(MPU6050_Data_t *raw, MPU6050_Physical_t *physical)
{
    // 加速度计灵敏度: ±2g时为16384 LSB/g
    physical->Accel_X = (float)raw->Accel_X / 16384.0f;
    physical->Accel_Y = (float)raw->Accel_Y / 16384.0f;
    physical->Accel_Z = (float)raw->Accel_Z / 16384.0f;

    // 陀螺仪灵敏度: ±250°/s时为131 LSB/(°/s)
    physical->Gyro_X = (float)raw->Gyro_X / 131.0f;
    physical->Gyro_Y = (float)raw->Gyro_Y / 131.0f;
    physical->Gyro_Z = (float)raw->Gyro_Z / 131.0f;

    // 温度计算: Temperature = (TEMP_OUT / 340) + 36.53
    physical->Temperature = ((float)raw->Temperature / 340.0f) + 36.53f;
}

/**
  * @brief  扫描I2C总线查找MPU6050
  * @param  hi2c: I2C句柄指针
  */
void MPU6050_Scan(I2C_HandleTypeDef *hi2c)
{
    char buffer[100];  // 用于sprintf格式化

    Usart_SendString("\r\n=== I2C总线扫描 (查找MPU6050) ===\r\n");
    Usart_SendString("扫描I2C总线...\r\n\r\n");

    uint8_t devices_found = 0;

    for(uint8_t addr = 1; addr < 128; addr++)
    {
        HAL_StatusTypeDef result = HAL_I2C_IsDeviceReady(hi2c, addr << 1, 1, 10);

        if(result == HAL_OK)
        {
            sprintf(buffer, "发现I2C设备！地址: 0x%02X (8位: 0x%02X)\r\n", addr, addr << 1);
            Usart_SendString(buffer);
            devices_found++;

            // 检查是否为MPU6050
            if(addr == 0x68 || addr == 0x69)
            {
                Usart_SendString("  -> 这是MPU6050的地址！\r\n");
            }
        }
    }

    if(devices_found == 0)
    {
        Usart_SendString("\r\n[警告] 未发现任何I2C设备！\r\n");
        Usart_SendString("请检查:\r\n");
        Usart_SendString("  1. MPU6050是否正确连接到PB10(SCL)和PB11(SDA)\r\n");
        Usart_SendString("  2. MPU6050电源是否连接(VCC和GND)\r\n");
        Usart_SendString("  3. I2C上拉电阻是否存在(通常板载或外部4.7K)\r\n");
    }
    else
    {
        sprintf(buffer, "\r\n共发现 %d 个I2C设备\r\n", devices_found);
        Usart_SendString(buffer);
    }

    Usart_SendString("=== I2C总线扫描结束 ===\r\n\r\n");
}
