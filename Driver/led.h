#ifndef __LED_H
#define __LED_H

#include "debug.h"

// 引脚定义
#define LED_PIN  GPIO_Pin_0    // LED连接在PA0
#define LED_PORT GPIOA

// 函数声明
void LED_Init(void);           // 初始化LED
void LED_On(void);             // 点亮LED
void LED_Off(void);            // 熄灭LED
void LED_Toggle(void);         // 翻转LED状态
uint8_t LED_GetState(void);    // 获取当前LED状态

#endif
