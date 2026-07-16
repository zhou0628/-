#include "bsp_servo.h"

PWMx_Duty dutyB;

// 设置舵机周期
#define FERIOD (MAIN_Fosc / PRESCALER / SERVO_PREQ)

static void servo_gpio_init(void)
{
  GPIO_InitTypeDef GPIO_InitStructure; // 结构定义

  // 初始化舵机
  GPIO_InitStructure.Pin = GPIO_Pin_1;        // 指定要初始化的IO,
  GPIO_InitStructure.Mode = GPIO_OUT_PP;      // 指定IO的输入或输出方式,GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
  GPIO_Inilize(GPIO_P0, &GPIO_InitStructure); // 初始化
}
static PWMx_InitDefine PWMx_InitStructure;
static void servo_pwm_init(void)
{

  PWMx_InitStructure.PWM_Mode = CCMRn_PWM_MODE1; // PWM模式1
  PWMx_InitStructure.PWM_EnoSelect = ENO6P;      // 使能PWM7P输出
  PWM_Configuration(PWM6, &PWMx_InitStructure);  // 初始化PWM7通道

  PWMx_InitStructure.PWM_Period = FERIOD - 1;    // 周期时间,   0~65535
  PWMx_InitStructure.PWM_DeadTime = 0;           // 死区发生器设置, 0~255
  PWMx_InitStructure.PWM_MainOutEnable = ENABLE; // 主输出使能, ENABLE,DISABLE
  PWMx_InitStructure.PWM_CEN_Enable = ENABLE;    // 使能计数器, ENABLE,DISABLE
  PWM_Configuration(PWMB, &PWMx_InitStructure);  // 初始化PWM通用寄存器,  PWMA,PWMB

  PWMB_Prescaler(PRESCALER - 1); // 配置预分频系数

  // 初始化PWM7通道，设置为PWM模式并使能输出

  // 初始化PWMB的中断
  NVIC_PWM_Init(PWMB, DISABLE, Priority_0);

  PWM6_SW(PWM6_SW_P01);
}

void Servo_angle_set(float angle)
{

  u16 duty = 500 + (angle * 2000 / 180.0f);
  dutyB.PWM6_Duty = duty * FERIOD / 20000; // 90   20ms -> 20000us

  UpdatePwm(PWM6, &dutyB);
}

void bsp_servo_init(void)
{
  servo_gpio_init();
  servo_pwm_init();
  // 设置初始位置
  Servo_angle_set(0);
}