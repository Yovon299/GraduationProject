#include "system.h"
#include "timer.h"
#include "led.h"


//通用定时器1中断初始化
//arr：自动重装值。
//psc：时钟预分频数
//定时器溢出时间计算方法:Tout=((arr+1)*(psc+1))/Ft us.
//Ft=定时器工作频率,单位:Mhz
//这里使用的是定时器1!
void TIM1_Int_Init(u16 arr,u16 psc)
{
	// 步骤1：配置GPIO引脚
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_PinAFConfig(GPIOA, GPIO_PinSource8, GPIO_AF_TIM1);

	// 步骤2：使能定时器1的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);

	// 步骤3：配置定时器1
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_TimeBaseStructure.TIM_Prescaler = 0;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseStructure.TIM_Period = 1000; // 周期为1000
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);

	// 步骤4：配置定时器1通道
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 500; // 设置占空比为50%
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

	TIM_OC1Init(TIM1, &TIM_OCInitStructure);
	TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);

	TIM_CtrlPWMOutputs(TIM1, ENABLE);

	// 步骤5：使能定时器1
	TIM_Cmd(TIM1, DISABLE);
	
}



void TIM6_Init(u16 psc, u16 arr)
{

	NVIC_InitTypeDef NVIC_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6 , ENABLE);			//使能时钟
		
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;	//计数模式
	TIM_TimeBaseInitStruct.TIM_Period = arr - 1;					//自动重装载值，范围0~65535,
	TIM_TimeBaseInitStruct.TIM_Prescaler = psc - 1;					//分频系数，不为1时，定时器频率挂载总线的两倍（看时钟树得出），所以42000000/42000 
	TIM_TimeBaseInit(TIM6, &TIM_TimeBaseInitStruct);				//初始化


	TIM_ITConfig(TIM6,TIM_IT_Update,ENABLE); 						//允许定时器6更新中断
	NVIC_InitStructure.NVIC_IRQChannel = TIM6_DAC_IRQn;			
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2; // 抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;        // 响应优先级
	NVIC_EnableIRQ(TIM6_DAC_IRQn );									//使能TIM6中断
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	TIM_Cmd(TIM6, DISABLE);											//使能定时器6
}

void TIM7_Init(u16 psc, u16 arr)
{

	NVIC_InitTypeDef NVIC_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM7 , ENABLE);			//使能时钟
		
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;	//计数模式
	TIM_TimeBaseInitStruct.TIM_Period = arr - 1;					//自动重装载值，范围0~65535,
	TIM_TimeBaseInitStruct.TIM_Prescaler = psc - 1;					//分频系数，不为1时，定时器频率挂载总线的两倍（看时钟树得出），所以42000000/42000 
	TIM_TimeBaseInit(TIM7, &TIM_TimeBaseInitStruct);				//初始化


	TIM_ITConfig(TIM7,TIM_IT_Update,ENABLE); 						//允许定时器7更新中断
	NVIC_InitStructure.NVIC_IRQChannel = TIM7_IRQn;	
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; // 抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;        // 响应优先级	
	NVIC_EnableIRQ(TIM7_IRQn );									//使能TIM7中断
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	TIM_Cmd(TIM7, ENABLE);	
}
/********************************************************************************************
*函数名： TIM6_IRQHandler
*功 能： 定时器6中断服务函数
*参 数： 无
*返 回： 无
*备 注： 1.步骤：设置当发生中断溢出才进入事件，然后清除标志位。
********************************************************************************************/



void TIM6_DAC_IRQHandler(void)//曾经的错误：void TIM6_DAC_IRQn (void),TIM6_IRQHandler
{
	if(TIM_GetITStatus(TIM6,TIM_IT_Update)==SET) //溢出中断
	{
		TIM_ClearITPendingBit(TIM6,TIM_IT_Update); //清除中断标志位


	}
	
}


void TIM7_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM7,TIM_IT_Update)==SET) //溢出中断
	{	
		tim7_clk++;
		TIM_ClearITPendingBit(TIM7,TIM_IT_Update); //清除中断标志位
	}
	
}


uint32_t Get_Tick(void)
{
    return tim7_clk;
}


