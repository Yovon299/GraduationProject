#include "adc.h"
#include "delay.h"		 
//////////////////////////////////////////////////////////////////////////////////	 
//STM32F407VET6开发板
//ADC 驱动代码	   								  
////////////////////////////////////////////////////////////////////////////////// 	


//初始化ADC
void Adc_Init(void)
{    
    GPIO_InitTypeDef  GPIO_InitStructure;
    ADC_CommonInitTypeDef ADC_CommonInitStructure;
    ADC_InitTypeDef       ADC_InitStructure;
    
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC | RCC_AHB1Periph_GPIOA, ENABLE);//使能GPIOC和GPIOA时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE); //使能ADC1时钟

    //初始化ADC1通道5 IO口（PC4）
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_1; // PC4和PC1
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;           //模拟输入
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;      //不带上下拉
    GPIO_Init(GPIOC, &GPIO_InitStructure);                //初始化GPIOC

    //初始化ADC1通道1 IO口（PA1）
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;             // PA1
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;          //模拟输入
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;      //不带上下拉
    GPIO_Init(GPIOA, &GPIO_InitStructure);                //初始化GPIOA

    RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1, ENABLE);  // ADC1复位
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1, DISABLE); //复位结束

    ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;               //独立模式
    ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles; //两个采样阶段之间的延迟5个时钟
    ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled; // DMA失能
    ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div4; //预分频4分频。ADCCLK=PCLK2/4=84/4=21Mhz,ADC时钟最好不要超过36Mhz
    ADC_CommonInit(&ADC_CommonInitStructure); //初始化

    ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b; // 12位模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;         //非扫描模式
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;    //关闭连续转换
    ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None; //禁止触发检测，使用软件触发
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right; //右对齐
    ADC_InitStructure.ADC_NbrOfConversion = 1; //1个转换在规则序列中
    ADC_Init(ADC1, &ADC_InitStructure);        // ADC初始化

    ADC_Cmd(ADC1, ENABLE); //开启AD转换器
}

//获取PC4 ADC值
u16 Get_Adc_PC4(u8 ch)
{
    ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_480Cycles); // ADC1,ADC通道,采样时间为480周期
    ADC_SoftwareStartConv(ADC1);                                     //使能指定的ADC1的软件转换启动功能
    while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC));                //等待转换结束
    return ADC_GetConversionValue(ADC1);                           //返回最近一次ADC1规则组的转换结果
}

//获取PA1 ADC值（电压衰减2:1）
float Get_Adc_PA1(u8 ch)
{
    ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_480Cycles); // ADC1,ADC通道,采样时间为480周期
    ADC_SoftwareStartConv(ADC1);                                     //使能指定的ADC1的软件转换启动功能
    while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC));                //等待转换结束
    u16 raw_value = ADC_GetConversionValue(ADC1);                 //获取原始ADC值
    //确保结果不超过12位ADC最大值（4095）
    if(raw_value > 4095) raw_value = 4095;
    
    //电压衰减2:1处理（输入电压经过分压，ADC值需要乘以2得到实际电压对应的值）
    float adjusted_value = raw_value*3.3/4096 * 2;                          //2倍补偿
    

    return adjusted_value;                                        //返回补偿后的值
}

//获得ADC值
//ch: @ref ADC_channels 
//通道值 0~16取值范围为：ADC_Channel_0~ADC_Channel_16
//返回值:转换结果
u16 Get_Adc(u8 ch)   
{
	  	//设置指定ADC的规则组通道，一个序列，采样时间
	ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_480Cycles );	//ADC1,ADC通道,480个周期,提高采样时间可以提高精确度			    
  
	ADC_SoftwareStartConv(ADC1);		//使能指定的ADC1的软件转换启动功能	
	 
	while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));//等待转换结束

	return ADC_GetConversionValue(ADC1);	//返回最近一次ADC1规则组的转换结果
}
//获取通道ch的转换值，取times次,然后平均 
//ch:通道编号
//times:获取次数
//返回值:通道ch的times次转换结果平均值
u16 Get_Adc_Average(u8 ch,u8 times)
{
	u32 temp_val=0;
	u8 t;
	for(t=0;t<times;t++)
	{
		temp_val+=Get_Adc(ch);
		delay_ms(5);
	}
	return temp_val/times;
} 

//获取通道ch对应的DAC的值
//返回值:通道ch对应的DAC的值

double Get_DAC(u8 ch,u8 times)
{
	u16 adc=0;
	double adc1 = 0;
	adc=Get_Adc_Average(ch,times);//获取通道1的转换值，20次取平均/ PA1 通道1
	adc1=(double)adc*(3.3/4096);			         //得到DAC电压值
	return adc1;
}

//获取通道ch的紫外线等级
//num:通道ch对应的DAC的值
//返回值:通道ch的times次转换结果平均值

u8 Get_UV_Grade(double num)
{
	u8 grade1=0;
	if(num <= 0.05) grade1 = 0; //50mV
	else if(num <= 0.227) grade1 = 1;
	else if(num <= 0.318) grade1 = 2;
	else if(num <= 0.408) grade1 = 3;
	else if(num <= 0.503) grade1 = 4;
	else if(num <= 0.606) grade1 = 5;
	else if(num <= 0.696) grade1 = 6;
	else if(num <= 0.795) grade1 = 7;
	else if(num <= 0.881) grade1 = 8;
	else if(num <= 0.976) grade1 = 9;
	else if(num <= 1.079) grade1 = 10;
	else if(num <= 1.170) grade1 = 11;
	else grade1 = 12;
	return grade1;
}








