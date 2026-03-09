#include "MLX90640.h"
#include "system.h"

uint16_t BSP_LCD_GetColor565(uint8_t red, uint8_t green, uint8_t blue){
	return ((red & 0xF8) << 8) | ((green & 0xFC) << 3) | ((blue) >> 3);
}
uint16_t TempToColor(float val)
{
		float asdf=(Warm_Toned*255/Presume_TempMax)*val+(1-Warm_Toned)*255;
		uint8_t colorR,colorG,colorB;
		//float asdf=val*3.2f+127;//0~35->0~255
		//float asdf=val*3.875f+100;//0~35->0~255
		if( (asdf>=0) && (asdf<=63) ){
		colorR=(unsigned char)0;
		colorG=(unsigned char)0;
		colorB=(unsigned char)round(asdf/64*255);
	}else if( (asdf>=64) && (asdf<=127) ){
		colorR=(unsigned char)0;
		colorG=(unsigned char)round((asdf-64)/64*255);
		colorB=(unsigned char)round((127-asdf)/64*255);
	}else if( (asdf>=128) && (asdf<=191) ){
		colorR=(unsigned char)round((asdf-128)/64*255);
		colorG=(unsigned char)255;
		colorB=(unsigned char)0;
	}else if( (asdf>=192) && (asdf<=255) ){
		colorR=(unsigned char)255;
		colorG=(unsigned char)round((255-asdf)/64*255);
		colorB=(unsigned char)0;
	}
  return BSP_LCD_GetColor565(colorR, colorG, colorB);
}



COM_REG com_reg;					//声明寄存器

/*************************************************
更新寄存器的值

**************************************************/
void update_com_reg(float ta)
{
	float min=300,max=0;
	float aver=0;
	
	
	//获取中心点的值
		com_reg.com_R0= mlx90640To[383]*100;
	//获取传感器自身温度值
	com_reg.com_R1 = ta;
	for(uint16_t i=0;i<768;i++)
	{
		if(min>mlx90640To[i])
		{
			min=mlx90640To[i];
		}
		if(max<mlx90640To[i])
		{
			max=mlx90640To[i];
		}
		aver=aver+mlx90640To[i];
		
	}
	
	com_reg.com_R2 =max;
	com_reg.com_R3 =min;
	com_reg.com_R4 =aver/768;	
	temperature.min=com_reg.com_R3;
	temperature.max=com_reg.com_R2;
	temperature.aver=com_reg.com_R4;
}
