#include "fen.h"

// 风扇初始化
void fen_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    // 初始化风扇按键
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    GPIO_InitStructure.GPIO_Pin = fen_KEY_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(fen_KEY_PORT, &GPIO_InitStructure);

    // 初始化风扇
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
    GPIO_InitStructure.GPIO_Pin = fen_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_Init(fen_PORT, &GPIO_InitStructure);

    // 初始状态：风扇关闭
    GPIO_SetBits(fen_PORT, fen_PIN);
}

// 风扇控制
void fen_Control(uint8_t state) {
    if(state) {
        GPIO_ResetBits(fen_PORT, fen_PIN); // 开启
    } else {
        GPIO_SetBits(fen_PORT, fen_PIN);   // 关闭
    }
}

// 风扇状态翻转
void fen_Toggle(void) {
    if(GPIO_ReadOutputDataBit(fen_PORT, fen_PIN)) {
        fen_Control(1); // 开启
    } else {
        fen_Control(0); // 关闭
    }
}

// 风扇按键扫描
uint8_t fen_KEY_Scan(void) {
    static uint8_t fen_key_up = 1;

    if(fen_key_up && (GPIO_ReadInputDataBit(fen_KEY_PORT, fen_KEY_PIN) == 0)) {
        for(volatile uint32_t i = 0; i < 5000; i++); // 约1ms延时
        if(GPIO_ReadInputDataBit(fen_KEY_PORT, fen_KEY_PIN) == 0) {
            fen_key_up = 0;
            return 1;
        }
    } else if(GPIO_ReadInputDataBit(fen_KEY_PORT, fen_KEY_PIN) == 1) {
        fen_key_up = 1;
    }
    return 0;
}
