#include "bsp_bluetooth.h"

static void bluetooth_gpio_init(void)
{
    // 初始化按键引脚为输入模式
    //key
    GPIO_InitTypeDef GPIO_InitStructure;        //结构定义
    GPIO_InitStructure.Pin = GPIO_Pin_6;        //指定要初始化的IO, GPIO_Pin_0 ~ GPIO_Pin_7
    GPIO_InitStructure.Mode = GPIO_PullUp;      //指定IO的输入或输出方式,GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
    GPIO_Inilize(GPIO_P4, &GPIO_InitStructure); //初始化

    GPIO_InitStructure.Pin = GPIO_Pin_0 | GPIO_Pin_1; //指定要初始化的IO, GPIO_Pin_0 ~ GPIO_Pin_7
    GPIO_InitStructure.Mode = GPIO_PullUp;            //指定IO的输入或输出方式,GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
    GPIO_Inilize(GPIO_P1, &GPIO_InitStructure);       //初始化

    GPIO_InitStructure.Pin = GPIO_Pin_6;        //指定要初始化的IO, GPIO_Pin_0 ~ GPIO_Pin_7
    GPIO_InitStructure.Mode = GPIO_PullUp;      //指定IO的输入或输出方式,GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
    GPIO_Inilize(GPIO_P0, &GPIO_InitStructure); //初始化
}
/***************  串口初始化函数 *****************/
static void UART2_config(void)
{
    COMx_InitDefine COMx_InitStructure; //结构定义

    COMx_InitStructure.UART_Mode = UART_8bit_BRTx;  //模式, UART_ShiftRight,UART_8bit_BRTx,UART_9bit,UART_9bit_BRTx
    COMx_InitStructure.UART_BRT_Use = BRT_Timer2;   //选择波特率发生器, BRT_Timer1, BRT_Timer2 (注意: 串口2固定使用BRT_Timer2)
    COMx_InitStructure.UART_BaudRate = 9600ul;      //波特率, 一般 110 ~ 115200
    COMx_InitStructure.UART_RxEnable = ENABLE;      //接收允许,   ENABLE或DISABLE
    COMx_InitStructure.BaudRateDouble = DISABLE;    //波特率加倍, ENABLE或DISABLE
    UART_Configuration(UART2, &COMx_InitStructure); //初始化串口1 UART1,UART2,UART3,UART4
    NVIC_UART2_Init(ENABLE, Priority_1);            //中断使能, ENABLE/DISABLE; 优先级(低到高) Priority_0,Priority_1,Priority_2,Priority_3

    UART2_SW(UART2_SW_P10_P11); //UART1_SW_P30_P31,UART1_SW_P36_P37,UART1_SW_P16_P17,UART1_SW_P43_P44
}

void bsp_bluetooth_init(void)
{
    bluetooth_gpio_init();
    UART2_config();
}
