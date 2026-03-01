#include "body_hw.h"
#include "debug.h"


void BODY_HW_Init(void)
{
        GPIO_InitTypeDef GPIO_InitStructure;

        RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA, ENABLE ); // 打开连接 传感器DO 的单片机引脚端口时钟
        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;         // 配置连接 传感器DO 的单片机引脚模式
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;           // 设置为下拉输入

        GPIO_Init(GPIOA, &GPIO_InitStructure);              // 初始化

}

uint16_t BODY_HW_GetData(void)
{
    uint16_t tempData;
    tempData = GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2);
    return tempData;
}


