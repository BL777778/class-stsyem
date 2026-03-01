#ifndef __KEY_H
#define __KEY_H

#include "debug.h"

// 引脚定义
#define KEY_PIN  GPIO_Pin_13   // 按键连接在PC13
#define KEY_PORT GPIOC
// 新增引脚定义
#define FAN_KEY_PIN  GPIO_Pin_12  // 风扇按键连接在PC14（根据实际修改）
#define FAN_KEY_PORT GPIOD
// 按键引脚定义（根据实际情况修改）
#define MODE_KEY_PIN  GPIO_Pin_15   // 模式切换按键连接在PD15
#define MODE_KEY_PORT GPIOD
// 函数声明
void KEY_Init(void);           // 初始化按键
uint8_t KEY_Scan(void);        // 按键扫描
void FAN_KEY_Init(void);
uint8_t FAN_KEY_Scan(void);
void MODE_KEY_Init(void);
uint8_t MODE_KEY_Scan(void);
#endif
