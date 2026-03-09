#ifndef __IIC_H
#define __IIC_H

#include "stm32f4xx.h"                   // Device header

void IIC1_Config(void);   /*初始化硬件IIC1*/
void IIC2_Config(void);   /*初始化硬件IIC2*/
void IIC3_Config(void);   /*初始化硬件IIC3*/
/*
* 函数名称： IIC_WriteByte
* 功能描述： 向指定从机的指定地址写1字节数据
* 传入参数： I2Cx: 要使用的IIC号
*            SlaveAddr ：从机地址 
*            WriteAddr ：内存单元地址
*            pBuffer  ：写入的字节数据
*/
void IIC_WriteByte(I2C_TypeDef* I2Cx,uint16_t SlaveAddr,uint8_t WriteAddr, uint8_t pBuffer);
/*
* 函数名称： IIC_ReadByte
* 功能描述： 从指定从机的指定地址读1字节数据
* 传入参数： I2Cx:要使用的IIC号
*            SlaveAddr：从机地址 
*            ReadAddr ：内存单元地址
* 返回值 ： data：从指定地址读取到的8bit数据
*/
uint8_t IIC_ReadByte(I2C_TypeDef* I2Cx,uint16_t SlaveAddr,uint8_t ReadAddr);
/*
* 函数名称： IIC_ReadTwoByte
* 功能描述： 从指定从机的指定地址读2字节数据
* 传入参数：  I2Cx:要使用的IIC号
*            SlaveAddr：从机地址 
*            ReadAddr ：内存单元地址
*/
short IIC_ReadTwoByte(I2C_TypeDef* I2Cx,uint16_t SlaveAddr,uint8_t ReadAddr);
#endif
