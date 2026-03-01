
#ifndef ADC_H_
#define ADC_H_

#define ADC_CLK       RCC_APB2Periph_ADC1

#define ADC                        ADC1


/**********************************
函数声明
**********************************/
void Adc_Init(void);                                                                                                //ADC初始化函数
u16 adc_GetValue(uint8_t ADC_Channel,uint8_t ADC_SampleTime);                                                              //获得ADC平均值函数


#endif /* ADC_H_ */
