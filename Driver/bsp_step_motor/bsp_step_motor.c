#include "bsp_step_motor.h"

//八拍序列，顺序严格对应 IN1,IN2,IN3,IN4
const u8 stepSeq[8][4] = {
    {1,0,0,0},
    {1,1,0,0},
    {0,1,0,0},
    {0,1,1,0},
    {0,0,1,0},
    {0,0,1,1},
    {0,0,0,1},
    {1,0,0,1}
};


static int my_abs(int num){
	if(num < 0){
		return -num;
	}else{
		return num;
	}
}

//步进电机初始化
void bsp_step_motor_config(){
	GPIO_InitTypeDef	GPIO_InitStructure;

	GPIO_InitStructure.Pin  = GPIO_Pin_4 | GPIO_Pin_5| GPIO_Pin_6;
	GPIO_InitStructure.Mode = GPIO_OUT_PP;
	GPIO_Inilize(GPIO_P1,&GPIO_InitStructure);
	
	GPIO_InitStructure.Pin  = GPIO_Pin_7;
	GPIO_InitStructure.Mode = GPIO_OUT_PP;
	GPIO_Inilize(GPIO_P4,&GPIO_InitStructure);
	
	step_motor_stop();
}

//正转：转1圈，转完保持力矩
void step_motor_forward_loop(){
	u32 i;  // 改成u32，防止溢出
	u8 j;
	for(i=0; i<4096; i++){ 
		j = i % 8;
		IN1 = stepSeq[j][0];
		IN2 = stepSeq[j][1];
		IN3 = stepSeq[j][2];
		IN4 = stepSeq[j][3];
		os_wait2(K_TMO,1);
	}
}

//反转：转1圈，转完保持力矩
void step_motor_reverse_loop(){
	u32 i;  // 改成u32，防止溢出
	u8 j;
	for(i=0; i<4096; i++){ 
		j = 7 - (i % 8);
		IN1 = stepSeq[j][0];
		IN2 = stepSeq[j][1];
		IN3 = stepSeq[j][2];
		IN4 = stepSeq[j][3];
		os_wait2(K_TMO,1);
	}
}

//停止转动
void step_motor_stop(){
	IN1 = 0;
	IN2 = 0;
	IN3 = 0;
	IN4 = 0;
}

//转动指定角度
void bsp_step_motor_turn(int angle){
   
	u32 steps = (u32)my_abs(angle) * 4096 / 360;
	u32 i;  // 循环变量也用u32
	u8 j;

	if(angle > 0)
	{
		for(i=0; i<steps; i++){
			j = i % 8;
			IN1 = stepSeq[j][0];
			IN2 = stepSeq[j][1];
			IN3 = stepSeq[j][2];
			IN4 = stepSeq[j][3];
			os_wait2(K_TMO,1);
		}
	}
	else
	{
		for(i=0; i<steps; i++){
			j = 7 - (i % 8);
			IN1 = stepSeq[j][0];
			IN2 = stepSeq[j][1];
			IN3 = stepSeq[j][2];
			IN4 = stepSeq[j][3];
			os_wait2(K_TMO,1);
		}
	}
}