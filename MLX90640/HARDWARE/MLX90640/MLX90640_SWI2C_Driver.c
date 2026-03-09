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
 /**
 * As the timings depend heavily on the MCU in use, it is recommended
 * to make sure that the proper timings are achieved. For that purpose
 * an oscilloscope might be needed to strobe the SCL and SDA signals.
 * The Wait(int) function could be modified in order to better 
 * trim the frequency. For coarse setting of the frequency or 
 * dynamic frequency change using the default function implementation, 
 * ‘freqCnt’ argument should be changed – lower value results in 
 * higher frequency.
 */
 

//头文件
//#include "stm32f10x.h"
//#include "GPIOLIKE51.h"
#include "stdint.h"
//#include "stdio.h"

//#include "stm32f10x_rcc.h"
//#include "stm32f10x_i2c.h"
//#include "stm32f10x_usart.h"
//#include "stm32f10x_tim.h"
#include "stm32f4xx.h"

#include "myiic.h"
#include "MLX90640_I2C_Driver.h"
#include <MLX90640_API.h>


char i2cData[1664] = {0};
//#define Wait(freqCnt) freqCnt++

int  I2CSendByte(int8_t);
void I2CReadBytes(int, char *);
void I2CStart(void);
void I2CStop(void);
void I2CRepeatedStart(void);
void I2CSendACK(void);
void I2CSendNack(void);
int  I2CReceiveAck(void);
void Wait(int);

//int freqCnt = 1;
#define freqCnt 1

void MLX90640_I2CInit()
{   
  GPIO_InitTypeDef  GPIO_InitStructure;

  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);//使能GPIOB时钟
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);//使能GPIOB时钟
  //GPIOA8,C9初始化设置
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 ;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;//普通输出模式
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;//上拉
  GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化
	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 ;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;//普通输出模式
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;//上拉
  GPIO_Init(GPIOC, &GPIO_InitStructure);//初始化

	IIC_SCL_HIGH();
	IIC_SDA_HIGH();
}
    
int MLX90640_I2CRead(uint8_t slaveAddr, uint16_t startAddress,uint16_t nMemAddressRead, uint16_t *data)
{
    uint8_t sa;
    int ack = 0;
    int cnt = 0;
    int i = 0;
    char cmd[2] = {0,0};
    
    uint16_t *p;
    
    p = data;
    sa = (slaveAddr << 1);
    cmd[0] = startAddress >> 8;
    cmd[1] = startAddress & 0x00FF;
    
    I2CStop();
    Wait(freqCnt);  
    I2CStart();
    Wait(freqCnt);
    
    ack = I2CSendByte(sa)!=0;
    if(ack != 0)
    {
        return -1;
    } 
    
    ack = I2CSendByte(cmd[0])!=0;   
    if(ack != 0)
    {
        return -1;
    }
    
    ack = I2CSendByte(cmd[1])!=0;    
    if(ack != 0)
    {
        return -1;
    }  
    
    I2CRepeatedStart();
       
    sa = sa | 0x01;
    
    ack = I2CSendByte(sa);
    if(ack != 0)
    {
        return -1;
    } 
        
    I2CReadBytes((nMemAddressRead << 1), i2cData);
              
    I2CStop();   

    for(cnt=0; cnt < nMemAddressRead; cnt++)
    {
        i = cnt << 1;
        *p++ = (int)i2cData[i]*256 + (int)i2cData[i+1];
    } 
    return 0;
  
} 

//void MLX90640_I2CFreqSet(int freq)
//{
//    freqCnt = freq>>1;
//}

int MLX90640_I2CWrite(uint8_t slaveAddr, uint16_t writeAddress, uint16_t data)
{
    uint8_t sa;
		int i = 0;
    int ack = 0;
    char cmd[4] = {0,0,0,0};
    static uint16_t dataCheck;

    sa = (slaveAddr << 1);
    cmd[0] = writeAddress >> 8;
    cmd[1] = writeAddress & 0x00FF;
    cmd[2] = data >> 8;
    cmd[3] = data & 0x00FF;

    I2CStop();
    Wait(freqCnt);
    I2CStart();
    ack = I2CSendByte(sa);
    if (ack != 0x00)
    {
        return 1; 
    }  
    
    for(i = 0; i<4; i++)
    {
        ack = I2CSendByte(cmd[i]);
    
        if (ack != 0x00)
        {
            return -1;
        }  
    }           
    I2CStop();   
    
    MLX90640_I2CRead(slaveAddr,writeAddress,1, &dataCheck);
    
    if ( dataCheck != data)
    {
        return -2;
    }    
    
    return 0;
}

int I2CSendByte(int8_t data)
{
   int ack = 1;
	int i = 0;
   int8_t byte = data; 
   SDA_OUT()
   for(i=0;i<8;i++)
   {
       Wait(freqCnt);
       
       if(byte & 0x80)
       {
           IIC_SDA_HIGH();
       }
       else
       {
           IIC_SDA_LOW();
       }
       Wait(freqCnt);
       IIC_SCL_HIGH();
       Wait(freqCnt);
       Wait(freqCnt);
       IIC_SCL_LOW();
       byte = byte<<1;        
   }    
   
   Wait(freqCnt);
   ack = I2CReceiveAck();
   
   return ack; 
}

void I2CReadBytes(int nBytes, char *dataP)
{
    char data;
		int i = 0, j = 0;
    for(j=0;j<nBytes;j++)
    {
        Wait(freqCnt);
        IIC_SDA_HIGH();  
				SDA_IN();
        
        data = 0;
        for(i=0;i<8;i++){
            Wait(freqCnt);
            IIC_SCL_HIGH();
            Wait(freqCnt);
            data = data<<1;
            if(IIC_SDA_READ()){
                data = data+1;  
            }
            Wait(freqCnt);
            IIC_SCL_LOW();
            Wait(freqCnt);
        }  
        
        if(j == (nBytes-1))
        {
            I2CSendNack();
        }
        else
        {                  
            I2CSendACK();
        }
            
        *(dataP+j) = data; 
    }    
    
}
        
void Wait(int t)
{
    int cnt;
//    for(int i = 0;i<freqCnt;i++)
//    {
//        cnt = cnt++; 
//    }    
	  while(t--)
    for(cnt=7;cnt>0;cnt--); 
} 

void I2CStart(void)
{
		SDA_OUT();
    IIC_SDA_HIGH();
    IIC_SCL_HIGH();
    Wait(freqCnt);
    Wait(freqCnt);
    IIC_SDA_LOW();
    Wait(freqCnt);
    IIC_SCL_LOW();
    Wait(freqCnt);    
    
}

void I2CStop(void)
{
		SDA_OUT();
    IIC_SCL_LOW();
    IIC_SDA_LOW();
    Wait(freqCnt);
    IIC_SCL_HIGH();
    Wait(freqCnt);
    IIC_SDA_HIGH();
    Wait(freqCnt);
} 
 
void I2CRepeatedStart(void)
{
    SDA_OUT();
		IIC_SCL_LOW();
    Wait(freqCnt);
    IIC_SDA_HIGH();
    Wait(freqCnt);
    IIC_SCL_HIGH();
    Wait(freqCnt);
    IIC_SDA_LOW();
    Wait(freqCnt);
    IIC_SCL_LOW();
           
}

void I2CSendACK(void)
{
    SDA_OUT();
		IIC_SDA_LOW();
    Wait(freqCnt);
    IIC_SCL_HIGH();
    Wait(freqCnt);
    Wait(freqCnt);
    IIC_SCL_LOW();
    Wait(freqCnt);
    IIC_SDA_HIGH();
    
}

void I2CSendNack(void)
{
    SDA_OUT();
		IIC_SDA_HIGH();
    Wait(freqCnt);
    IIC_SCL_HIGH();
    Wait(freqCnt);
    Wait(freqCnt);
    IIC_SCL_LOW();
    Wait(freqCnt);
    IIC_SDA_HIGH();
    
}

int I2CReceiveAck(void)
{
    int ack;
    
    //IIC_SDA_HIGH();
		SDA_IN();
    Wait(freqCnt);
    IIC_SCL_HIGH();
    Wait(freqCnt);
    if(IIC_SDA_READ() == 0)
    {
        ack = 0;
    }
    else
    {
        ack = 1;
    }
    Wait(freqCnt);        
    IIC_SCL_LOW();
    IIC_SDA_LOW();
    
    return ack;    
}  

     