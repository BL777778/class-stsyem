

#ifndef LDR_H_
#define LDR_H_
#include "debug.h"
#include "math.h"
#include "adc.h"

#define LDR_READ_TIMES 10//光照传感器ADC循环读取次数


//引脚
#define     LDR_GPIO_CLK                               RCC_APB2Periph_GPIOA
#define     LDR_GPIO_PORT                          GPIOA
#define     LDR_GPIO_PIN                               GPIO_Pin_1
//ADC
#define     ADC_CHANNEL                                ADC_Channel_1
void LDR_Init(void);

uint16_t LDR_Average_Data(void);
uint16_t LDR_LuxData();
#endif /* LDR_H_ */
