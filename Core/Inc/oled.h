/**
  ******************************************************************************
  * @file    oled.h
  * @brief   SSD1306 OLED 驱动头文件
  * @note    支持 0.96 英寸 128x64 OLED 屏幕（I2C 接口）
  ******************************************************************************
  */

#ifndef __OLED_H
#define __OLED_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "i2c.h"

/* OLED 屏幕尺寸定义 */
#define OLED_WIDTH      128    // OLED 宽度（像素）
#define OLED_HEIGHT     64     // OLED 高度（像素）
#define OLED_PAGE       8      // OLED 页数（64/8=8）

/* OLED I2C 地址（7位地址） */
#define OLED_ADDRESS    (OLED_SLAVER_ADDR << 1)  // 左移1位变为8位地址

/* OLED 命令/数据标志 */
#define OLED_CMD        0x00   // 写命令
#define OLED_DATA       0x40   // 写数据

/* 基本函数 */
void OLED_Init(void);                                    // 初始化 OLED
void OLED_Clear(void);                                   // 清屏
void OLED_Display_On(void);                              // 开启显示
void OLED_Display_Off(void);                             // 关闭显示
void OLED_RefreshGram(void);                             // 刷新显存到屏幕

/* 显示位置设置 */
void OLED_SetPos(uint8_t x, uint8_t y);                  // 设置显示位置

/* 显示控制 */
void OLED_DisplayOn(void);                               // 开启显示
void OLED_DisplayOff(void);                              // 关闭显示

/* 绘图函数 */
void OLED_DrawPoint(uint8_t x, uint8_t y, uint8_t t);   // 画点
void OLED_DrawLine(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, uint8_t t); // 画线
void OLED_DrawCircle(uint8_t x, uint8_t y, uint8_t r);  // 画圆
void OLED_Fill(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, uint8_t dot); // 填充区域

/* 字符显示函数 */
void OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t size); // 显示单个字符
void OLED_ShowString(uint8_t x, uint8_t y, const char *str, uint8_t size); // 显示字符串
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len, uint8_t size); // 显示数字

/* 中文显示函数 */
void OLED_ShowChinese(uint8_t x, uint8_t y, uint8_t num); // 显示汉字

#ifdef __cplusplus
}
#endif

#endif /* __OLED_H */
