#include "system.h"

// 图像参数
#define expand_w 160
#define expand_h 130
#define expand_size 20480

// 颜色查找表大小
#define COLOR_TABLE_SIZE 256

// 优化：使用行缓冲而不是完整缓冲区
#define DISPLAY_WIDTH 160
#define DISPLAY_HEIGHT 130
u16 line_buffer[DISPLAY_WIDTH];  // 行缓冲区，只保存一行数据

#define VBAT 3.7f
#define MIN_DISPLAY_RANGE 10.0f   // 最小显示范围
#define MAX_DISPLAY_RANGE 20.0f   // 最大显示范围

// 温度范围结构体
typedef struct {
    float display_min;     // 显示用的最小温度
    float display_max;     // 显示用的最大温度
    float display_range;   // 显示用的温度范围
} temp_range_t;

// 全局变量
float Ta;
float emissivity = 0.95f;  
paramsMLX90640 mlx90640;
uint16_t eeMLX90640[832]; 
float mlx90640To[768];
float expand_mlx90640To[expand_size];
uint16_t frame[834];
int status;
_temperature_status temperature;
float temp;
u8 grade;

// 温度自适应相关变量
temp_range_t temp_range;
uint16_t color_table[COLOR_TABLE_SIZE];
uint8_t color_table_updated = 0;
uint8_t image_locked = 0;  // 图像锁定标志
uint8_t is_first_frame_after_unlock = 0;  // 解锁后第一帧标志

// 函数声明
void update_display_range_standard(void);
void create_iron_red_color_table(void);
void create_rainbow_color_table(void);
uint16_t TempToColorAdaptive(float temp);
void display_thermal_image_optimized(void);
void display_temp_info_on_image(void);
void display_charging_screen(void);
void display_charging_screen_with_bar(void);


// 电池电压采集
float adc_value_bat = 3.8f;
#define ADC_ALPHA 0.2f  // 平滑系数 (0.0-1.0)，越小越平滑

float get_smoothed_adc_value(void)
{
    // 采集当前ADC值
    float current_adc = Get_Adc_PA1(ADC_Channel_1);
    
    // 指数平滑滤波
    static float filtered_adc = 3.8f;  // 初始值
    
    filtered_adc = filtered_adc * (1.0f - ADC_ALPHA) + current_adc * ADC_ALPHA;
    
    return filtered_adc;
}

// 颜色模式
typedef enum {
    COLOR_MODE_IRON_RED = 0,  // 铁红色（工业标准）
    COLOR_MODE_RAINBOW = 1,   // 彩虹色
    COLOR_MODE_GRAY = 2,      // 灰度
    COLOR_MODE_COUNT
} color_mode_t;

color_mode_t current_color_mode = COLOR_MODE_IRON_RED;

int main(void)
{
    uint16_t statusRegister;
    int status;
    float vdd;
    float Ta;
    float tr;
    
    // 初始化温度范围
    temp_range.display_min = 20.0f;
    temp_range.display_max = 40.0f;
    temp_range.display_range = 20.0f;
    
    // 初始化颜色表（默认铁红色）
    create_iron_red_color_table();
    
    // 初始化系统
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    delay_init(168);
    uart_init(115200);
    
    // 初始化MLX90640
    MLX90640_I2CInit();
    MLX90640_SetRefreshRate(MLX90640_ADDR, RefreshRate);
    MLX90640_SetChessMode(MLX90640_ADDR);    
    status = MLX90640_DumpEE(MLX90640_ADDR, eeMLX90640);
    status = MLX90640_ExtractParameters(eeMLX90640, &mlx90640);
    
    // 初始化LCD
    Lcd_Init();
    LCD_LED_SET;
    Lcd_Clear(BLACK);
    
    
    
    // 初始化TIM7定时器
    TIM7_Init(16799, 9);
    
    KEY_Init();
    Adc_Init();
		
		
    // 计时变量
    static uint32_t last_bat_time = 0;
    static uint32_t last_draw_time = 0;
    static uint32_t last_range_update_time = 0;
    
    // 显示模式标志
    uint8_t display_mode = 0;


    while(1)
    {
        u8 key = KEY_Scan(0);
        
        // 处理按键1
        if(key == 1)
        {
            // 按键1：切换颜色模式
            if(!image_locked)  // 只有未锁定时可以切换颜色
            {
                current_color_mode = (current_color_mode + 1) % COLOR_MODE_COUNT;
                color_table_updated = 1;
            }
        }
        // 处理按键2
        else if(key == 2)
        {
            // 按键2：锁定/解锁图像
            if(image_locked)
            {
                // 解锁
                image_locked = 0;
                is_first_frame_after_unlock = 1;  // 标记解锁后第一帧
            }
            else
            {
                // 锁定
                image_locked = 1;
                // 在锁定图像上显示温度信息
                display_temp_info_on_image();
            }
        }
        
        uint32_t current_time = Get_Tick();
        
        if(current_time - last_bat_time >= 1000)
        {
            last_bat_time = current_time;
//            adc_value_bat = Get_Adc_PA1(ADC_Channel_1);
					 adc_value_bat = get_smoothed_adc_value();
        }
        
        if(adc_value_bat > VBAT)
        {
            if(display_mode == 1)
            {
//                Lcd_Clear(BLACK);
                display_mode = 0;
            }
            
            // 如果图像被锁定，不更新显示
            if(image_locked)
            {
                delay_ms(10);
                continue;
            }
            
            MLX90640_I2CRead(MLX90640_ADDR, 0x8000, 1, &statusRegister);
            if(statusRegister & 0x0008)
            {
                status = MLX90640_GetFrameData(MLX90640_ADDR, frame);
                if(status < 0) { }
                else
                {
                    static u8 MLX90640_CNT = 0;
                    if(MLX90640_CNT < 2)
                    {
                        MLX90640_CNT++;
                        vdd = MLX90640_GetVdd(frame, &mlx90640);
                        Ta = MLX90640_GetTa(frame, &mlx90640);
                        tr = Ta - TA_SHIFT;
                        MLX90640_CalculateTo(frame, &mlx90640, emissivity, tr, mlx90640To);
                        MLX90640_BadPixelsCorrection(mlx90640.brokenPixels, mlx90640To, 1, &mlx90640);
                        MLX90640_BadPixelsCorrection(mlx90640.outlierPixels, mlx90640To, 1, &mlx90640);
                        update_com_reg(Ta);
                    }
                    else
                    {
                        MLX90640_CNT = 0;
                        
                        // 更新显示范围
                        if(current_time - last_range_update_time >= 200)
                        {
                            last_range_update_time = current_time;
                            update_display_range_standard();
                            
                            if(color_table_updated)
                            {
                                // 根据当前颜色模式创建颜色表
                                switch(current_color_mode)
                                {
                                    case COLOR_MODE_IRON_RED:
                                        create_iron_red_color_table();
                                        break;
                                    case COLOR_MODE_RAINBOW:
                                        create_rainbow_color_table();
                                        break;
                                    case COLOR_MODE_GRAY:
                                        // 灰度模式
                                        for(int i = 0; i < COLOR_TABLE_SIZE; i++)
                                        {
                                            uint8_t gray = i;
                                            color_table[i] = (gray << 11) | (gray << 5) | gray;
                                        }
                                        break;
                                }
                                color_table_updated = 0;
                            }
                        }
                        
                        bilinearInterpolation(mlx90640To, 32, 24, expand_mlx90640To, expand_w, expand_h);
                        
                        if(current_time - last_draw_time >= 100)
                        {
                            last_draw_time = current_time;
                            display_thermal_image_optimized();
                            
                            // 如果是解锁后第一帧，清除温度信息区域
                            if(is_first_frame_after_unlock)
                            {
                                // 用黑色矩形覆盖原来的温度信息区域
//                                LCD_Rect_Fill(0, 0, 160, 60, BLACK);
                                is_first_frame_after_unlock = 0;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            if(display_mode == 0)
            {
                display_mode = 1;
//                display_charging_screen();
								display_charging_screen_with_bar();
            }
            
            if(current_time - last_draw_time >= 1000)
            {
                last_draw_time = current_time;
//                display_charging_screen();
							display_charging_screen_with_bar();
            }
        }
    }
}

// 在锁定图像上显示温度信息
void display_temp_info_on_image(void)
{
    char temp_str[32];
    char mode_str[16];
    
    // 不清除图像，直接在原图像上绘制温度信息
    
    // 绘制半透明背景（黑色矩形）
//    LCD_Rect_Fill(0, 0, 160, 60, BLACK);
    
    // 显示颜色模式
    switch(current_color_mode)
    {
        case COLOR_MODE_IRON_RED:
            sprintf(mode_str, "IRON");
            break;
        case COLOR_MODE_RAINBOW:
            sprintf(mode_str, "RAINBOW");
            break;
        case COLOR_MODE_GRAY:
            sprintf(mode_str, "GRAY");
            break;
    }

   // 使用透明背景显示
    Gui_Draw_String_GBK16_NO_BACK(88, 0, WHITE, TRANSPARENT, (uint8_t *)mode_str);
   Gui_Draw_String_GBK16_NO_BACK(88, 16, WHITE, TRANSPARENT, (uint8_t *)"LOCK");
    
    // 显示平均温度
    sprintf(temp_str, "Avg:%.1fC", temperature.aver);
    Gui_Draw_String_GBK16_NO_BACK(0, 0, WHITE, TRANSPARENT, (uint8_t *)temp_str);
    
    // 显示最高温度
    sprintf(temp_str, "Max:%.1fC", temperature.max);
    Gui_Draw_String_GBK16_NO_BACK(0, 16, RED, TRANSPARENT, (uint8_t *)temp_str);
    
    // 显示最低温度
    sprintf(temp_str, "Min:%.1fC", temperature.min);
    Gui_Draw_String_GBK16_NO_BACK(0, 32, BLUE, TRANSPARENT, (uint8_t *)temp_str);
		
		char bat_str[32];
//		//显示电量
//    sprintf(bat_str, "%.2fV", adc_value_bat);
//    Gui_Draw_String_GBK16_NO_BACK(0, 32, BLUE, TRANSPARENT, (uint8_t *)bat_str);
    // 计算电量百分比
    float bat_percent = (adc_value_bat - 3.3f) / (4.2f - 3.3f) * 100.0f;
    if(bat_percent < 0) bat_percent = 0;
    if(bat_percent > 100) bat_percent = 100;
    // 显示电压和电量百分比
    sprintf(bat_str, "%.1fV %d%%", adc_value_bat, (int)bat_percent);		
    // 根据电量选择颜色
    u16 bat_color = GREEN;
    if(bat_percent < 20.0f) bat_color = RED;
    else if(bat_percent < 50.0f) bat_color = YELLOW;
    
    Gui_Draw_String_GBK16_NO_BACK(88, 112, bat_color, TRANSPARENT, (uint8_t *)bat_str);	
//    // 显示温度范围
//    sprintf(temp_str, "R:%.1f-%.1fC", temp_range.display_min, temp_range.display_max);
//    Gui_Draw_String_GBK16_NO_BACK(0, 48, GREEN, TRANSPARENT, (uint8_t *)temp_str);
//		
//    Gui_Draw_String_GBK16(120, 0, WHITE, BLACK, (uint8_t *)mode_str);
//    
//    // 显示锁定状态
//    Gui_Draw_String_GBK16(120, 16, RED, BLACK, (uint8_t *)"LOCK");
//    
//    // 显示平均温度
//    sprintf(temp_str, "Avg:%.1fC", temperature.aver);
//    Gui_Draw_String_GBK16(0, 0, WHITE, BLACK, (uint8_t *)temp_str);
//    
//    // 显示最高温度
//    sprintf(temp_str, "Max:%.1fC", temperature.max);
//    Gui_Draw_String_GBK16(0, 16, RED, BLACK, (uint8_t *)temp_str);
//    
//    // 显示最低温度
//    sprintf(temp_str, "Min:%.1fC", temperature.min);
//    Gui_Draw_String_GBK16(0, 32, BLUE, BLACK, (uint8_t *)temp_str);
//    
//    // 显示温度范围
//    sprintf(temp_str, "R:%.1f-%.1fC", temp_range.display_min, temp_range.display_max);
//    Gui_Draw_String_GBK16(0, 48, GREEN, BLACK, (uint8_t *)temp_str);
}

// 创建铁红色渐变
void create_iron_red_color_table(void)
{
    // 铁红色渐变：黑色 → 深红 → 红 → 橙 → 黄 → 白
    for(int i = 0; i < COLOR_TABLE_SIZE; i++)
    {
        float ratio = (float)i / (COLOR_TABLE_SIZE - 1);
        uint16_t r, g, b;
        
        if(ratio < 0.1f) {
            float t = ratio / 0.1f;
            r = (uint16_t)(31 * t);
            g = 0;
            b = 0;
        }
        else if(ratio < 0.3f) {
            float t = (ratio - 0.1f) / 0.2f;
            r = 31;
            g = 0;
            b = 0;
        }
        else if(ratio < 0.5f) {
            float t = (ratio - 0.3f) / 0.2f;
            r = 31;
            g = (uint16_t)(21 * t);
            b = 0;
        }
        else if(ratio < 0.7f) {
            float t = (ratio - 0.5f) / 0.2f;
            r = 31;
            g = 21 + (uint16_t)(42 * t);
            b = 0;
        }
        else if(ratio < 0.9f) {
            float t = (ratio - 0.7f) / 0.2f;
            r = 31;
            g = 63;
            b = (uint16_t)(31 * t);
        }
        else {
            r = 31;
            g = 63;
            b = 31;
        }
        
        color_table[i] = (r << 11) | (g << 5) | b;
    }
}

// 创建彩虹色渐变
void create_rainbow_color_table(void)
{
    // 彩虹色：紫 → 蓝 → 青 → 绿 → 黄 → 红
    for(int i = 0; i < COLOR_TABLE_SIZE; i++)
    {
        float ratio = (float)i / (COLOR_TABLE_SIZE - 1);
        uint16_t r, g, b;
        
        if(ratio < 0.2f) {
            float t = ratio / 0.2f;
            r = (uint16_t)(15 * (1.0f - t));
            g = 0;
            b = 31;
        }
        else if(ratio < 0.4f) {
            float t = (ratio - 0.2f) / 0.2f;
            r = 0;
            g = (uint16_t)(31 * t);
            b = 31;
        }
        else if(ratio < 0.6f) {
            float t = (ratio - 0.4f) / 0.2f;
            r = 0;
            g = 31;
            b = (uint16_t)(31 * (1.0f - t));
        }
        else if(ratio < 0.8f) {
            float t = (ratio - 0.6f) / 0.2f;
            r = (uint16_t)(31 * t);
            g = 31;
            b = 0;
        }
        else {
            float t = (ratio - 0.8f) / 0.2f;
            r = 31;
            g = (uint16_t)(31 * (1.0f - t));
            b = 0;
        }
        
        color_table[i] = (r << 11) | (g << 5) | b;
    }
}

// 优化的热成像显示函数
void display_thermal_image_optimized(void)
{
    uint8_t x, y;
    
    for(y = 0; y < DISPLAY_HEIGHT; y++)
    {        
        for(x = 0; x < DISPLAY_WIDTH; x++)
        {
            temp = expand_mlx90640To[DISPLAY_WIDTH * (DISPLAY_HEIGHT - y - 1) + x];
            line_buffer[x] = TempToColorAdaptive(temp);
        }
        
        Lcd_SetRegion(0, y, DISPLAY_WIDTH-1, y);
        Lcd_WriteIndex(0x2C);
        
        for(x = 0; x < DISPLAY_WIDTH; x++)
        {
            LCD_WriteData_16Bit(line_buffer[x]);
        }
    }
}

// 标准显示范围更新
void update_display_range_standard(void)
{
    static float history_min[3] = {20.0f, 20.0f, 20.0f};
    static float history_max[3] = {40.0f, 40.0f, 40.0f};
    static uint8_t history_index = 0;
    
    // 更新历史记录
    history_min[history_index] = temperature.min;
    history_max[history_index] = temperature.max;
    history_index = (history_index + 1) % 3;
    
    // 计算历史平均值
    float avg_min = (history_min[0] + history_min[1] + history_min[2]) / 3.0f;
    float avg_max = (history_max[0] + history_max[1] + history_max[2]) / 3.0f;
    
    // 计算实际温差
    float actual_range = avg_max - avg_min;
    
    // 如果温差太小，扩展范围
    if(actual_range < MIN_DISPLAY_RANGE)
    {
        float center = (avg_min + avg_max) / 2.0f;
        avg_min = center - MIN_DISPLAY_RANGE / 2.0f;
        avg_max = center + MIN_DISPLAY_RANGE / 2.0f;
    }
    // 如果温差太大，限制范围
    else if(actual_range > MAX_DISPLAY_RANGE)
    {
        float center = (avg_min + avg_max) / 2.0f;
        avg_min = center - MAX_DISPLAY_RANGE / 2.0f;
        avg_max = center + MAX_DISPLAY_RANGE / 2.0f;
    }
    
    // 确保最小温度合理
    if(avg_min < -20.0f) avg_min = -20.0f;
    
    // 检查变化
    float min_change = avg_min - temp_range.display_min;
    float max_change = avg_max - temp_range.display_max;
    
    if(fabsf(min_change) > 1.0f || fabsf(max_change) > 1.0f)
    {
        color_table_updated = 1;
    }
    
    // 平滑更新
    float alpha = 0.3f;
    temp_range.display_min = temp_range.display_min * (1.0f - alpha) + avg_min * alpha;
    temp_range.display_max = temp_range.display_max * (1.0f - alpha) + avg_max * alpha;
    
    // 更新显示范围
    temp_range.display_range = temp_range.display_max - temp_range.display_min;
    
    if(temp_range.display_range < MIN_DISPLAY_RANGE)
    {
        temp_range.display_range = MIN_DISPLAY_RANGE;
    }
}

// 自适应温度转颜色函数
uint16_t TempToColorAdaptive(float temp)
{
    // 计算在显示范围内的归一化位置
    float normalized = (temp - temp_range.display_min) / temp_range.display_range;
    
    // 限制范围
    if(normalized < 0.0f) 
    {
        normalized = 0.0f;
    }
    else if(normalized > 1.0f) 
    {
        normalized = 1.0f;
    }
    
    // 映射到查找表索引
    int index = (int)(normalized * (COLOR_TABLE_SIZE - 1));
    
    if(index < 0) 
        index = 0;
    else if(index >= COLOR_TABLE_SIZE) 
        index = COLOR_TABLE_SIZE - 1;
    
    return color_table[index];
}

// 充电提示界面
void display_charging_screen(void)
{
    char bat_str[32];
    
    Lcd_Clear(BLACK);
    
    Gui_Draw_String_GBK16(40, 40, RED, BLACK, (uint8_t *)"Please Charge !");
    
    float bat_percent = (adc_value_bat - 3.3f) / (4.2f - 3.3f) * 100.0f;
    
    sprintf(bat_str, "%.2fV", adc_value_bat);
    Gui_Draw_String_GBK16(60, 60, BLUE, BLACK, (uint8_t *)bat_str);
}

// 进度条版充电界面
void display_charging_screen_with_bar(void)
{
    char bat_str[32];
    
    Lcd_Clear(BLACK);
    
    // 计算电量百分比
    float bat_percent = (adc_value_bat - 3.3f) / (4.2f - 3.3f) * 100.0f;
    
    // 限制百分比范围
    if(bat_percent < 0) bat_percent = 0;
    if(bat_percent > 100) bat_percent = 100;
    
    // 显示标题
    Gui_Draw_String_GBK16(50, 20, YELLOW, BLACK, (uint8_t *)"Battery Status");
    
    // 显示电压
    sprintf(bat_str, "%.2fV", adc_value_bat);
    Gui_Draw_String_GBK16(60, 40, WHITE, BLACK, (uint8_t *)bat_str);
    
    // 显示电量百分比
    sprintf(bat_str, "%d%%", (int)bat_percent);
    Gui_Draw_String_GBK16(70, 60, CYAN, BLACK, (uint8_t *)bat_str);
    
    // 绘制进度条背景
    LCD_Rect_Fill(20, 90, 120, 20, WHITE);
    
    // 计算进度条宽度
    u16 bar_width = (u16)(120.0f * bat_percent / 100.0f);
    
    // 选择颜色
    u16 bar_color = GREEN;
    if(bat_percent < 20.0f) bar_color = RED;
    else if(bat_percent < 50.0f) bar_color = YELLOW;
    
    // 绘制进度条
    if(bar_width > 0)
    {
        LCD_Rect_Fill(20, 90, bar_width, 20, bar_color);
    }
    
    // 绘制进度条边框
    Gui_DrawLine(20, 90, 140, 90, WHITE);  // 上边
    Gui_DrawLine(20, 90, 20, 110, WHITE);  // 左边
    Gui_DrawLine(140, 90, 140, 110, WHITE);  // 右边
    Gui_DrawLine(20, 110, 140, 110, WHITE);  // 下边
}