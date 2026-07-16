#ifndef _BSP_STEP_MOTOR_
#define	_BSP_STEP_MOTOR_
#include	"STC8G_H_GPIO.h"
#include "config.h"
#include "RTX51TNY.H"
//步进电机模块引脚宏定义
#define IN1 P47
#define IN2 P14
#define IN3 P15
#define IN4 P16

//步进电机初始化
void bsp_step_motor_config();

//正转
void step_motor_forward_loop();

//反转
void step_motor_reverse_loop();

//停止转动
void step_motor_stop();

//转动指定角度
void bsp_step_motor_turn(int angle);
#endif