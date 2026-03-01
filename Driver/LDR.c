#include "LDR.h"
#include "debug.h"
#include "adc.h"
void LDR_Init(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);  //使能PA端口时钟
        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;                //PG11端口配置
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;         //推挽输出
        GPIO_Init(GPIOA, &GPIO_InitStructure);                 //初始化IO口
        Adc_Init();

}
uint16_t LDR_ADC_Read(void)
{
  return adc_GetValue(ADC_Channel_1,ADC_SampleTime_55Cycles5);

}
uint16_t LDR_Average_Data(void)
{
    uint32_t tempData=0;
    for(uint8_t i=0;i<10; i++)
    {
    tempData += LDR_ADC_Read();
    Delay_Ms(5);
    }
    return tempData / 10;
}
uint16_t LDR_LuxData()
{
    float voltage=0;
    float R=0;
    uint16_t Lux=0;
    voltage=LDR_Average_Data();

    voltage=voltage/4096*3.3f;
    R=voltage/(3.3f-voltage)*10000;
    Lux=40000*pow(R,-0.6021);
    if(Lux>999)
    {
        Lux=999;

    }
    return Lux;
    }



