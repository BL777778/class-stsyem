#ifndef __fen_H
#define __fen_H

#include "debug.h"

// 引脚定义
#define fen_KEY_PIN  GPIO_Pin_12
#define fen_KEY_PORT GPIOD
#define fen_PIN      GPIO_Pin_13
#define fen_PORT     GPIOD

// 函数声明
void fen_Init(void);             // 初始化风扇和按键
void fen_Control(uint8_t state); // 控制风扇开关
void fen_Toggle(void);           // 翻转风扇状态
uint8_t fen_KEY_Scan(void);      // 风扇按键扫描

#endif
