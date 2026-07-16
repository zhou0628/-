#ifndef __BSP_SERVO_H__
#define __BSP_SERVO_H__

#include "config.h"
#include "STC8G_H_GPIO.h"
#include "STC8H_PWM.h"
#include "STC8G_H_Switch.h"
#include "STC8G_H_NVIC.h"
// 舵机预分频系数
#define PRESCALER 10

// 舵机需要50ms
#define SERVO_PREQ 50

void bsp_servo_init(void);

void Servo_angle_set(float angle);

//void servo_set_star_off(u8 enable);

#endif