/**
  ******************************************************************************
  * @file    oled.c
  * @brief   SSD1306 OLED 驱动实现文件
  * @note    支持 0.96 英寸 128x64 OLED 屏幕（I2C 接口）
  ******************************************************************************
  */

#include "oled.h"
#include "oledfont.h"
#include <stdlib.h>
#include <string.h>

/* OLED 显存缓冲区：128x64/8 = 1024 字节 */
static uint8_t OLED_GRAM[OLED_HEIGHT / 8][OLED_WIDTH];

/**
  * @brief  向 OLED 写入一个字节
  * @param  dat: 要写入的数据
  * @param  cmd: 数据/命令标志 (OLED_DATA 或 OLED_CMD)
  * @retval None
  */
static void OLED_WriteByte(uint8_t dat, uint8_t cmd)
{
    uint8_t data[2];
    data[0] = cmd;
    data[1] = dat;
    HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDRESS, data, 2, IIC_TIMEOUT);
}

/**
  * @brief  设置显示位置
  * @param  x: X坐标 (0-127)
  * @param  y: Y坐标页 (0-7)
  * @retval None
  */
void OLED_SetPos(uint8_t x, uint8_t y)
{
    OLED_WriteByte(0xB0 + y, OLED_CMD);                // 设置页地址
    OLED_WriteByte(((x & 0xF0) >> 4) | 0x10, OLED_CMD); // 设置列地址高4位
    OLED_WriteByte(x & 0x0F, OLED_CMD);                 // 设置列地址低4位
}

/**
  * @brief  开启 OLED 显示
  * @retval None
  */
void OLED_DisplayOn(void)
{
    OLED_WriteByte(0x8D, OLED_CMD); // 电荷泵设置
    OLED_WriteByte(0x14, OLED_CMD); // 开启电荷泵
    OLED_WriteByte(0xAF, OLED_CMD); // 开启显示
}

/**
  * @brief  关闭 OLED 显示
  * @retval None
  */
void OLED_DisplayOff(void)
{
    OLED_WriteByte(0x8D, OLED_CMD); // 电荷泵设置
    OLED_WriteByte(0x10, OLED_CMD); // 关闭电荷泵
    OLED_WriteByte(0xAE, OLED_CMD); // 关闭显示
}

/**
  * @brief  刷新显存到 OLED
  * @retval None
  */
void OLED_RefreshGram(void)
{
    uint8_t i, j;
    for (i = 0; i < OLED_PAGE; i++)
    {
        OLED_SetPos(0, i);
        for (j = 0; j < OLED_WIDTH; j++)
        {
            OLED_WriteByte(OLED_GRAM[i][j], OLED_DATA);
        }
    }
}

/**
  * @brief  清空屏幕
  * @retval None
  */
void OLED_Clear(void)
{
    memset(OLED_GRAM, 0, sizeof(OLED_GRAM));
    OLED_RefreshGram();
}

/**
  * @brief  画点
  * @param  x: X坐标 (0-127)
  * @param  y: Y坐标 (0-63)
  * @param  t: 1-填充 0-清空
  * @retval None
  */
void OLED_DrawPoint(uint8_t x, uint8_t y, uint8_t t)
{
    uint8_t page, offset;
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT)
        return;

    page = y / 8;
    offset = y % 8;

    if (t)
        OLED_GRAM[page][x] |= (1 << offset);
    else
        OLED_GRAM[page][x] &= ~(1 << offset);
}

/**
  * @brief  画线
  * @param  x1,y1: 起点坐标
  * @param  x2,y2: 终点坐标
  * @param  t: 1-填充 0-清空
  * @retval None
  */
void OLED_DrawLine(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, uint8_t t)
{
    uint16_t i;
    int16_t dx, dy, ux, uy, x, y, eps;

    dx = x2 - x1;
    dy = y2 - y1;
    ux = ((dx > 0) << 1) - 1;
    uy = ((dy > 0) << 1) - 1;
    x = x1;
    y = y1;
    eps = 0;
    dx = abs(dx);
    dy = abs(dy);

    if (dx > dy)
    {
        for (i = 0; i <= dx; i++)
        {
            OLED_DrawPoint(x, y, t);
            eps += dy;
            if ((eps << 1) >= dx)
            {
                y += uy;
                eps -= dx;
            }
            x += ux;
        }
    }
    else
    {
        for (i = 0; i <= dy; i++)
        {
            OLED_DrawPoint(x, y, t);
            eps += dx;
            if ((eps << 1) >= dy)
            {
                x += ux;
                eps -= dy;
            }
            y += uy;
        }
    }
}

/**
  * @brief  画圆
  * @param  x,y: 圆心坐标
  * @param  r: 半径
  * @retval None
  */
void OLED_DrawCircle(uint8_t x, uint8_t y, uint8_t r)
{
    int16_t a = 0;
    int16_t b = r;
    int16_t di = 3 - (r << 1);

    while (a <= b)
    {
        OLED_DrawPoint(x - b, y - a, 1);
        OLED_DrawPoint(x + b, y - a, 1);
        OLED_DrawPoint(x - a, y + b, 1);
        OLED_DrawPoint(x - b, y - a, 1);
        OLED_DrawPoint(x - a, y - b, 1);
        OLED_DrawPoint(x + b, y + a, 1);
        OLED_DrawPoint(x + a, y - b, 1);
        OLED_DrawPoint(x + a, y + b, 1);
        OLED_DrawPoint(x - b, y + a, 1);
        a++;

        if (di < 0)
            di += 4 * a + 6;
        else
        {
            di += 10 + 4 * (a - b);
            b--;
        }

        OLED_DrawPoint(x + a, y + b, 1);
    }
}

/**
  * @brief  填充区域
  * @param  x1,y1: 起点坐标
  * @param  x2,y2: 终点坐标
  * @param  dot: 1-填充 0-清空
  * @retval None
  */
void OLED_Fill(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, uint8_t dot)
{
    uint8_t x, y;
    for (x = x1; x <= x2; x++)
    {
        for (y = y1; y <= y2; y++)
        {
            OLED_DrawPoint(x, y, dot);
        }
    }
}

/**
  * @brief  显示单个字符
  * @param  x,y: 起始坐标
  * @param  chr: 字符 (ASCII)
  * @param  size: 字体大小 (12 表示6x8字体, 16 表示8x16字体)
  * @retval None
  */
void OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t size)
{
    uint8_t temp, t, t1;
    uint8_t y0 = y;
    uint8_t x0 = x;
    chr = chr - ' '; // 获取偏移量（ASCII 空格是32，对应数组索引0）

    if (size == 12) // 6x8 字体
    {
        for (t = 0; t < 6; t++) // 6 列
        {
            temp = F6x8[chr][t];
            for (t1 = 0; t1 < 8; t1++) // 每列 8 行
            {
                if (temp & 0x01)  // 从最低位开始
                    OLED_DrawPoint(x, y, 1);
                else
                    OLED_DrawPoint(x, y, 0);
                temp >>= 1;  // 右移到下一位
                y++;
            }
            y = y0;
            x++;
        }
    }
    else if (size == 16) // 8x16 字体
    {
        // 显示上半部分（前8个字节）
        for (t = 0; t < 8; t++)
        {
            temp = F8X16[chr][t];
            for (t1 = 0; t1 < 8; t1++)
            {
                if (temp & 0x01)  // 从最低位开始
                    OLED_DrawPoint(x, y, 1);
                else
                    OLED_DrawPoint(x, y, 0);
                temp >>= 1;  // 右移到下一位
                y++;
            }
            y = y0;
            x++;
        }

        // 显示下半部分（后8个字节）
        x = x0;
        y = y0 + 8;
        for (t = 8; t < 16; t++)
        {
            temp = F8X16[chr][t];
            for (t1 = 0; t1 < 8; t1++)
            {
                if (temp & 0x01)  // 从最低位开始
                    OLED_DrawPoint(x, y, 1);
                else
                    OLED_DrawPoint(x, y, 0);
                temp >>= 1;  // 右移到下一位
                y++;
            }
            y = y0 + 8;
            x++;
        }
    }
}

/**
  * @brief  显示字符串
  * @param  x,y: 起始坐标
  * @param  str: 字符串
  * @param  size: 字体大小 (12/16)
  * @retval None
  */
void OLED_ShowString(uint8_t x, uint8_t y, const char *str, uint8_t size)
{
    uint8_t x0 = x;
    while (*str != '\0')
    {
        if (x > (OLED_WIDTH - size / 2))
        {
            x = x0;
            y += size;
        }
        if (y > (OLED_HEIGHT - size))
        {
            y = x = 0;
            OLED_Clear();
        }
        OLED_ShowChar(x, y, *str, size);
        x += size / 2;
        str++;
    }
}

/**
  * @brief  m^n 函数
  */
static uint32_t oled_pow(uint8_t m, uint8_t n)
{
    uint32_t result = 1;
    while (n--)
        result *= m;
    return result;
}

/**
  * @brief  显示数字
  * @param  x,y: 起始坐标
  * @param  num: 数字 (0-4294967295)
  * @param  len: 显示长度
  * @param  size: 字体大小 (12/16)
  * @retval None
  */
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len, uint8_t size)
{
    uint8_t t, temp;
    uint8_t enshow = 0;

    for (t = 0; t < len; t++)
    {
        temp = (num / oled_pow(10, len - t - 1)) % 10;
        if (enshow == 0 && t < (len - 1))
        {
            if (temp == 0)
            {
                OLED_ShowChar(x + (size / 2) * t, y, ' ', size);
                continue;
            }
            else
                enshow = 1;
        }
        OLED_ShowChar(x + (size / 2) * t, y, temp + '0', size);
    }
}

/**
  * @brief  显示汉字
  * @param  x,y: 起始坐标（像素坐标）
  * @param  num: 汉字编号
  * @retval None
  * @note   16x16汉字，纵向取模
  */
void OLED_ShowChinese(uint8_t x, uint8_t y, uint8_t num)
{
    uint8_t i, j;
    uint8_t *pdata = (uint8_t *)&Hzk[num][0];

    // 16x16汉字，纵向取模
    // 根据用户反馈：上下部分需要交换，且bit顺序需要调整

    for (i = 0; i < 16; i++)  // 16列
    {
        // 上半部分（0-7行）- 使用前16字节
        uint8_t byte_data = pdata[i];
        for (j = 0; j < 8; j++)
        {
            // bit顺序：bit0在上，bit7在下
            if (byte_data & (1 << j))
            {
                OLED_DrawPoint(x + i, y + j, 1);
            }
            else
            {
                OLED_DrawPoint(x + i, y + j, 0);
            }
        }

        // 下半部分（8-15行）- 使用后16字节
        byte_data = pdata[i + 16];
        for (j = 0; j < 8; j++)
        {
            // bit顺序：bit0在上，bit7在下
            if (byte_data & (1 << j))
            {
                OLED_DrawPoint(x + i, y + 8 + j, 1);
            }
            else
            {
                OLED_DrawPoint(x + i, y + 8 + j, 0);
            }
        }
    }
}

/**
  * @brief  初始化 OLED
  * @retval None
  */
void OLED_Init(void)
{
    HAL_Delay(100); // 等待 OLED 上电稳定

    OLED_WriteByte(0xAE, OLED_CMD); // 关闭显示
    OLED_WriteByte(0xD5, OLED_CMD); // 设置时钟分频因子
    OLED_WriteByte(0x80, OLED_CMD); // [3:0]分频因子 [7:4]振荡频率

    OLED_WriteByte(0xA8, OLED_CMD); // 设置驱动路数
    OLED_WriteByte(0x3F, OLED_CMD); // 默认0x3F (1/64)

    OLED_WriteByte(0xD3, OLED_CMD); // 设置显示偏移
    OLED_WriteByte(0x00, OLED_CMD); // 默认为0

    OLED_WriteByte(0x40, OLED_CMD); // 设置显示开始行 [5:0]，行数

    OLED_WriteByte(0x8D, OLED_CMD); // 电荷泵设置
    OLED_WriteByte(0x14, OLED_CMD); // 开启电荷泵

    OLED_WriteByte(0x20, OLED_CMD); // 设置内存地址模式
    OLED_WriteByte(0x02, OLED_CMD); // [1:0] 00-列地址模式 01-行地址模式 10-页地址模式

    OLED_WriteByte(0xA1, OLED_CMD); // 段重定义设置 A0左右反置 A1正常
    OLED_WriteByte(0xC8, OLED_CMD); // 设置COM扫描方向 C0上下反置 C8正常

    OLED_WriteByte(0xDA, OLED_CMD); // 设置COM硬件引脚配置
    OLED_WriteByte(0x12, OLED_CMD);

    OLED_WriteByte(0x81, OLED_CMD); // 对比度设置
    OLED_WriteByte(0xEF, OLED_CMD); // 0x00-0xFF 亮度调节

    OLED_WriteByte(0xD9, OLED_CMD); // 设置预充电周期
    OLED_WriteByte(0xF1, OLED_CMD); // [3:0]PHASE 1, [7:4]PHASE 2

    OLED_WriteByte(0xDB, OLED_CMD); // 设置VCOMH电压倍率
    OLED_WriteByte(0x30, OLED_CMD); // [6:4] 000,0.65*vcc

    OLED_WriteByte(0xA4, OLED_CMD); // 全局显示开启 A4=输出遵从RAM A5=输出点亮
    OLED_WriteByte(0xA6, OLED_CMD); // 设置显示方式 A6=正常显示 A7=反向显示

    OLED_Clear(); // 清屏
    OLED_WriteByte(0xAF, OLED_CMD); // 开启显示
}
