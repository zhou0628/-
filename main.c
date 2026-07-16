#include "Config.h"
#include "STC8H.H"
#include "STC8G_H_Delay.h"
#include "STC8G_H_GPIO.h"
#include "STC8G_H_NVIC.h"
#include "STC8G_H_Timer.h"
#include "STC8G_H_UART.h"
#include "STC8H_PWM.h"
#include "STC8G_H_Switch.h"
#include "RTX51TNY.H"
#include "bsp_keys.h"
#include "bsp_bluetooth.h"
#include "bsp_servo.h"
#include "oled.h"
#include "DHT11.h"
#include "PCF8563.h"
#include "bsp_step_motor.h"

bit urat4_rx_flag = 0;
/******************* IO配置函数 *******************/
void GPIO_config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;              // 结构定义
    GPIO_InitStructure.Pin = GPIO_Pin_0 | GPIO_Pin_1; // 指定要初始化的IO, GPIO_Pin_0 ~ GPIO_Pin_7
    GPIO_InitStructure.Mode = GPIO_PullUp;            // 指定IO的输入或输出方式,GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
    GPIO_Inilize(GPIO_P3, &GPIO_InitStructure);       // 初始化
    GPIO_InitStructure.Pin = GPIO_Pin_2 | GPIO_Pin_3; // 指定要初始化的IO, GPIO_Pin_0 ~ GPIO_Pin_7
    GPIO_InitStructure.Mode = GPIO_PullUp;            // 指定IO的输入或输出方式,GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
    GPIO_Inilize(GPIO_P0, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = GPIO_Pin_3;        // 指定要初始化的IO, GPIO_Pin_0 ~ GPIO_Pin_7
    GPIO_InitStructure.Mode = GPIO_OUT_PP;      // 指定IO的输入或输出方式,GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
    GPIO_Inilize(GPIO_P5, &GPIO_InitStructure); // 初始化
}

/***************  串口初始化函数 *****************/
void UART_config(void)
{
    COMx_InitDefine COMx_InitStructure; // 结构定义

    COMx_InitStructure.UART_Mode = UART_8bit_BRTx;  // 模式, UART_ShiftRight,UART_8bit_BRTx,UART_9bit,UART_9bit_BRTx
    COMx_InitStructure.UART_BRT_Use = BRT_Timer2;   // 选择波特率发生器, BRT_Timer1, BRT_Timer2 (注意: 串口2固定使用BRT_Timer2)
    COMx_InitStructure.UART_BaudRate = 9600ul;      // 波特率, 一般 110 ~ 115200
    COMx_InitStructure.UART_RxEnable = ENABLE;      // 接收允许,   ENABLE或DISABLE
    COMx_InitStructure.BaudRateDouble = DISABLE;    // 波特率加倍, ENABLE或DISABLE
    UART_Configuration(UART1, &COMx_InitStructure); // 初始化串口1 UART1,UART2,UART3,UART4
    NVIC_UART1_Init(ENABLE, Priority_1);            // 中断使能, ENABLE/DISABLE; 优先级(低到高) Priority_0,Priority_1,Priority_2,Priority_3

    UART1_SW(UART1_SW_P30_P31); // UART1_SW_P30_P31,UART1_SW_P36_P37,UART1_SW_P16_P17,UART1_SW_P43_P44
}
/***************  串口初始化函数 *****************/
void UART4_config(void)
{
    COMx_InitDefine COMx_InitStructure; // 结构定义

    COMx_InitStructure.UART_Mode = UART_8bit_BRTx;  // 模式, UART_ShiftRight,UART_8bit_BRTx,UART_9bit,UART_9bit_BRTx
    COMx_InitStructure.UART_BRT_Use = BRT_Timer2;   // 选择波特率发生器, BRT_Timer1, BRT_Timer2 (注意: 串口2固定使用BRT_Timer2)
    COMx_InitStructure.UART_BaudRate = 9600ul;      // 波特率, 一般 110 ~ 115200
    COMx_InitStructure.UART_RxEnable = ENABLE;      // 接收允许,   ENABLE或DISABLE
    COMx_InitStructure.BaudRateDouble = DISABLE;    // 波特率加倍, ENABLE或DISABLE
    UART_Configuration(UART4, &COMx_InitStructure); // 初始化串口1 UART1,UART2,UART3,UART4
    NVIC_UART4_Init(ENABLE, Priority_1);            // 中断使能, ENABLE/DISABLE; 优先级(低到高) Priority_0,Priority_1,Priority_2,Priority_3

    UART4_SW(UART4_SW_P02_P03); // UART1_SW_P30_P31,UART1_SW_P36_P37,UART1_SW_P16_P17,UART1_SW_P43_P44
}
/***************  接收函数 *****************/

void urat1_on_press()
{
    //	收到的数据都在 RX1_Buffer , 一共收到 COM1.RX_Cnt 个数
    printf("rect");
}
/***************  蓝牙接收函数 *****************/
void urat2_on_press()
{
    //	收到的数据都在 RX2_Buffer , 一共收到 COM2.RX_Cnt 个数
    if (RX2_Buffer[0] == 0x01)
    {
        printf("开闸\n");
        Servo_angle_set(90);
    }
    else if (RX2_Buffer[0] == 0x02)
    {
        printf("关闸\n");
        Servo_angle_set(0);
    }
}

/***************  语音接收函数 *****************/
void urat4_on_press()
{
    printf("1");
    //	收到的数据都在 RX1_Buffer , 一共收到 COM1.RX_Cnt 个数
    if (RX4_Buffer[0] == 0x01)
    {
        // printf("感冒\n");
        // 六十度来到感冒药位置
        bsp_step_motor_turn(-60);
        // os_wait2(K_TMO, 200);
        // 90度打开盖子
        Servo_angle_set(90);
        // 转动回去
        bsp_step_motor_turn(60);
        // 0度关闭盖子
        Servo_angle_set(0);
    }
    else if (RX4_Buffer[0] == 0x02)
    {
        // 六十度来到感冒药位置
        bsp_step_motor_turn(-120);
        // os_wait2(K_TMO, 200);
        // 90度打开盖子
        Servo_angle_set(90);
        // 转动回去
        bsp_step_motor_turn(120);
        // 0度关闭盖子
        Servo_angle_set(0);
    }
    else if (RX4_Buffer[0] == 0x03)
    {
        // 六十度来到胃药位置
        bsp_step_motor_turn(-180);
        // os_wait2(K_TMO, 200);
        // 90度打开盖子
        Servo_angle_set(90);
        // 转动回去
        bsp_step_motor_turn(180);
        // 0度关闭盖子
        Servo_angle_set(0);
    }
    else if (RX4_Buffer[0] == 0x04)
    {
        // 六十度来到布洛芬位置
        bsp_step_motor_turn(120);
        // os_wait2(K_TMO, 200);
        // 90度打开盖子
        Servo_angle_set(90);
        // 转动回去
        bsp_step_motor_turn(-120);
        // 0度关闭盖子
        Servo_angle_set(0);
    }
    else if (RX4_Buffer[0] == 0x05)
    {
        // 六十度来到蚊子药位置
        bsp_step_motor_turn(60);
        // os_wait2(K_TMO, 200);
        // 90度打开盖子
        Servo_angle_set(90);
        // 转动回去
        bsp_step_motor_turn(-60);
        // 0度关闭盖子
        Servo_angle_set(0);
    }
    else if (RX4_Buffer[0] == 0x06)
    {
        // 六十度来到过敏药位置
        bsp_step_motor_turn(360);
        // os_wait2(K_TMO, 200);
        // 90度打开盖子
        Servo_angle_set(90);
        // 转动回去
        bsp_step_motor_turn(-360);
        // 0度关闭盖子
        Servo_angle_set(0);
    }
}

void on_keys(u8 num)
{
    printf("%d", (int)num + 1);
    if (num + 1 == 1)
    {
        // 打开盖子
        Servo_angle_set(90);
    }
    else if (num + 1 == 3)
    {
        // 关闭盖子
        Servo_angle_set(0);
    }
    else if (num + 1 == 2)
    {
        // 六十度来到感冒药位置
        bsp_step_motor_turn(60);
    }
    else if (num + 1 == 4)
    {
        // 六十度来到胃药位置
        bsp_step_motor_turn(180);
    }
}

/************************ 定时器配置 ****************************/
void Timer_config(void) // 每隔10us产生中断
{
    TIM_InitTypeDef TIM_InitStructure; // 结构定义

    // 定时器0做16位自动重装, 中断频率为100000HZ，中断函数从P6.7取反输出50KHZ方波信号.
    TIM_InitStructure.TIM_Mode = TIM_16BitAutoReload;             // 指定工作模式,   TIM_16BitAutoReload,TIM_16Bit,TIM_8BitAutoReload,TIM_16BitAutoReloadNoMask
    TIM_InitStructure.TIM_ClkSource = TIM_CLOCK_1T;               // 指定时钟源,     TIM_CLOCK_1T,TIM_CLOCK_12T,TIM_CLOCK_Ext
    TIM_InitStructure.TIM_ClkOut = DISABLE;                       // 是否输出高速脉冲, ENABLE或DISABLE
    TIM_InitStructure.TIM_Value = 65536UL - (MAIN_Fosc / 1000UL); // 初值, 周期/定时时间 1000us   定时器频率 10us
    TIM_InitStructure.TIM_Run = ENABLE;                           // 是否初始化后启动定时器, ENABLE或DISABLE

    Timer_Inilize(Timer1, &TIM_InitStructure); // 初始化Timer0	  Timer0,Timer1,Timer2,Timer3,Timer4

    NVIC_Timer1_Init(ENABLE, Priority_0); // 中断使能, ENABLE/DISABLE; 优先级(低到高) Priority_0,Priority_1,Priority_2,Priority_3
}

void sys_init(void)
{
    EAXSFR(); /* 扩展寄存器访问使能 */
    // 初始化URAT引脚
    GPIO_config();
    // 串口初始化
    UART_config();
    UART4_config();
    // 定时器初始化
    Timer_config();
    // 按键初始化
    bsp_keys_config();
    // 蓝牙初始化
    bsp_bluetooth_init();
    // oled
    oled_init_gpio();
    // 舵机
    bsp_servo_init();
    // OLED
    OLED_Init();
    // DHT11
    DHT11_init();
    // PCF8563
    PCF8563_init();
    bsp_step_motor_config();
}
/************************ 主函数 ****************************/
void task0() _task_ 0
{

    sys_init();

    // 中断总开关
    EA = 1;
    printf("app_start\n");
    os_create_task(1);
    os_create_task(2);
    os_create_task(3); // 创建串口4处理任务
    os_delete_task(0);
}
// 按键扫描任务
void task1() _task_ 1
{
    while (1)
    {
        bsp_keys_scan();
        os_wait2(K_TMO, 5);
    }
}

// 串口4处理任务
void task3() _task_ 3
{
    while (1)
    {
        if (urat4_rx_flag)
        {
            urat4_rx_flag = 0;
            urat4_on_press();
        }
        os_wait2(K_TMO, 5);
    }
}
void DHT11_get()
{
    float humidity;
    float temperature;

    int8 rst = DHT11_get_info(&humidity, &temperature);

    if (rst == SUCCESS)
    {
        printf("humidity: %.1f%% temperature: %.1f??\n", humidity, temperature);
        OLED_ShowString(0, 4, "sd:", 16);
        OLED_ShowNum(24, 4, humidity, 2, 16);
        OLED_ShowString(0, 6, "wd:", 16);
        OLED_ShowNum(24, 6, temperature, 2, 16);
    }
    else
    {
        printf("read error: %d\n", (int)rst);
    }
}
u8 buffer[20];
u8 buffer1[20];
Clock_t c;
void task2() _task_ 2
{

    OLED_Clear();
    OLED_WR_Byte(0xAF, OLED_CMD);

    OLED_ColorTurn(0);
    OLED_DisplayTurn(0);

    c.year = 2026, c.month = 5, c.day = 26, c.week = 2;
    c.hour = 23, c.minute = 59, c.second = 55;

    PCF8563_set_clock(c);
    while (1)
    {

        PCF8563_get_clock(&c);

        sprintf(buffer, "Time:%04d-%02d-%02d", (int)c.year, (int)c.month, (int)c.day);
        sprintf(buffer1, "Day:%02d:%02d:%02d", (int)c.hour, (int)c.minute, (int)c.second);
        OLED_ShowString(0, 0, buffer, 16);
        OLED_ShowString(0, 2, buffer1, 16);

        // ????温湿度数据
        DHT11_get();

        os_wait2(K_TMO, 200);
    }
}