#ifndef __BSP_KEYS_H
#define __BSP_KEYS_H
#include "config.h"
#include "STC8G_H_GPIO.h"

#define KEY1 P51
#define KEY2 P52
#define KEY3 P53
#define KEY4 P54

// 设置按键位的状态
#define GET_STATE(i) ((states >> (i)) & 0x01)
// 设置按键位的状态
#define SET_LOW(i) (states &= (~(1 << i)))
#define SET_HIGH(i) (states |= (1 << i))

void bsp_keys_config(void);

void bsp_keys_scan(void);

#endif