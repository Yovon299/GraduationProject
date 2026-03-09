#ifndef __MLX90640_H
#define	__MLX90640_H

//头文件
#include "stm32f4xx.h"
#include "stdint.h"

#define thisabs(x) ((x)>0?(x):-(x))
#define Warm_Toned 0.75	//暖色调占比[0~0.99]
#define Presume_TempMax 35		//设定环境温度输入可能的最大值[1~255]


#define  FPS2HZ   0x02
#define  FPS4HZ   0x03
#define  FPS8HZ   0x04
#define  FPS16HZ  0x05
#define  FPS32HZ  0x06

#define  MLX90640_ADDR 0x33
#define	 RefreshRate FPS4HZ  //推荐用4Hz，干扰少
#define  TA_SHIFT 8          //Default shift for MLX90640 in open air


typedef struct 
{
	float com_R0;				//T0中心点温度
	float com_R1;				//Ta传感器自身温度
	float com_R2;				//Tmax目标最高温度
	float com_R3;				//Tmin目标最低温度
	float com_R4;				//Taver目标平均温度
	float com_R5;				//Sv 固件版本
	float com_R6;				//Hv 硬件版本

	//--------------以上只读
	float com_R7;
	float com_R8;
	float com_R9;
	//--------------------R7-R9 未定义
	
	uint16_t com_R10;				//Emissivity发射率
	uint16_t com_R11;				//baud rate 波特率
	uint16_t com_R12;				//output mode 输出模式
	uint16_t com_R13;				//Threshold 阈值
	uint16_t com_R14;				//IR Refresh Rate 传感器刷新率
	
	//R10-R14 读写
	
}COM_REG;



extern float Ta;
extern float emissivity;


uint16_t TempToColor(float val);
void update_com_reg(float ta);


#endif
