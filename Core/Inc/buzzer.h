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
#define NOTE_C2  65    // 极低音C（深渊的呼唤）
#define NOTE_Db2 69    // 极低音Db
#define NOTE_Eb2 78    // 极低音Eb（不和谐）
#define NOTE_F2  87    // 极低音F
#define NOTE_Gb2 92    // 极低音Gb（三全音，魔鬼音程）
#define NOTE_C3  131   // 低音C（深渊般的低频）
#define NOTE_Db3 139   // 低音Db
#define NOTE_D3  147   // 低音D
#define NOTE_Eb3 156   // 低音Eb
#define NOTE_E3  165   // 低音E
#define NOTE_F3  175   // 低音F
#define NOTE_Gb3 185   // 低音Gb（三全音）
#define NOTE_G3  196   // 低音G
#define NOTE_Ab3 208   // 低音Ab
#define NOTE_Bb3 233   // 低音Bb
#define NOTE_C4  262   // 中音C
#define NOTE_Db4 277   // 中音Db
#define NOTE_D4  294   // 中音D
#define NOTE_Eb4 311   // 中音Eb
#define NOTE_E4  330   // 中音E
#define NOTE_F4  349   // 中音F
#define NOTE_Gb4 370   // 中音Gb（三全音）
#define NOTE_G4  392   // 中音G
#define NOTE_Ab4 415   // 中音Ab
#define NOTE_A4  440   // 中音A
#define NOTE_Bb4 466   // 中音Bb
#define NOTE_B4  494   // 中音B
#define NOTE_C5  523   // 高音C
#define NOTE_Db5 554   // 高音Db
#define NOTE_D5  587   // 高音D
#define NOTE_Eb5 622   // 高音Eb
#define NOTE_E5  659   // 高音E
#define NOTE_F5  698   // 高音F
#define NOTE_Gb5 740   // 高音Gb
#define NOTE_G5  784   // 高音G
#define NOTE_Ab5 831   // 高音Ab
#define NOTE_A5  880   // 高音A
#define NOTE_Bb5 932   // 高音Bb
#define NOTE_B5  988   // 高音B
#define NOTE_C6  1047  // 超高音C
#define NOTE_Db6 1109  // 超高音Db
#define NOTE_D6  1175  // 超高音D
#define NOTE_Eb6 1245  // 超高音Eb
#define NOTE_E6  1319  // 超高音E
#define NOTE_F6  1397  // 超高音F
#define NOTE_G6  1568  // 超高音G
#define NOTE_SILENT 0  // 静音

/* 音乐相关函数 */
void Buzzer_PlayTone(uint16_t frequency, uint16_t duration_ms);  // 播放指定频率的音调
void Buzzer_PlayStartupMusic(void);  // 播放开机音乐

#ifdef __cplusplus
}
#endif

#endif /* __BUZZER_H */
