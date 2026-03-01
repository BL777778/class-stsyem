

#ifndef MQ135_H_
#define MQ135_H_
#include "debug.h"
//#include "adcx.h"

#include "math.h"


#define MQ135_READ_TIMES    10  //MQ-135传感器ADC循环读取次数

//模式选择
//模拟AO: 1
//数字DO: 0
#define MODE    0

/***************根据自己需求更改****************/
// MQ-135 GPIO宏定义
#if MODE
#define     MQ135_AO_GPIO_CLK                               RCC_APB2Periph_GPIOA
#define     MQ135_AO_GPIO_PORT                          GPIOA
#define     MQ135_AO_GPIO_PIN                               GPIO_Pin_0
#define   ADC_CHANNEL                           ADC_Channel_0   // ADC 通道宏定义

#else
#define     MQ135_DO_GPIO_CLK                               RCC_APB2Periph_GPIOE
#define     MQ135_DO_GPIO_PORT                          GPIOE
#define     MQ135_DO_GPIO_PIN                               GPIO_Pin_4

#endif
/*********************END**********************/


void MQ135_Init(void);
uint16_t MQ135_GetData(void);
float MQ135_GetData_PPM(void);


#endif /* MQ135_H_ */
