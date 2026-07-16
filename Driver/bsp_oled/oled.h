#ifndef __OLED_H
#define __OLED_H

#include "config.h"	
#include	"STC8G_H_Delay.h"
#include	"STC8G_H_I2C.h"
#include	"STC8G_H_NVIC.h"
#include	"STC8G_H_Switch.h"
#include	"STC8G_H_GPIO.h"
#include	"STC8G_H_Timer.h"

//定义一个结构体
typedef struct{
	u16 year;
	u8 month;
	u8 day;
	u8 hour;
	u8 minute;
	u8 second;
}time_t;






//屏幕通过IIC写入
//addr:7位地址
#define IIC_OLED_WRITE(addr,reg,pdat,n) I2C_WriteNbyte(addr<<1, reg, pdat, n)
 
#define  u8 unsigned char 
#define  u16 unsigned int
#define  u32 unsigned int
	
#define OLED_CMD  0	//写命令
#define OLED_DATA 1	//写数据




void OLED_Time_Add(void);
void OLED_ColorTurn(u8 i);
void OLED_DisplayTurn(u8 i);
void OLED_WR_Byte(u8 dat,u8 cmd);
void OLED_Set_Pos(u8 x, u8 y);
void OLED_Display_On(void);
void OLED_Display_Off(void);
void OLED_Clear(void);
void OLED_ShowChar(u8 x,u8 y,u8 chr,u8 sizey);
u32 oled_pow(u8 m,u8 n);
void OLED_ShowNum(u8 x,u8 y,u32 num,u8 len,u8 sizey);
void OLED_ShowString(u8 x,u8 y,u8 *chr,u8 sizey);
void OLED_ShowChinese(u8 x,u8 y,u8 no,u8 sizey);
void OLED_DrawBMP(u8 x,u8 y,u8 sizex, u8 sizey,u8 BMP[]);
void OLED_Init(void);
void oled_init_gpio();
void oled_pla();
void oled_play();
#endif  
	 



