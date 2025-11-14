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
  * @brief  播放开机音乐 - "克苏鲁的降临"
  * @retval 无
  * @note   宏大而充满压迫感，如同旧日支配者从深渊中苏醒
  *         让凡人感受到自身的渺小，以及对抗神明的绝望与勇气
  */
void Buzzer_PlayStartupMusic(void)
{
    /* ═══════════════════════════════════════════════════════════
     * 第一乐章：深渊的低语 (The Whisper from the Abyss)
     * 极低音的缓慢震颤，如同古神在深海中的呼吸
     * ═══════════════════════════════════════════════════════════ */

    // 深渊的第一声回响 - 极低音C2，长而沉重
    Buzzer_PlayTone(NOTE_C2, 300);
    HAL_Delay(50);

    // 不和谐的余音 - Eb2，制造不安
    Buzzer_PlayTone(NOTE_Eb2, 250);
    HAL_Delay(50);

    // 再次回响，更加沉重
    Buzzer_PlayTone(NOTE_C2, 300);
    HAL_Delay(100);  // 不规则停顿，增加不安感

    /* ═══════════════════════════════════════════════════════════
     * 第二乐章：不可名状的咒语 (The Unspeakable Incantation)
     * 使用三全音（魔鬼音程），制造极度不和谐的恐怖感
     * ═══════════════════════════════════════════════════════════ */

    // C3 到 Gb3 的三全音 - 中世纪被称为"魔鬼的音程"
    Buzzer_PlayTone(NOTE_C3, 180);
    HAL_Delay(20);
    Buzzer_PlayTone(NOTE_Gb3, 180);
    HAL_Delay(20);
    Buzzer_PlayTone(NOTE_C3, 180);
    HAL_Delay(20);
    Buzzer_PlayTone(NOTE_Gb3, 200);  // 略长，增加压迫
    HAL_Delay(80);

    /* ═══════════════════════════════════════════════════════════
     * 第三乐章：恐惧的逼近 (The Approaching Horror)
     * 音高和密度逐渐增加，如同不可名状之物正在靠近
     * ═══════════════════════════════════════════════════════════ */

    // 缓慢上升的半音阶，逐渐加快
    Buzzer_PlayTone(NOTE_Eb3, 150);
    HAL_Delay(15);
    Buzzer_PlayTone(NOTE_E3, 140);
    HAL_Delay(15);
    Buzzer_PlayTone(NOTE_F3, 130);
    HAL_Delay(10);
    Buzzer_PlayTone(NOTE_Gb3, 120);
    HAL_Delay(10);
    Buzzer_PlayTone(NOTE_G3, 110);
    HAL_Delay(10);
    Buzzer_PlayTone(NOTE_Ab3, 100);
    HAL_Delay(5);

    /* ═══════════════════════════════════════════════════════════
     * 第四乐章：克苏鲁的降临！(Cthulhu Rises!)
     * 从深渊的低音到刺耳的高音，暴力的冲击
     * 如同巨大的触手从海底猛然涌出
     * ═══════════════════════════════════════════════════════════ */

    HAL_Delay(150);  // 暴风雨前的宁静

    // 第一击：低音到高音的快速扫弦
    Buzzer_PlayTone(NOTE_C2, 80);
    Buzzer_PlayTone(NOTE_C3, 80);
    Buzzer_PlayTone(NOTE_C4, 80);
    Buzzer_PlayTone(NOTE_C5, 120);

    HAL_Delay(50);

    // 第二击：更猛烈的冲击
    Buzzer_PlayTone(NOTE_Db2, 70);
    Buzzer_PlayTone(NOTE_Db3, 70);
    Buzzer_PlayTone(NOTE_Db4, 70);
    Buzzer_PlayTone(NOTE_Db5, 70);
    Buzzer_PlayTone(NOTE_Db6, 150);  // 顶峰！

    HAL_Delay(80);

    /* ═══════════════════════════════════════════════════════════
     * 第五乐章：神明的咆哮 (The Roar of the Ancient One)
     * 多重不和谐音的混乱，如同世界在颤抖
     * ═══════════════════════════════════════════════════════════ */

    // 快速交替的不和谐音，制造混乱感
    for(int i = 0; i < 3; i++)
    {
        Buzzer_PlayTone(NOTE_E5, 60);
        Buzzer_PlayTone(NOTE_Bb4, 60);  // 三全音
        Buzzer_PlayTone(NOTE_Gb5, 60);
        Buzzer_PlayTone(NOTE_C5, 60);   // 三全音
        HAL_Delay(20);
    }

    // 最终的高音咆哮
    Buzzer_PlayTone(NOTE_G6, 200);  // 刺耳的超高音
    HAL_Delay(100);

    /* ═══════════════════════════════════════════════════════════
     * 第六乐章：绝望的余韵 (The Echo of Despair)
     * 缓慢降落回低音，但恐惧永远留在心中
     * 你已见证了不可名状之物...
     * ═══════════════════════════════════════════════════════════ */

    // 从高处坠落
    Buzzer_PlayTone(NOTE_E5, 120);
    HAL_Delay(30);
    Buzzer_PlayTone(NOTE_C5, 120);
    HAL_Delay(30);
    Buzzer_PlayTone(NOTE_Ab4, 120);
    HAL_Delay(30);
    Buzzer_PlayTone(NOTE_E4, 150);
    HAL_Delay(40);
    Buzzer_PlayTone(NOTE_C4, 150);
    HAL_Delay(50);

    // 最后的深渊回响
    Buzzer_PlayTone(NOTE_C3, 250);
    HAL_Delay(80);

    // 不和谐的终结 - 三全音
    Buzzer_PlayTone(NOTE_C3, 150);
    HAL_Delay(20);
    Buzzer_PlayTone(NOTE_Gb3, 150);
    HAL_Delay(30);

    // 深渊的最后一声叹息
    Buzzer_PlayTone(NOTE_C2, 400);  // 长而深沉的结束

    HAL_Delay(200);  // 余韵缭绕

    /* 总时长约 4-5 秒
     * 足以让使用者感受到来自深渊的压迫感
     * Ph'nglui mglw'nafh Cthulhu R'lyeh wgah'nagl fhtagn
     * （在拉莱耶的宅邸中，长眠的克苏鲁候汝入梦）
     */
}
