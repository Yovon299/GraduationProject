/**
 * @copyright (C) 2017 Melexis N.V.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */
#ifndef _MLX90640_I2C_Driver_H_
#define _MLX90640_I2C_Driver_H_

#include "stm32f4xx.h"
#include "stdint.h"
#include <stdint.h>

  

//IO方向设置
#define SDA_IN()  {GPIOC->MODER&=~(3<<(9*2));GPIOC->MODER|=0<<9*2;}	//PB9输入模式
#define SDA_OUT() {GPIOC->MODER&=~(3<<(9*2));GPIOC->MODER|=1<<9*2;} //PB9输出模式
//IO操作函数	 
#define IIC_SCL    PAout(8) //SCL
#define IIC_SDA    PCout(9) //SDA	 
#define READ_SDA   PCin(9)  //输入SDA 



//IO操作函数	
/*********************************** IIC_SCL ******************************/
#define IIC_SCL_PIN               GPIO_Pin_8
#define IIC_SCL_PORT              GPIOA
#define IIC_SCL_LOW()             IIC_SCL=0;
#define IIC_SCL_HIGH()            IIC_SCL=1;
/*********************************** IIC_SDA ******************************/
#define IIC_SDA_PIN               GPIO_Pin_9
#define IIC_SDA_PORT              GPIOC
#define IIC_SDA_LOW()             IIC_SDA=0;
#define IIC_SDA_HIGH()            IIC_SDA=1;

#define IIC_SDA_READ()            READ_SDA


void MLX90640_I2CInit(void);
int  MLX90640_I2CRead(uint8_t slaveAddr,uint16_t startAddress, uint16_t nMemAddressRead, uint16_t *data);
int  MLX90640_I2CWrite(uint8_t slaveAddr,uint16_t writeAddress, uint16_t data);
void MLX90640_I2CFreqSet(int freq);

#endif
