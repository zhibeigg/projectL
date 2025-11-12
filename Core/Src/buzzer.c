/**
  ******************************************************************************
  * @file    buzzer.c
  * @brief   蜂鸣器驱动实现文件
  * @note    控制引脚：PB5
  ******************************************************************************
  */

#include "buzzer.h"

/**
  * @brief  初始化蜂鸣器
  * @note   配置PB5为推挽输出，默认关闭蜂鸣器
  * @retval 无
  */
void Buzzer_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* 使能GPIOB时钟 */
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /* 配置PB5为推挽输出 */
    GPIO_InitStruct.Pin = BUZZER_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;      // 推挽输出
    GPIO_InitStruct.Pull = GPIO_NOPULL;              // 无上下拉
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;     // 低速
    HAL_GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStruct);

    /* 默认关闭蜂鸣器 */
    Buzzer_Off();
}

/**
  * @brief  打开蜂鸣器
  * @retval 无
  */
void Buzzer_On(void)
{
    HAL_GPIO_WritePin(BUZZER_GPIO_PORT, BUZZER_PIN, GPIO_PIN_SET);
}

/**
  * @brief  关闭蜂鸣器
  * @retval 无
  */
void Buzzer_Off(void)
{
    HAL_GPIO_WritePin(BUZZER_GPIO_PORT, BUZZER_PIN, GPIO_PIN_RESET);
}

/**
  * @brief  翻转蜂鸣器状态
  * @retval 无
  */
void Buzzer_Toggle(void)
{
    HAL_GPIO_TogglePin(BUZZER_GPIO_PORT, BUZZER_PIN);
}

/**
  * @brief  蜂鸣指定时间
  * @param  duration_ms: 蜂鸣持续时间（毫秒）
  * @retval 无
  */
void Buzzer_Beep(uint16_t duration_ms)
{
    Buzzer_On();
    HAL_Delay(duration_ms);
    Buzzer_Off();
}

/**
  * @brief  蜂鸣多次
  * @param  times: 蜂鸣次数
  * @param  duration_ms: 每次蜂鸣持续时间（毫秒）
  * @param  interval_ms: 蜂鸣间隔时间（毫秒）
  * @retval 无
  */
void Buzzer_BeepTimes(uint8_t times, uint16_t duration_ms, uint16_t interval_ms)
{
    for (uint8_t i = 0; i < times; i++)
    {
        Buzzer_On();
        HAL_Delay(duration_ms);
        Buzzer_Off();

        if (i < times - 1)  // 最后一次不延时
        {
            HAL_Delay(interval_ms);
        }
    }
}

/**
  * @brief  微秒级延时函数
  * @param  us: 延时微秒数
  * @retval 无
  * @note   基于72MHz系统时钟的粗略延时
  */
static void delay_us(uint32_t us)
{
    uint32_t count = us * 72 / 10;  // 72MHz时钟，粗略估算
    while (count--)
    {
        __NOP();  // 空操作
    }
}

/**
  * @brief  播放指定频率的音调
  * @param  frequency: 音调频率（Hz），0表示静音
  * @param  duration_ms: 持续时间（毫秒）
  * @retval 无
  */
void Buzzer_PlayTone(uint16_t frequency, uint16_t duration_ms)
{
    if (frequency == 0)
    {
        // 静音
        Buzzer_Off();
        HAL_Delay(duration_ms);
        return;
    }

    // 计算半周期时间（微秒）
    uint32_t half_period_us = 500000 / frequency;

    // 计算需要切换的次数
    uint32_t toggles = (uint32_t)duration_ms * 1000 / half_period_us;

    // 通过快速切换GPIO产生方波
    for (uint32_t i = 0; i < toggles; i++)
    {
        Buzzer_Toggle();
        delay_us(half_period_us);
    }

    Buzzer_Off();  // 确保结束时关闭蜂鸣器
}

/**
  * @brief  播放开机音乐（约1秒）
  * @retval 无
  * @note   邪恶恐怖、阴冷如雷霆的启动音效
  */
void Buzzer_PlayStartupMusic(void)
{
    // 邪恶启动音效 - 低沉震颤 + 雷霆般的高音冲击 + 阴冷结束

    // 第一阶段：低沉震颤（阴冷前奏）
    Buzzer_PlayTone(NOTE_C4, 40);    // 低音C - 震颤
    HAL_Delay(5);
    Buzzer_PlayTone(NOTE_C4, 40);    // 重复震颤
    HAL_Delay(5);
    Buzzer_PlayTone(NOTE_C4, 40);    // 第三次
    HAL_Delay(15);                   // 短暂停顿

    // 第二阶段：快速上升半音阶（邪恶能量聚集）
    Buzzer_PlayTone(NOTE_E4, 30);    // E4
    HAL_Delay(5);
    Buzzer_PlayTone(NOTE_G4, 30);    // G4
    HAL_Delay(5);
    Buzzer_PlayTone(NOTE_B4, 30);    // B4（不和谐音）
    HAL_Delay(5);

    // 第三阶段：雷霆冲击（高音爆发）
    Buzzer_PlayTone(NOTE_E6, 150);   // 超高音E6 - 雷霆降临！
    HAL_Delay(30);                   // 短暂静默

    // 第四阶段：快速下降（邪恶降临）
    Buzzer_PlayTone(NOTE_C6, 50);    // C6
    HAL_Delay(5);
    Buzzer_PlayTone(NOTE_G5, 50);    // G5
    HAL_Delay(5);
    Buzzer_PlayTone(NOTE_D5, 80);    // D5 - 低沉结束

    // 第五阶段：最终震颤（阴冷余韵）
    HAL_Delay(20);
    Buzzer_PlayTone(NOTE_C4, 60);    // 低音C - 邪恶完成
    HAL_Delay(10);
    Buzzer_PlayTone(NOTE_C4, 30);    // 最后一击

    // 总时长约 40+5+40+5+40+15+30+5+30+5+30+5+150+30+50+5+50+5+80+20+60+10+30 = 740ms ≈ 1秒
}
