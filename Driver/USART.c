#include "USART.h"
#include "debug.h"
#include <stdbool.h>
static int Send_buf[10] = {0};
u8 Res = 0; // 全局接收变量

void UART6_Config(void)
{
    // GPIO端口设置
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 使能时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART6, ENABLE);

    // 配置UART6_TX -> PC0为复用推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    // 配置UART6_RX -> PC1为浮空输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    // 复位并初始化UART6
    USART_DeInit(UART6);
    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(UART6, &USART_InitStructure);

    // 配置UART6中断
    NVIC_InitStructure.NVIC_IRQChannel = UART6_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // 使能接收中断
    USART_ITConfig(UART6, USART_IT_RXNE, ENABLE);

    // 使能串口
    USART_Cmd(UART6, ENABLE);
    USART_ClearFlag(UART6, USART_FLAG_TC);
}

// 修正：使用UART6发送
void USART6_SendByte(uint8_t Data)
{
    while(USART_GetFlagStatus(UART6, USART_FLAG_TXE) == RESET);
    USART_SendData(UART6, Data);
    while(USART_GetFlagStatus(UART6, USART_FLAG_TC) == RESET);
}

void Uart6_SendCmd(int len)
{
    int i = 0;
    USART6_SendByte(0xAA);
    USART6_SendByte(0x55);
    for(i=0; i<len; i++) {
        USART6_SendByte(Send_buf[i]);
    }
    USART6_SendByte(0x55);
    USART6_SendByte(0xAA);
}

void Uart6_SendCMD1(int dat1, int dat2, int dat3)
{
    Send_buf[0] = dat1;
    Send_buf[1] = dat2;
    Send_buf[2] = dat3;
    Uart6_SendCmd(3);
}

void Uart6_SendCMD2(int dat1, int dat2)
{
    Send_buf[0] = dat1;
    Send_buf[1] = dat2;
    Uart6_SendCmd(2);
}

// 修正：完整的中断服务程序
void UART6_IRQHandler(void)
{
    if(USART_GetITStatus(UART6, USART_IT_RXNE) != RESET)
    {
        Res = USART_ReceiveData(UART6);
        USART_ClearITPendingBit(UART6, USART_IT_RXNE); // 必须清除中断标志
    }
    // 处理其他可能的中断
    if(USART_GetITStatus(UART6, USART_IT_ORE) != RESET) {
        USART_ReceiveData(UART6); // 读过载寄存器清除标志
        USART_ClearITPendingBit(UART6, USART_IT_ORE);
    }
}
/*串口6发送数据包*/

//void uart6_send_string(u8* string,u8 len)
//{
//    u8 i;
//    for(i=0;i<len;i++)
//    {
//        USART_SendData(UART6,string[i]);
//        while(  USART_GetFlagStatus(UART6, USART_FLAG_TC)==0 );
//    }
//}


void UART_SendString(USART_TypeDef* USARTx, char* str) {
    while (*str) {
        USART_SendData(USARTx, *str++);
        while (USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET); // 等待发送完成
    }
}



void USART3_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));//串口2快速中断

void USART3_IRQHandler(void)
{
    u8 temp;
    if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)
    {
        temp=USART_ReceiveData(USART3);
        USART_SendData(USART3,temp+1);
    }
    USART_ClearITPendingBit(USART3, USART_IT_RXNE);
}
void Usart3_Init()
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef  NVIC_InitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3 , ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB , ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10|GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;

    GPIO_Init(GPIOB, &GPIO_InitStructure);


    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx|USART_Mode_Rx;



    USART_Init(USART3, &USART_InitStructure);
    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);



     NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
     NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
     NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
     NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
     NVIC_Init(&NVIC_InitStructure);

     USART_Cmd(USART3, ENABLE);
}
