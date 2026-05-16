#include "driver_delay.h"

// DWT控制寄存器定义
#define DWT_CR      *(volatile uint32_t *)0xE0001000
#define DWT_CYCCNT  *(volatile uint32_t *)0xE0001004
#define DEM_CR      *(volatile uint32_t *)0xE000EDFC
#define DEM_CR_TRCENA   (1 << 24)
#define DWT_CR_CYCCNTENA (1 << 0)

/**
 * @brief  初始化DWT定时器
 * @param  无
 * @retval 无
 */
void DWT_Init(void)
{
    // 使能DWT外设
    DEM_CR |= DEM_CR_TRCENA;
    
    // 清除CYCCNT寄存器
    DWT_CYCCNT = 0;
    
    // 使能CYCCNT寄存器
    DWT_CR |= DWT_CR_CYCCNTENA;
}

/**
 * @brief  使用DWT实现的微秒级延时
 * @param  xus: 要延时的微秒数
 * @retval 无
 */
void Delay_us(uint32_t xus)
{
    uint32_t start = DWT_CYCCNT;
    uint32_t ticks = xus * (SystemCoreClock / 1000000);
    
    // 检查DWT是否已经初始化
    if((DWT_CR & DWT_CR_CYCCNTENA) == 0)
    {
        DWT_Init();
    }
    
    // 等待延时完成
    while((DWT_CYCCNT - start) < ticks);
}
