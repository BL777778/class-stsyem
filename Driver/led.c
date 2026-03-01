#include "debug.h"

#include "led.h"

static uint8_t led_state = 0;  // LED状态变量 (0=熄灭, 1=点亮)

// LED初始化
void LED_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    // 使能GPIOA时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // 配置LED引脚为推挽输出
    GPIO_InitStructure.GPIO_Pin = LED_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_PORT, &GPIO_InitStructure);

    // 初始状态为熄灭
    GPIO_ResetBits(LED_PORT, LED_PIN);
    led_state = 0;
}

// 点亮LED
void LED_On(void) {
    GPIO_SetBits(LED_PORT, LED_PIN);
    led_state = 1;
}

// 熄灭LED
void LED_Off(void) {
    GPIO_ResetBits(LED_PORT, LED_PIN);
    led_state = 0;
}

// 翻转LED状态
void LED_Toggle(void) {
    if(led_state) {
        LED_Off();
    } else {
        LED_On();
    }
}

// 获取LED当前状态
uint8_t LED_GetState(void) {
    return led_state;
}
