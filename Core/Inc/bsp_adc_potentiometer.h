#ifndef __BSP_ADC_POTENTIOMETER_H
#define __BSP_ADC_POTENTIOMETER_H

#include "stm32f1xx.h"

// ADC GPIO 宏定义
#define ADCX_IN_GPIO_CLK_ENABLE             __HAL_RCC_GPIOA_CLK_ENABLE
#define ADCX_IN_GPIO_PORT                   GPIOA
#define ADCX_IN_GPIO_PIN                    GPIO_PIN_1

// ADC 宏定义
#define ADCX                                ADC1    
#define ADCX_CLK_ENABLE                     __HAL_RCC_ADC1_CLK_ENABLE  
#define ADCX_CHANNEL                        ADC_CHANNEL_1

#define POTENTIOMETER_TASK_TIME             500        //电位器任务时间单位ms

extern uint8_t potentiometer_flag;                     //电位器标志位
extern uint16_t potentiometer_task_time;               //电位器任务计时计数值

void Potentiometer_ADC_Init(void);
int Potentiometer_ADC_Task(void);

#endif /* __BSP_ADC_POTENTIOMETER_H */

