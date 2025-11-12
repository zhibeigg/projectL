/**
  ******************************************************************************
  * @file    buzzer.h
  * @brief   蜂鸣器驱动头文件
  * @note    控制引脚：PB5
  ******************************************************************************
  */

#ifndef __BUZZER_H
#define __BUZZER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* 蜂鸣器引脚定义 */
#define BUZZER_PIN       GPIO_PIN_5
#define BUZZER_GPIO_PORT GPIOB

/* 基本函数 */
void Buzzer_Init(void);           // 初始化蜂鸣器
void Buzzer_On(void);             // 打开蜂鸣器
void Buzzer_Off(void);            // 关闭蜂鸣器
void Buzzer_Toggle(void);         // 翻转蜂鸣器状态

/* 高级函数 */
void Buzzer_Beep(uint16_t duration_ms);  // 蜂鸣指定时间（毫秒）
void Buzzer_BeepTimes(uint8_t times, uint16_t duration_ms, uint16_t interval_ms);  // 蜂鸣多次

/* 音符频率定义（Hz） */
#define NOTE_C3  131   // 低音C（深渊般的低频）
#define NOTE_D3  147   // 低音D
#define NOTE_E3  165   // 低音E
#define NOTE_F3  175   // 低音F
#define NOTE_G3  196   // 低音G
#define NOTE_C4  262   // 中音C
#define NOTE_D4  294   // 中音D
#define NOTE_E4  330   // 中音E
#define NOTE_F4  349   // 中音F
#define NOTE_G4  392   // 中音G
#define NOTE_A4  440   // 中音A
#define NOTE_B4  494   // 中音B
#define NOTE_C5  523   // 高音C
#define NOTE_D5  587   // 高音D
#define NOTE_E5  659   // 高音E
#define NOTE_F5  698   // 高音F
#define NOTE_G5  784   // 高音G
#define NOTE_A5  880   // 高音A
#define NOTE_B5  988   // 高音B
#define NOTE_C6  1047  // 超高音C
#define NOTE_D6  1175  // 超高音D
#define NOTE_E6  1319  // 超高音E
#define NOTE_SILENT 0  // 静音

/* 音乐相关函数 */
void Buzzer_PlayTone(uint16_t frequency, uint16_t duration_ms);  // 播放指定频率的音调
void Buzzer_PlayStartupMusic(void);  // 播放开机音乐

#ifdef __cplusplus
}
#endif

#endif /* __BUZZER_H */
