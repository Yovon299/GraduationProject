#include "delay.h"
#include "Lcd_Driver.h"
#include "GUI.h"
#include "Picture.h"


unsigned char Num[10]={0,1,2,3,4,5,6,7,8,9};


void Redraw_Mainmenu(void)
{

	Lcd_Clear(GRAY0);
	
	Gui_DrawFont_GBK16(16,0,BLUE,GRAY0,(uint8_t *)"液晶电子技术");
	Gui_DrawFont_GBK16(16,20,RED,GRAY0,(uint8_t *)"液晶测试程序");

	DisplayButtonUp(15,38,113,58); //x1,y1,x2,y2
	Gui_DrawFont_GBK16(16,40,YELLOW,GRAY0,(uint8_t *)"颜色填充测试");

	DisplayButtonUp(15,68,113,88); //x1,y1,x2,y2
	Gui_DrawFont_GBK16(16,70,BLUE,GRAY0,(uint8_t *)"文字显示测试");

	DisplayButtonUp(15,98,113,118); //x1,y1,x2,y2
	Gui_DrawFont_GBK16(16,100,RED,GRAY0,(uint8_t *)"图片显示测试");
	delay_ms(1500);
}

void Num_Test(void)
{
	u8 i=0;
	Lcd_Clear(GRAY0);
	Gui_DrawFont_GBK16(16,20,RED,GRAY0,(uint8_t *)"Num Test");
	delay_ms(1000);
	Lcd_Clear(GRAY0);

	for(i=0;i<10;i++)
	{
	Gui_DrawFont_Num32((i%3)*40,32*(i/3)+5,RED,GRAY0,Num[i+1]);
	delay_ms(200);
	}
	
}

void Font_Test(void)
{
	Lcd_Clear(GRAY0);
	Gui_DrawFont_GBK16(16 - 2,10,BLUE,GRAY0,(uint8_t *)"STM32F407VET6");

//	delay_ms(1000);
//	Lcd_Clear(GRAY0);
	Gui_DrawFont_GBK16(16,30,BLUE,GRAY0,(uint8_t *)"核心开发板");
	Gui_DrawFont_GBK16(16,50,BLUE,GRAY0,(uint8_t *)"陕西科技大学");
	Gui_DrawFont_GBK16(16,70,RED,GRAY0,(uint8_t *) "By 杨胜爽");
	Gui_DrawFont_GBK16(4,100,RED,GRAY0,(uint8_t *)"Tel:18278886542");
	Gui_DrawFont_GBK16(4,130,RED,GRAY0, (uint8_t *)"QQ:3422507719");	
	delay_ms(1800);	
}

void Color_Test(void)
{
	u8 i=1;
	Lcd_Clear(GRAY0);
	
	Gui_DrawFont_GBK16(20,10,BLUE,GRAY0,(uint8_t *)"Color Test");
	delay_ms(200);

	while(i--)
	{
		Lcd_Clear(WHITE);
		delay_ms(500);
		Lcd_Clear(BLACK);
		delay_ms(500);
		Lcd_Clear(RED);
		delay_ms(500);
	  	Lcd_Clear(GREEN);
		delay_ms(500);
	  	Lcd_Clear(BLUE);
		delay_ms(500);
	}		
}

//取模方式 水平扫描 从左到右 低位在前
void showimage(const unsigned char *p) //显示40*40 QQ图片
{
  	int i,j,k; 
	unsigned char picH,picL;
	Lcd_Clear(WHITE); //清屏  
	
	for(k=0;k<4;k++)
	{
	   	for(j=0;j<3;j++)
		{	
			Lcd_SetRegion(40*j+2,40*k,40*j+39,40*k+39);		//坐标设置
		    for(i=0;i<40*40;i++)
			 {	
			 	picL=*(p+i*2);	//数据低位在前
				picH=*(p+i*2+1);				
				LCD_WriteData_16Bit(picH<<8|picL);  						
			 }	
		 }
	}		
}


void lcd_test()
{
	Lcd_Init();
	LCD_LED_SET;//通过IO控制背光亮				
//	Redraw_Mainmenu();//绘制主菜单(部分内容由于分辨率超出物理值可能无法显示)
//	Color_Test();//简单纯色填充测试
//	Num_Test();//数码管字体测试
	Font_Test();//中英文显示测试	
	showimage(qq_gImage);//图片显示示例
	delay_ms(1000);
//	LCD_LED_CLR;//IO控制背光灭	
	
	Lcd_Clear(WHITE);

}








