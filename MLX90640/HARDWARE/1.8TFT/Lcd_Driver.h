//////////////////////////////////////////////////////////////////////////////////	 
//  功能描述   : 1.8寸LCD 4接口演示例程(STM32系列)
/******************************************************************************
//本程序适用与STM32F407VET6
//              GND   电源地
//              VCC   接5V或3.3v电源
//              SCL   接PB10（SCL）
//              SDA   接PB12（SDA）
//              RES   接PB14
//              DC    接PB13
//              CS    接PB11 
//							BL		接PB9
*******************************************************************************/

#ifndef __LCD_DRIVER_H
#define __LCD_DRIVER_H
#include "usart.h"	


#include "stm32f4xx.h"

/*****************************************************************************
 ** 颜色定义， 移植时不用修改
****************************************************************************/
#define BLACK              0x0000
#define BRED               0XF81F
#define GRED               0XFFE0
#define GBLUE              0X07FF
#define MAGENTA            0xF81F
#define CYAN               0x7FFF
#define YELLOW             0xFFE0
#define BROWN              0XBC40    // 棕色
#define BRRED              0XFC07    // 棕红色
#define GRAY               0X8430    // 灰色
#define DARKBLUE           0X01CF    // 深蓝色
#define LIGHTBLUE          0X7D7C    // 浅蓝色  
#define GRAYBLUE           0X5458    // 灰蓝色 
#define LIGHTGREEN         0X841F    // 浅绿色
#define LIGHTGRAY          0XEF5B    // 浅灰色(PANNEL)
#define LGRAY              0XC618    // 浅灰色(PANNEL),窗体背景色
#define LGRAYBLUE          0XA651    // 浅灰蓝色(中间层颜色)
#define LBBLUE             0X2B12    // 浅棕蓝色(选择条目的反色)

#define RED  	0xf800
#define GREEN	0x07e0
#define BLUE 	0x001f
#define WHITE	0xffff
#define BLACK	0x0000
#define YELLOW  0xFFE0
#define GRAY0   0xEF7D   	//灰色0 3165 00110 001011 00101
#define GRAY1   0x8410      	//灰色1      00000 000000 00000
#define GRAY2   0x4208      	//灰色2  1111111111011111


//#define LCD_CTRLA   	  	GPIOA		//定义TFT数据端口
#define LCD_CTRLB   	  	GPIOB		//定义TFT数据端口



#define LCD_SCL        	GPIO_Pin_10	//PB10--->>TFT --SCL/SCK
#define LCD_SDA        	GPIO_Pin_12	//PB12 MOSI--->>TFT --SDA/DIN
#define LCD_CS        	GPIO_Pin_11  //MCU_PB11--->>TFT --CS/CE

#define LCD_LED        	GPIO_Pin_9  //MCU_PB9--->>TFT --BL
#define LCD_RS         	GPIO_Pin_13	//PB13--->>TFT --RS/DC
#define LCD_RST     	GPIO_Pin_14	//PB14--->>TFT --RST

//#define LCD_CS_SET(x) LCD_CTRL->ODR=(LCD_CTRL->ODR&~LCD_CS)|(x ? LCD_CS:0)

//液晶控制口置1操作语句宏定义
#define	LCD_SCL_SET  	LCD_CTRLB->BSRRL=LCD_SCL    
#define	LCD_SDA_SET  	LCD_CTRLB->BSRRL=LCD_SDA   
#define	LCD_CS_SET  	LCD_CTRLB->BSRRL=LCD_CS  

    
#define	LCD_LED_SET  	LCD_CTRLB->BSRRL=LCD_LED   
#define	LCD_RS_SET  	LCD_CTRLB->BSRRL=LCD_RS 
#define	LCD_RST_SET  	LCD_CTRLB->BSRRL=LCD_RST 
//液晶控制口置0操作语句宏定义
#define	LCD_SCL_CLR  	LCD_CTRLB->BSRRH=LCD_SCL  
#define	LCD_SDA_CLR  	LCD_CTRLB->BSRRH=LCD_SDA 
#define	LCD_CS_CLR  	LCD_CTRLB->BSRRH=LCD_CS 
    
#define	LCD_LED_CLR  	LCD_CTRLB->BSRRH=LCD_LED 
#define	LCD_RST_CLR  	LCD_CTRLB->BSRRH=LCD_RST
#define	LCD_RS_CLR  	LCD_CTRLB->BSRRH=LCD_RS 

#define LCD_DATAOUT(x) LCD_DATA->ODR=x; //数据输出
#define LCD_DATAIN     LCD_DATA->IDR;   //数据输入


//屏幕像素
#define X_MAX_PIXEL	        128
#define Y_MAX_PIXEL	        160

// 显示方向
#define LCD_DIR             4                 // 显示的方向，可选参数：1、2、3、4    1、2竖屏


// 修改原始函数，当bc=TRANSPARENT时跳过背景绘制
#define TRANSPARENT 0xFFFF  // 定义一个透明颜色值


#define LCD_WR_DATA(data){\
LCD_RS_SET;\
LCD_CS_CLR;\
LCD_DATAOUT(data);\
LCD_WR_CLR;\
LCD_WR_SET;\
LCD_CS_SET;\
} 

// 基础显示
void LCD_GPIO_Init(void);
void Lcd_WriteIndex(uint8_t Index);
void Lcd_WriteData(uint8_t Data);
void Lcd_WriteReg(uint8_t Index,uint8_t Data);
uint16_t Lcd_ReadReg(uint8_t LCD_Reg);
void Lcd_Reset(void);
void Lcd_Init(void);
void Lcd_Clear(uint16_t Color);
void Lcd_Clear_Part(u16 x,u16 y, u16 width,u16 height,u16 Color);
void Lcd_SetXY(uint16_t x,uint16_t y);
void Gui_DrawPoint(uint16_t x,uint16_t y,uint16_t Data);
unsigned int Lcd_ReadPoint(uint16_t x,uint16_t y);
void Lcd_SetRegion(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end);
void LCD_WriteData_16Bit(uint16_t Data);

// 常用显示
u16 LCD_BGR2RGB(u16 c);
void LCD_Rect_Fill(u16 xsta,u16 ysta,u16 width,u16 height,u16 color);//填充矩形
void Gui_Circle(u16 X,u16 Y,u16 R,u16 fc); 
void Gui_DrawLine(u16 x0, u16 y0,u16 x1, u16 y1,u16 Color);  
void Gui_box(u16 x, u16 y, u16 w, u16 h,u16 bc);
void Gui_box2(u16 x,u16 y,u16 w,u16 h, u8 mode);
void DisplayButtonDown(u16 x1,u16 y1,u16 x2,u16 y2);
void DisplayButtonUp(u16 x1,u16 y1,u16 x2,u16 y2);
void Gui_Draw_String_GBK16(u16 x, u16 y, u16 fc, u16 bc, u8 *s);
void Gui_Draw_String_GBK16_NO_BACK(u16 x, u16 y, u16 fc, u16 bc, u8 *s);
void Gui_Draw_Num_GBK16(u16 x, u16 y, u16 fc, u16 bc, u32 num);
void Gui_Draw_XNum_GBK16(u16 x, u16 y, u16 fc, u16 bc, u32 num,u8 space);
void Gui_Draw_Double_XNum_GBK16(u16 x, u16 y, u16 fc, u16 bc, double num,u8 space,double decimal);
void Gui_Draw_Double_XNum_Uint_GBK16(u16 x, u16 y, u16 fc, u16 bc, double num,u8 space,double decimal,u8 *uint);//带单位版
void Gui_Draw_String_GBK24(u16 x, u16 y, u16 fc, u16 bc, u8 *s);
void Gui_Draw_Num_GBK24(u16 x, u16 y, u16 fc, u16 bc, u32 num );

void Gui_DrawFont_Num32(u16 x, u16 y, u16 fc, u16 bc, u16 num) ;

void Gui_DrawFont_XNum32(u16 x, u16 y, u16 fc, u16 bc, u32 num,u8 space);

#endif


