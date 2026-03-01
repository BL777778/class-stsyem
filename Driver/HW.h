#ifndef __HW_H
#define __HW_H
#include "debug.h"
#include "adcx.h"
#include "math.h"


#define     HW_GPIO_CLK                             RCC_APB2Periph_GPIOA
#define     HW_GPIO_PORT                            GPIOA
#define     HW_GPIO_PIN                             GPIO_Pin_5

/*********************END**********************/


void HW_Init(void);
uint16_t HW_GetData(void);

#endif /* __ADC_H */

