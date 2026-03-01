
#ifndef BODY_HW_H_
#define BODY_HW_H_
#include "math.h"
#include "debug.h"
#define     BODY_HW_GPIO_CLK                                RCC_APB2Periph_GPIOA
#define     BODY_HW_GPIO_PORT                               GPIOA
#define     BODY_HW_GPIO_PIN                                GPIO_Pin_2

/*********************END**********************/


void BODY_HW_Init(void);
uint16_t BODY_HW_GetData(void);



#endif /* BODY_HW_H_ */
