#include "key.h"
#include "debug.h"
// 按键初始化
void KEY_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    // 使能GPIOC时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    // 配置按键引脚为上拉输入
    GPIO_InitStructure.GPIO_Pin = KEY_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(KEY_PORT, &GPIO_InitStructure);
}

// 按键扫描函数
uint8_t KEY_Scan(void) {
    static uint8_t key_up = 1; // 按键松开标志

    if(key_up && (GPIO_ReadInputDataBit(KEY_PORT, KEY_PIN) == 0)) {
        // 简单延时消抖
        for(volatile uint32_t i = 0; i < 5000; i++); // 约1ms延时

        if(GPIO_ReadInputDataBit(KEY_PORT, KEY_PIN) == 0) {
            key_up = 0;
            return 1; // 确认按键按下
        }
    } else if(GPIO_ReadInputDataBit(KEY_PORT, KEY_PIN) == 1) {
        key_up = 1;
    }
    return 0; // 无按键按下
}
// 风扇按键初始化
void FAN_KEY_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    // 使能GPIOC时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    // 配置风扇按键引脚为上拉输入
    GPIO_InitStructure.GPIO_Pin = FAN_KEY_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // 上拉输入
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(FAN_KEY_PORT, &GPIO_InitStructure);
}

// 风扇按键扫描函数
uint8_t FAN_KEY_Scan(void) {
    static uint8_t fan_key_up = 1; // 按键松开标志

    if(fan_key_up && (GPIO_ReadInputDataBit(FAN_KEY_PORT, FAN_KEY_PIN) == 0)) {
        // 延时消抖
        for(volatile uint32_t i = 0; i < 5000; i++); // 约1ms延时

        if(GPIO_ReadInputDataBit(FAN_KEY_PORT, FAN_KEY_PIN) == 0) {
            fan_key_up = 0;
            return 1; // 确认按键按下
        }
    } else if(GPIO_ReadInputDataBit(FAN_KEY_PORT, FAN_KEY_PIN) == 1) {
        fan_key_up = 1;
    }
    return 0; // 无按键按下
}
// 按键初始化
void MODE_KEY_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    // 使能GPIOC时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    // 配置模式切换按键引脚为上拉输入
    GPIO_InitStructure.GPIO_Pin = MODE_KEY_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // 上拉输入
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(MODE_KEY_PORT, &GPIO_InitStructure);
}

// 模式按键扫描函数
uint8_t MODE_KEY_Scan(void) {
    static uint8_t key_up = 1; // 按键松开标志
    static uint8_t last_state = 1; // 上次按键状态

    uint8_t current_state = GPIO_ReadInputDataBit(MODE_KEY_PORT, MODE_KEY_PIN);

    // 检测按键按下（低电平）
    if(key_up && (current_state == 0)) {
        // 延时消抖
        for(volatile uint32_t i = 0; i < 5000; i++); // 约1ms延时

        if(GPIO_ReadInputDataBit(MODE_KEY_PORT, MODE_KEY_PIN) == 0) {
            key_up = 0;
            last_state = current_state;
            return 1; // 确认按键按下
        }
    }
    // 检测按键释放（高电平）
    else if(!key_up && (current_state == 1)) {
        // 延时消抖
        for(volatile uint32_t i = 0; i < 5000; i++); // 约1ms延时

        if(GPIO_ReadInputDataBit(MODE_KEY_PORT, MODE_KEY_PIN) == 1) {
            key_up = 1;
            last_state = current_state;
        }
    }

    return 0; // 无按键按下或释放
}
