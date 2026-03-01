#include "dht11.h"
#include "debug.h"




//复位DHT11
void DHT11_Rst(void)
{
    DHT11_Mode(1);    //SET OUTPUT
    GPIO_ResetBits(GPIOA, GPIO_Pin_6);       //拉低DQ
    Delay_Ms(20);     //主机拉低18~30ms
   GPIO_SetBits(GPIOA, GPIO_Pin_6);   //DQ=1
    Delay_Us(13);       //主机拉高10~35us
}

//等待DHT11的回应
//返回1:未检测到DHT11的存在
//返回0:存在
u8 DHT11_Check(void)
{
    u8 retry=0;
    DHT11_Mode(0);//SET INPUT
    while (GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6)&&retry<100)//DHT11会拉低40~80us
    {
        retry++;
        Delay_Us(1);
    };
    if(retry>=100)return 1;
    else retry=0;
    while (!GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6)&&retry<100)//DHT11拉低后会再次拉高40~80us
    {
        retry++;
        Delay_Us(1);    };
    if(retry>=100)return 1;
    return 0;
}

//从DHT11读取一个位
//返回值：1/0
u8 DHT11_Read_Bit(void)
{
    u8 retry=0;
    while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6)&&retry<100)//等待变为低电平
    {
        retry++;
        Delay_Us(1);
    }
    retry=0;
    while(!GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6)&&retry<100)//等待变高电平
    {
        retry++;
        Delay_Us(1);
    }
    Delay_Us(40);//等待40us
    if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6))return 1;
    else return 0;
}

//从DHT11读取一个字节
//返回值：读到的数据
u8 DHT11_Read_Byte(void)
{
    u8 i,dat;
    dat=0;
    for (i=0;i<8;i++)
    {
        dat<<=1;
        dat|=DHT11_Read_Bit();
    }
    return dat;
}

//从DHT11读取一次数据
//temp:温度值(范围:0~50°)
//humi:湿度值(范围:20%~90%)
//返回值：0,正常;1,读取失败
u8 DHT11_Read_Data(u8 *temp,u8 *humi)
{
    u8 buf[5];
    u8 i;
    DHT11_Rst();
    if(DHT11_Check()==0)
    {
        for(i=0;i<5;i++)//读取40位数据
        {
            buf[i]=DHT11_Read_Byte();
        }
        if((buf[0]+buf[1]+buf[2]+buf[3])==buf[4])
        {
            *humi=buf[0];
            *temp=buf[2];
        }
    }
    else return 1;
    return 0;
}

//初始化DHT11的IO口 DQ 同时检测DHT11的存在
//返回1:不存在
//返回0:存在
u8 DHT11_Init(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);  //使能PA端口时钟
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;                //PG11端口配置
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;         //推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);                 //初始化IO口
    GPIO_SetBits(GPIOA,GPIO_Pin_6);                        //PG11 输出高

    DHT11_Rst();  //复位DHT11
    return DHT11_Check();//等待DHT11的回应
}

void DHT11_Mode(u8 mode)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    if(mode)
    {
        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    }
    else
    {
        GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_6;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    }
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}


