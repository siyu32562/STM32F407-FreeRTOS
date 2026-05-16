#include "cmsis_os2.h"
#include "FreeRTOS.h"
#include "ft6336_drv.h"
#include "soft_i2c.h"
#include "st7789.h"
#include "main.h"

extern soft_i2c_bus_t soft_i2c_bus2;
extern osMutexId_t lcd_mutexHandle;



void StartFT633Task(void *argument)
{

    ft6336_dev_t touch_dev;
    // 1. 初始化触摸
    ft6336_init(&touch_dev, &soft_i2c_bus2);

    for (;;)
    {
        osMutexAcquire(lcd_mutexHandle, osWaitForever);  //加锁


        // 2. 读取触摸数据
        ft6336_read_touch_data(&touch_dev);

        // 3. 判断是否有触摸
        if(touch_dev.touch_count > 0)
        {
            // 获取第一个触摸点
            uint16_t x = touch_dev.points[0].x;
            uint16_t y = touch_dev.points[0].y;
            

            st7789_draw_string(0, 100, "X:", ST7789_COLOR_WHITE, ST7789_COLOR_BLACK, 2);
            st7789_draw_uint(24, 100, x, ST7789_COLOR_GREEN, ST7789_COLOR_BLACK, 2);

            st7789_draw_string(0, 130, "Y:", ST7789_COLOR_WHITE, ST7789_COLOR_BLACK, 2);
            st7789_draw_uint(24, 130, y, ST7789_COLOR_GREEN, ST7789_COLOR_BLACK, 2);


        }
        osMutexRelease(lcd_mutexHandle);  //解锁

        osDelay(50);
    }
}







