#include "key.h"
#include "delay.h" 
//////////////////////////////////////////////////////////////////////////////////	 

// STM32F407开发板
//按键输入驱动代码	   
							  
////////////////////////////////////////////////////////////////////////////////// 	 

//按键初始化函数
void KEY_Init(void)
{
	
	GPIO_InitTypeDef  GPIO_InitStructure;


	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);//使能GPIOE,时钟

	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;//WK_UP对应引脚PA0--对应K1按键
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;//普通输入模式
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100M
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP ;//上拉拉
  GPIO_Init(GPIOE, &GPIO_InitStructure);//初始化GPIOE3
 
} 

//按键处理函数
//返回按键值
//mode:0,不支持连续按;1,支持连续按;
//0，没有任何按键按下
//1，WKUP按下 对应K1按键

#define KEY1_PIN  GPIO_Pin_2
#define KEY2_PIN  GPIO_Pin_3
#define KEY1      PEin(2)  // KEY1引脚PE2
#define KEY2      PEin(3)  // KEY2引脚PE3

// 按键扫描函数
// 参数：mode - 0:不支持连按，1:支持连按
// 返回值：0-无按键，1-按键1按下，2-按键2按下
u8 KEY_Scan(u8 mode)
{	 
    static u8 key_up = 1;  // 按键松开标志
    
    if(mode) 
        key_up = 1;  // 支持连按时总是检测按键
    
    if(key_up && (KEY1 == 0 || KEY2 == 0))  // 有按键按下
    {
        delay_ms(10);  // 去抖动
        
        if(KEY1 == 0)  // 按键1按下
        {
            key_up = 0;
            return 1;
        }
        else if(KEY2 == 0)  // 按键2按下
        {
            key_up = 0;
            return 2;
        }
    }
    else if(KEY1 == 1 && KEY2 == 1)  // 没有按键按下
    {
        key_up = 1;
    }
    
    return 0;  // 无按键按下
}




















