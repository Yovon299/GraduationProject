实验器材:
	探索者STM32F4开发板
	
实验目的:
	本实验为新建工程实验，仅供大家新建工程时参考。
	新建工程详细步骤，请看《STM32F4开发指南-库函数版本》第3.3节。
	
GND ----->GND
+5 V----->+5V
AD_SPI_SCK_PIN /RD ----->GPIO_Pin_11 GPIOC
AD_SPI_MISO_PIN/DB7 ----->GPIO_Pin_9 GPIOC 
AD_CS_PIN /CS ----->GPIO_Pin_12 GPIOC
AD_RESET_PIN /RESET ----->GPIO_Pin_10  GPIOC
AD_CONVST_PIN /CONVSTA/B ----->GPIO_Pin_7 GPIOC
AD_RANGE_PIN/RANGE ----->GPIO_Pin_8 GPIOC
AD_OS0_PIN /OS0----->GPIO_Pin_4  GPIOC
AD_OS1_PIN  /OS1 ----->GPIO_Pin_5 GPIOC
AD_OS2_PIN /OS2 ----->GPIO_Pin_6 GPIOC
VIO ----->3V3
DB15----->GND

V1输入
VIO ----->3V3


OLED_SCL----->PB6
OLED_SDA----->PB7
GND ----->GND
+5 V----->+5V

BEEP ——> B3

HMC1052——>RST PWM PA6
