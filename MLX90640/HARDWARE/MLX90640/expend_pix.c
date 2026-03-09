#include "expend_pix.h" 
//////////////////////////////////////////////////////////////////////////////////	 

/********************************************************************
 * C语言实现双线性插值
 *
 * 本程序实现了一个简单的双线性插值算法，用于计算二维图像中任意浮点坐标处的像素值。
 *
 * 实现步骤：
 * 1. 定义一个二维图像（灰度图像），存储为动态分配的二维数组。
 * 2. 编写函数 bilinear_interpolate()，根据目标浮点坐标和周围四个像素值计算插值结果。
 * 3. 在 main() 函数中构造示例图像，调用插值函数并输出结果。
 *
 * 编译方法： gcc -o bilinear bilinear.c -lm
 * 运行方法： ./bilinear
 ********************************************************************/
 
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
 
//双线性插值函数
void bilinearInterpolation(float* originalImage, int width, int height, float* enlargedImage, int newWidth, int newHeight)
{	
	float x_ratio=(float)(width-1)/newWidth;
	float y_ratio=(float)(height-1)/newHeight;
for (int i=0;i< newHeight;i++)
	{for(int j=0;j< newWidth;j++)
		{
			int x=(int)(x_ratio *j);
			int y=(int)(y_ratio *i);
			float x_diff=(x_ratio *j)-x;
			float y_diff=(y_ratio *i)-y;
			int index = y * width + x;
//对四个相邻像素点进行插值计算
	float interpolatedpixel= originalImage[index]*(1-x_diff)*(1-y_diff)+
							originalImage[index+1]*x_diff*(1-y_diff)+
							originalImage[index+width]*(1-x_diff)*y_diff +
							originalImage[index+width +1]*x_diff * y_diff;
	enlargedImage[i*newWidth +j]= interpolatedpixel;
		}
	}
}





