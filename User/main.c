//头文件声明区
#include "debug.h"//必要系统头文件
#include "lcd.h"//屏幕头文件
#include "pic.h" //图片头文件
#include "dht11.h" //温湿度
#include "timer.h"  //定时器头文件
#include "USART.h"//串口
#include <stdio.h>
#include "mq135.h"//空气质量
#include "adc.h"//空气质量adc
#include "LDR.h"//光敏
#include "body_hw.h"
#include "esp8266.h"
#include "string.h" //数组函数相关头文件
#include "led.h"
#include "key.h"
#include "fen.h"    // 新增风扇控制fen
#include "stepmotor.h"//步进电机
#include "HW.h"//红外
#include "adcx.h"//红外数字传感
/*函数声明区*/
unsigned long int uwtick;             //系统计时变量
void TIM3_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));//定时器3快速中断
void USART3_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));//串口3快速中断
//void USART6_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));//串口6快速中断
void GPIO_LED_INIT(void); // led初始化
void led(int led_flag);//调用led的函数
/*变量声明区*/
u8 temp;//温度
u8 humi;//湿度
u16 value;//DO输出电压
u16 light;
u16 people = 0;
u16 pre_people = 0;
u16 fengshan_flag=0;          //风扇标志位
u8 led_flag=0;                //led的标志位
u16 value_hw;//红外数字量
volatile uint8_t zd_flag = 0;  // 0:手动模式, 1:自动模式
u16 time5000ms;                      //5秒钟计时变量，用来切换模式
uint8_t HW_flag = 0;//0--没人，1--有人
extern u8 Res;

// 引脚定义
#define KEY_PIN  GPIO_Pin_13   // 按键连接在PC13
#define KEY_PORT GPIOC
#define LED_PIN  GPIO_Pin_0    // LED连接在PA0
#define LED_PORT GPIOA

// 声明延时函数（避免多重定义）
//void MyDelay_Ms(uint32_t ms);
//
void Beep_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}
//// 按键初始化
//void KEY_Init(void) {
//    GPIO_InitTypeDef GPIO_InitStructure = {0};
//    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
//
//    GPIO_InitStructure.GPIO_Pin = KEY_PIN;
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
//    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//    GPIO_Init(KEY_PORT, &GPIO_InitStructure);
//}
//
//// LED初始化（高电平点亮）
//void GPIO_LED_INIT(void) {
//    GPIO_InitTypeDef GPIO_InitStructure = {0};
//    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
//
//    GPIO_InitStructure.GPIO_Pin = LED_PIN;
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
//    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//    GPIO_Init(LED_PORT, &GPIO_InitStructure);
//
//    // 确保初始状态为低电平（熄灭）
//    GPIO_ResetBits(LED_PORT, LED_PIN);
//}
//
//// 改进的按键扫描函数
//uint8_t KEY_Scan(void) {
//    static uint8_t key_up = 1; // 按键松开标志
//
//    if(key_up && (GPIO_ReadInputDataBit(KEY_PORT, KEY_PIN) == 0)) {
//        MyDelay_Ms(20); // 延时消抖
//        if(GPIO_ReadInputDataBit(KEY_PORT, KEY_PIN) == 0) {
//            key_up = 0;
//            return 1; // 确认按键按下
//        }
//    } else if(GPIO_ReadInputDataBit(KEY_PORT, KEY_PIN) == 1) {
//        key_up = 1;
//    }
//    return 0; // 无按键按下
//}




//风扇
//void GPIO_fengshan_INIT(void)
//{
//    GPIO_InitTypeDef GPIO_InitStructure = {0};//定义结构体，用于传参；
//    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);//修改部分，打开对应引脚时钟；总线为APB2;打开GPIOE;
//    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;//CPIOE对应的具体引脚；
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
//    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//    GPIO_Init(GPIOD, &GPIO_InitStructure);
//    // 初始状态：风扇关闭
//   GPIO_SetBits(GPIOD, GPIO_Pin_12); // 开漏输出模式下，设置高电平为关闭
//}




void Tim2_Init(u16 arr,u16 psc)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    NVIC_InitTypeDef NVIC_InitStructure;
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    TIM_TimeBaseInitStruct.TIM_ClockDivision=0;//时钟分割
    TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;//设置为向上计数
    TIM_TimeBaseInitStruct.TIM_Period=arr;//自动重装载值，5000为500ms
    TIM_TimeBaseInitStruct.TIM_Prescaler=psc;//设置分频值

    TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);
    TIM_ITConfig(TIM2, TIM_IT_Update|TIM_IT_Trigger, ENABLE);



    NVIC_InitStructure.NVIC_IRQChannel=TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority=3;
    NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;

    NVIC_Init(&NVIC_InitStructure);

    TIM_Cmd(TIM2, ENABLE);
}
void UART_SendInt(USART_TypeDef* USARTx, int num) {
            char buffer[16];
            sprintf(buffer, "%d", num);   // 将整数转为字符串
            UART_SendString(USARTx, buffer);
        }
void DHT11_proc(void)
{
            //在读取数据后发送数值
           if (DHT11_Read_Data(&temp, &humi) == 0) {
               UART_SendString(USART3, "temp: ");
               UART_SendInt(USART3, temp);  // 发送温度值
               UART_SendString(USART3, ", humi: ");
               UART_SendInt(USART3, humi);  // 发送湿度值
               UART_SendString(USART3, "\r\n"); // 换行
           } else {
               UART_SendString(USART3, "DHT11 Read Error\r\n");
           }
           if(zd_flag==0){
           //实时显示温度数据
           LCD_ShowNum(10+48, 20, temp, 2, RED, WHITE, 16); // 显示温度值（如"25"）
           LCD_Fill(10+64, 20, 90, 40, WHITE);//背景全白
           LCD_ShowChar(10+64,20,'C',RED,WHITE,16,0);
           LCD_ShowNum(10+48, 40, humi, 2, RED, WHITE, 16); // 显示湿度值（如"60"）
           LCD_Fill(10+64, 40, 90, 60, WHITE);//背景全白
           LCD_ShowChar(10+64,40,'%',RED,WHITE,16,0);
           LCD_ShowChar(10+74,40,'R',RED,WHITE,16,0);
           LCD_ShowChar(10+83,40,'H',RED,WHITE,16,0);
           }
           else {
               LCD_ShowChinese(10+48,20,"待",RED,WHITE,16,0);
               LCD_ShowChinese(10+64,20,"机",RED,WHITE,16,0);
               LCD_ShowChinese(10+48,40,"待",RED,WHITE,16,0);
               LCD_ShowChinese(10+64,40,"机",RED,WHITE,16,0);
        }

}
void mq135_proc(void)
{
    value = MQ135_GetData();  //实时读取电压
                 UART_SendString(USART3, "value: ");
                 UART_SendInt(USART3, value);  // 发送电压值
                 if(zd_flag==0){
                 if(value)
                 {
                     LCD_ShowChinese(10+80,80,"异",RED,WHITE,16,0);//异
                     LCD_ShowChinese(10+96,80,"常",RED,WHITE,16,0); //常
                     GPIO_SetBits(GPIOA, GPIO_Pin_13);//蜂鸣器报警
                 }
                 else
                 {
                     LCD_ShowChinese(10+80,80,"正",RED,WHITE,16,0); //正
                     LCD_ShowChinese(10+96,80,"常",RED,WHITE,16,0); //常
                     GPIO_ResetBits(GPIOA, GPIO_Pin_13);
                 }}
                 else {
                     LCD_ShowChinese(10+80,80,"待",RED,WHITE,16,0); //正
                     LCD_ShowChinese(10+96,80,"机",RED,WHITE,16,0); //常
                         }

}
void LDR_proc(void)
{
    light=LDR_LuxData();//实时读取光照强度；
                    UART_SendString(USART3, "light: ");
                    UART_SendInt(USART3, light);
                    if(zd_flag==0)
                    {LCD_Fill(10+80, 100, 122, 116, WHITE);//背景全白
                    LCD_ShowNum(10+80, 100, light, 2, RED, WHITE, 16);}
                    else {
                        LCD_ShowChinese(10+80,100,"待",RED,WHITE,16,0); //常
                        LCD_ShowChinese(10+96,100,"机",RED,WHITE,16,0); //常
                    }
}
//     红外传感
void HW_proc(void)
{
    value_hw = HW_GetData();
    if(value_hw == 1) {
        zd_flag = 0;

    } }
//void people_proc(void)
//{
//    people = BODY_HW_GetData();//人体检测
//                   UART_SendString(USART3, "people: ");
//                   UART_SendInt(USART3, people);//串口发送数据
//                   if(people!=pre_people)
//                           {
//                               if(people == 1)
//                               {
//                                   LCD_ShowChinese(10+80,60,"有",RED,WHITE,16,0);//有
//                                   LCD_ShowChinese(10+96,60,"人",RED,WHITE,16,0);//人
//                               }
//                               else
//                               {
//                                   LCD_ShowChinese(10+80,60,"没",RED,WHITE,16,0);//没
//                                   LCD_ShowChinese(10+96,60,"人",RED,WHITE,16,0);//人
//                               }
//                           }
//
//                           pre_people = people;
//
//}
void LED1_proc(void)
{
   if(zd_flag==0)
       GPIO_SetBits(GPIOA, GPIO_Pin_0);
}
void LED_flag_proc(void)
{
    if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == Bit_SET) {
                // PA0为高电平时设置标志
                led_flag = 1;
            } else {
                // PA0为低电平时清除标志
                led_flag = 0;
            }

            // 根据标志更新显示
            if (led_flag == 1) {
                LCD_ShowChinese(10+48, 60, "开", RED, WHITE, 16, 0);
                LCD_ShowChinese(10+64, 60, "启", RED, WHITE, 16, 0);
            } else {
                LCD_ShowChinese(10+48, 60, "关", RED, WHITE, 16, 0);
                LCD_ShowChinese(10+64, 60, "闭", RED, WHITE, 16, 0);
            }
}
void LCD_proc(void)//LCD屏幕设置
{
        LCD_Fill(0, 0, 127, 127, WHITE);//背景全白
        LCD_ShowPicture(1,1,128,128,gImage_1);//图片背景
        lcd_show_chinese(32, 50, "正在启动", RED, WHITE, 16, 0);
        //lcd_show_chinese(32, 50, "芯火征程", RED, WHITE, 16, 0);


        unsigned char i=0;
        while(i<128)
        {
        LCD_DrawLine(i,100,i,127,RED);
        Delay_Ms(30);
        i++;
        }
        lcd_show_chinese(32, 50, "启动成功", RED, WHITE, 16, 0);

        Delay_Ms(500);
        LCD_Fill(0, 0, 127, 127, WHITE);//背景全白


        lcd_show_chinese(10, 20, "温度:", RED, WHITE, 16, 0);
        LCD_ShowChar(10+64,20,'C',RED,WHITE,16,0);

        lcd_show_chinese(10, 40, "湿度:", RED, WHITE, 16, 0);
        LCD_ShowChar(10+64,40,'%',RED,WHITE,16,0);

        lcd_show_chinese(10, 80, "空气质量:", RED, WHITE, 16, 0);


        //人员感应
        lcd_show_chinese(10, 60, "灯光:", RED, WHITE, 16, 0);

            //风扇
 //       lcd_show_chinese(10, 80, "风扇:", RED, WHITE, 16, 0);

            //风扇
        lcd_show_chinese(10, 100, "光照强度:", RED, WHITE, 16, 0);

}
void LCD1_proc(void)//LCD屏幕循环
{
    if(zd_flag==0){
          lcd_show_chinese(26, 0, "手动模式", RED, WHITE, 16, 0);
        }
            else {
                 lcd_show_chinese(26, 0, "休眠模式", RED, WHITE, 16, 0);
                 GPIO_ResetBits(GPIOA, GPIO_Pin_0);

                   }
}
void YY_proc(void)//语言
{
    switch(Res)
                {
                    case 1:
                       GPIO_ResetBits(GPIOA, GPIO_Pin_0);
                    break;

                    case 2:
                        GPIO_ResetBits(GPIOA, GPIO_Pin_0);
                    break;

                    default:
                        break;
                }
}
/*系统计时定时器3中断服务函数*/
void TIM3_IRQHandler(void)//每1毫秒
{
    if(TIM_GetITStatus(TIM3, TIM_IT_Update)!=RESET)
    {
      uwtick++;//系统计时变量自增
      if(value_hw==0)//没人的状态
            {
              if(++time5000ms==15000)//计时5秒
              {
                  time5000ms=0;
                  zd_flag=1;
              }
            }
        }
    TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
}
/*任务调度器相关*/
typedef struct
{
    void (*task_func)(void);//任务函数
    unsigned long int rate_ms;  //任务执行周期
    unsigned long int last_run; //任务上次运行的时间
}task_t;

task_t scheduler_task[]={
        {DHT11_proc,100,0},//温度处理函数，100毫秒执行一次，0秒开始执行
        {mq135_proc,100,0},//空气质量处理函数，100毫秒执行一次，0秒开始执行
        //{people_proc,300,0},//人体感应处理函数，300毫秒执行一次，0秒开始执行
        {LDR_proc,50,0},
        {HW_proc,50,0},
        {LCD1_proc,50,0},
        {LED_flag_proc,50,0},
        {YY_proc,20,0},
};
unsigned char task_num;  //任务数量变量
void scheduler_init()
{
    task_num=sizeof(scheduler_task)/sizeof(task_t);  //计算任务数量
}
void scheduler_run()
{
    unsigned char i;
    for(i=0;i<task_num;i++)
    {
        unsigned long int now_time=uwtick;  //更新当前系统时间
        if(now_time> (scheduler_task[i].last_run+scheduler_task[i].rate_ms) )
        {
            scheduler_task[i].last_run=now_time;//记录本次运行时间
            scheduler_task[i].task_func();//运行任务
        }
    }
}
// 自定义延时函数实现（避免与其他文件的冲突）
void MyDelay_Ms(uint32_t ms) {
    for (volatile uint32_t i = 0; i < ms; i++) {
        for (volatile uint32_t j = 0; j < 5000; j++) {
            __asm__ volatile ("nop"); // 空操作
        }
    }
}


int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//中断分组
	SystemCoreClockUpdate();//系统时钟配置
	Delay_Init();//延时函数初始化
	USART_Printf_Init(115200);	//串口波特率
	//GPIO_LED_INIT();//LED引脚
	//led(1);//初始默认LED开启
	//GPIO_fengshan_INIT();//风扇引脚初始化
	LCD_Init();//屏幕初始化
	Usart3_Init();
	UART6_Config();
	LDR_Init();
	LCD_proc();
   // esp8266_init();
    Delay_Ms(10);
    Tim3_Init(1000,96-1);//系统计时定时器初始化
    scheduler_init();//调度器初始化
    //uart6_send_string("hello world", 12);
   // onenet_init();
    KEY_Init();
    FAN_KEY_Init();
    LED_Init();     // 初始化LED
    fen_Init();
    MODE_KEY_Init();
    //uint8_t led_state = 0;
    LED_Off();
    fen_Control(0); // 风扇关闭
   //GPIO_ResetBits(GPIOD, GPIO_Pin_13);//开风扇
   //GPIO_SetBits(GPIOA, GPIO_Pin_13);//蜂鸣器开启
//    MOTOR_Init();
    HW_Init();
    LED1_proc();
    GPIO_SetBits(GPIOA, GPIO_Pin_0);
	while(1)
    {// 检测按键
        if(KEY_Scan() == 1) {
            // 翻转LED状态
            LED_Toggle();
        }

        // 控制风扇的按键
                if(FAN_KEY_Scan() == 1) {
                    fen_Toggle();
                }
//                if(MODE_KEY_Scan() == 1) {
//                            // 切换模式
//                            zd_flag = !zd_flag;
//                            MyDelay_Ms(200);
//                }

        // 主循环延时
        MyDelay_Ms(10);
//步进电机
//        MOTOR_Direction_Angle(1,0,90,12);
//                Delay_Ms(1000);
//                MOTOR_Direction_Angle(1,0,90,12);
//                Delay_Ms(1000);
//
//
//                //红外传感
//                        value_hw = HW_GetData();
//                        Delay_Ms(200);


//	    /*串口输出*/
//	    Delay_Ms(1000);
//	     //在读取数据后发送数值
//	    if (DHT11_Read_Data(&temp, &humi) == 0) {
//	        UART_SendString(USART3, "temp: ");
//	        UART_SendInt(USART3, temp);  // 发送温度值
//	        UART_SendString(USART3, ", humi: ");
//	        UART_SendInt(USART3, humi);  // 发送湿度值
//	        UART_SendString(USART3, "\r\n"); // 换行
//	    } else {
//	        UART_SendString(USART3, "DHT11 Read Error\r\n");
//	    }
//	    //实时显示温度数据
//	    LCD_ShowNum(10+48, 0, temp, 2, RED, WHITE, 16); // 显示温度值（如"25"）
//	    LCD_ShowNum(10+48, 20, humi, 2, RED, WHITE, 16); // 显示湿度值（如"60"）
//        if(temp>25)
//        {
//            GPIO_fengshan_INIT();
//        }
	    scheduler_run();//调度器运行
//	    value = MQ135_GetData();  //实时读取电压
//	            UART_SendString(USART3, "value: ");
//	            UART_SendInt(USART3, value);  // 发送电压值
//	            if(value)
//	            {
//	                LCD_ShowChinese(10+80,40,"异",RED,WHITE,16,0);//异
//	                LCD_ShowChinese(10+96,40,"常",RED,WHITE,16,0); //常
//
//	            }
//	            else
//	            {
//	                LCD_ShowChinese(10+80,40,"正",RED,WHITE,16,0); //正
//	                LCD_ShowChinese(10+96,40,"常",RED,WHITE,16,0); //常
//	            }



//	            light=LDR_LuxData();//实时读取光照强度；
//	            UART_SendString(USART3, "light: ");
//	            UART_SendInt(USART3, light);
//	            LCD_ShowNum(10+80, 100, light, 2, RED, WHITE, 16);

//	            people = BODY_HW_GetData();//人体检测
//	            UART_SendString(USART3, "people: ");
//	            UART_SendInt(USART3, people);//串口发送数据
//	            if(people!=pre_people)
//	                    {
//	                        if(people == 1)
//	                        {
//	                            LCD_ShowChinese(10+80,60,"有",RED,WHITE,16,0);//有
//	                            LCD_ShowChinese(10+96,60,"人",RED,WHITE,16,0);//人
//	                        }
//	                        else
//	                        {
//	                            LCD_ShowChinese(10+80,60,"没",RED,WHITE,16,0);//没
//	                            LCD_ShowChinese(10+96,60,"人",RED,WHITE,16,0);//人
//	                        }
//	                    }
//
//	                    pre_people = people;
//	                   Delay_Ms(300);
	}
}
