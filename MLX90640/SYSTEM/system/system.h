#ifndef __SYSTEM_H
#define __SYSTEM_H

#include "stm32f4xx.h"
//外设的相关头文件
#include "sys.h"
#include "delay.h"
#include "oled.h"
#include "led.h" 
#include "key.h" 
#include "adc.h"
#include "dac.h"
#include "Lcd_Driver.h"
#include "GUI.h"
#include "lcd_test.h"
#include "IIC.h"
#include "myiic.h"
#include "MLX90640.h"
#include "MLX90640_I2C_Driver.h"
#include <MLX90640_API.h>
#include "expend_pix.h" 

#include "timer.h"

#include "key.h"

//C library function related header file
//C库函数的相关头文件
#include <stdio.h> 
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>


typedef struct{
	float max;
	float min;
	float aver;
}_temperature_status;

extern _temperature_status temperature;
extern float mlx90640To[768];
extern u32 tim7_clk;

void systemInit(void);


#endif 
