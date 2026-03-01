#include "debug.h"
#include "adc.h"
#include "LDR.h"
//光敏电阻专用；
void  Adc_Init(void)
{

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1 , ENABLE );      //使能ADC通道时钟

    RCC_ADCCLKConfig(RCC_PCLK2_Div6);


    //设置ADC分频因子6 72M/6=12,ADC最大时间不能超过14M
    ADC_InitTypeDef ADC_InitStructure;
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;          //ADC工作模式:ADC1和ADC2工作在独立模式
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;  //ADC数据右对齐
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;     //转换由软件而不是外部触发启动
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;         //模数转换工作在单次转换模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;                       //模数转换工作在单通道模式
    ADC_InitStructure.ADC_NbrOfChannel = 1;                                 //顺序进行规则转换的ADC通道的数目
    ADC_Init(ADC1, &ADC_InitStructure);                                       //根据ADC_InitStruct中指定的参数初始化外设ADCx的寄存器


    ADC_Cmd(ADC1, ENABLE);                                                                //使能指定的ADC1

    ADC_ResetCalibration(ADC1);                                                       //使能复位校准

    while(ADC_GetResetCalibrationStatus(ADC1)==SET);                       //等待复位校准结束

    ADC_StartCalibration(ADC1);                                                       //开启AD校准

    while(ADC_GetCalibrationStatus(ADC1)==SET);                                //等待校准结束

//  ADC_SoftwareStartConvCmd(ADC1_0, ENABLE);                           //使能指定的ADC1的软件转换启动功能

}

/****
*******获得ADC值函数
ch:通道值 0~3
*****/
u16 adc_GetValue(uint8_t ADC_Channel,uint8_t ADC_SampleTime)
{
    //设置指定ADC的规则组通道，一个序列，采样时间
    ADC_RegularChannelConfig(ADC1, ADC_Channel, 1, ADC_SampleTime);  //ADC1,ADC通道,采样时间为239.5周期

    ADC_SoftwareStartConvCmd(ADC1, ENABLE);                                                         //使能指定的ADC1的软件转换启动功能

    while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC )==RESET);                                         //等待转换结束

    return ADC_GetConversionValue(ADC1);                                                                //返回最近一次ADC1规则组的转换结果
}



