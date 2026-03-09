/*
*********************************************************************************************************
*	                                  
*	模块名称 : AD7606驱动模块 
*	文件名称 : bsp_ad7606.h
*	版    本 : V1.3
*	说    明 : 头文件
*********************************************************************************************************
*/
/**********************************************************************************************************



////2022/6/28 实测串行单端口跑130k，多端口90k左右//////



*/
#include "stdint.h"
#include "sys.h"

#ifndef __BSP_AD7606_H
#define __BSP_AD7606_H

/* 开关全局中断的宏 */
#define ENABLE_INT()	__set_PRIMASK(0)	/* 使能全局中断 */
#define DISABLE_INT()	__set_PRIMASK(1)	/* 禁止全局中断 */

/* 每个样本2字节，采集通道 */
#define CH_NUM			1				/* 采集2通道 */
#define FIFO_SIZE		1*1024		/* 大小不要超过48K (CPU内部RAM 只有64K) */

/* 定义AD7606的SPI GPIO */

#define AD_SPI_SCK_PIN                   GPIO_Pin_11
#define AD_SPI_SCK_GPIO_PORT             GPIOC
#define AD_SPI_SCK_GPIO_CLK              RCC_AHB1Periph_GPIOC

#define AD_SPI_MISO_PIN                  GPIO_Pin_9
#define AD_SPI_MISO_GPIO_PORT            GPIOC 
#define AD_SPI_MISO_GPIO_CLK             RCC_AHB1Periph_GPIOC

#define AD_CS_PIN                        GPIO_Pin_12
#define AD_CS_GPIO_PORT                  GPIOC
#define AD_CS_GPIO_CLK                   RCC_AHB1Periph_GPIOC

/*　定义AD7606其它的GPIO */
#define AD_RESET_PIN                     GPIO_Pin_10
#define AD_RESET_GPIO_PORT               GPIOC
#define AD_RESET_GPIO_CLK                RCC_AHB1Periph_GPIOC

#define AD_CONVST_PIN                    GPIO_Pin_7
#define AD_CONVST_GPIO_PORT              GPIOC		
#define AD_CONVST_GPIO_CLK               RCC_AHB1Periph_GPIOC

#define AD_RANGE_PIN                     GPIO_Pin_8
#define AD_RANGE_GPIO_PORT               GPIOC		
#define AD_RANGE_GPIO_CLK                RCC_AHB1Periph_GPIOC

#define AD_OS0_PIN                     GPIO_Pin_4
#define AD_OS0_GPIO_PORT               GPIOC		
#define AD_OS0_GPIO_CLK                RCC_AHB1Periph_GPIOC

#define AD_OS1_PIN                     GPIO_Pin_5
#define AD_OS1_GPIO_PORT               GPIOC		
#define AD_OS1_GPIO_CLK                RCC_AHB1Periph_GPIOC

#define AD_OS2_PIN                     GPIO_Pin_6
#define AD_OS2_GPIO_PORT               GPIOC		
#define AD_OS2_GPIO_CLK                RCC_AHB1Periph_GPIOC

#define AD_CS_LOW()     				PCout(12)=0;
#define AD_CS_HIGH()     				PCout(12)=1;

#define AD_RESET_LOW()					PCout(10)=0;
#define AD_RESET_HIGH()					PCout(10)=1;
	
#define AD_CONVST_LOW()					PCout(7)=0;
#define AD_CONVST_HIGH()				PCout(7)=1;

#define AD_RANGE_5V()						PCout(8)=0;
#define AD_RANGE_10V()					PCout(8)=1;

#define AD_OS0_0()							PCout(4)=0;
#define AD_OS0_1()							PCout(4)=1;

#define AD_OS1_0()							PCout(5)=0;
#define AD_OS1_1()							PCout(5)=1;

#define AD_OS2_0()							PCout(6)=0;
#define AD_OS2_1()							PCout(6)=1;

#define AD_MISO_LOW()						PCout(9)=0;
#define AD_MISO_HIGH()					PCout(9)=1;

#define AD_SCK_LOW()						PCout(11)=0;
#define AD_CSK_HIGH()						PCout(11)=1;

#define AD_MISO_IN							PCin(9)

/* AD数据采集缓冲区 */
typedef struct
{
	uint16_t usRead;
	uint16_t usWrite;
	uint16_t usCount;
	uint16_t usBuf[FIFO_SIZE];
}FIFO_T;

/* 供外部调用的函数声明 */
void ad7606_Reset(void);
void ad7606_SetOS(uint8_t _ucMode);
void bsp_SET_TIM2_FREQ(uint32_t _ulFreq);
void bsp_InitAD7606(void);
void ad7606_StartRecord(uint32_t _ulFreq);
void ad7606_StopRecord(void);
uint8_t GetAdcFormFifo(uint16_t *_usReadAdc);


extern FIFO_T  g_tAD;

#endif


