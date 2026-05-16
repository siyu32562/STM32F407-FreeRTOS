#include "cmsis_os2.h"
#include "FreeRTOS.h"
#include "main.h"
#include "ap3216c.h"
#include "st7789.h"

extern osMutexId_t lcd_mutexHandle;

void StartAP3216Task(void *argument)
{
    // 1. 初始化 I2C
    soft_i2c_init(&soft_i2c_bus2);

    // 2. 初始化 AP3216C 传感器
    ap3216c_device_init(&soft_i2c_bus2);

    // 定义变量
    uint16_t als_val = 0;  // 环境光
    uint16_t ps_val = 0;   // 接近距离


    for (;;)
    {

        osMutexAcquire(lcd_mutexHandle, osWaitForever);

        // 3. 读数据
        ap3216c_read_als(&soft_i2c_bus2, &als_val);
        ap3216c_read_ps(&soft_i2c_bus2, &ps_val);

        // 4. 屏幕显示（你已经能用了）

        st7789_draw_uint(0, 0, als_val, ST7789_COLOR_MAGENTA, ST7789_COLOR_BLACK, 2);  // 显示光强
        st7789_draw_uint(0, 30, ps_val, ST7789_COLOR_MAGENTA, ST7789_COLOR_BLACK, 2);  // 显示接近值

        osMutexRelease(lcd_mutexHandle);

        osDelay(100);




    }
}
