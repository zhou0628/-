#include "bsp_keys.h"
extern on_keys(u8 num);
// 4bit够存储四个按键上一次状态
u8 states = 0x0F; // 0b0000 1111

void bsp_keys_config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;																				// 结构定义
	GPIO_InitStructure.Pin = GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4; // 指定要初始化的IO, GPIO_Pin_0 ~ GPIO_Pin_7
	GPIO_InitStructure.Mode = GPIO_PullUp;																			// 指定IO的输入或输出方式,GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
	GPIO_Inilize(GPIO_P5, &GPIO_InitStructure);																	// 初始化
}

static void check_key_state(u8 i, bit key)
{
	if (GET_STATE(i) == 1 && key == 0)
	{
		printf("key%d按下\n", (int)(i + 1));
		on_keys(i);
		SET_LOW(i);
	}
	else if (GET_STATE(i) == 0 && key == 1)
	{
		printf("key%d松开\n", (int)(i + 1));
		SET_HIGH(i);
	}
}

void bsp_keys_scan()
{

	check_key_state(0, KEY1);

	check_key_state(1, KEY2);
	check_key_state(2, KEY3);
	check_key_state(3, KEY4);
}