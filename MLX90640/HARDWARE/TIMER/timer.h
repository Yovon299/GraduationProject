#ifndef _TIMER_H
#define _TIMER_H

#include "system.h"
//////////////////////////////////////////////////////////////////////////////////	 
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK STM32F407开发板
//定时器 驱动代码	   
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//创建日期:2014/6/16
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2014-2024
//All rights reserved									  
////////////////////////////////////////////////////////////////////////////////// 	
//#define Servo_PWM6  TIM12->CCR2
//#define Servo_PWM5  TIM12->CCR1
#define Servo_PWM4  TIM8->CCR4
#define Servo_PWM3  TIM8->CCR3
#define Servo_PWM2  TIM8->CCR2
#define Servo_PWM1  TIM8->CCR1



void TIM1_Int_Init(u16 arr,u16 psc);
void TIM6_Init(u16 psc, u16 arr);
void TIM7_Init(u16 psc, u16 arr);
void TIM8_SERVO_Init(u16 arr,u16 psc);


uint32_t Get_Tick(void);


#endif
