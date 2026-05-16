#ifndef _DRIVER_SD_H
#define _DRIVER_SD_H

#include "stm32f4xx_hal.h"
#include "string.h"
#include "stdio.h"
#include "stdlib.h"
#include "driver_lcd_init.h"

/*********************************************************************************/

#define BLOCK_SIZE                      512                                           //一个块的字节数
#define NUMBERS_PER_CHUNK               512  						                  //多少个数据存一次
#define INT_SIZE                        1             				                  //一个数值占几个字节
#define BUFFER_SIZE                     (NUMBERS_PER_CHUNK * INT_SIZE)                //存一次sd卡的数组的大小（其实就是512）
#define BUFFER_DATA                     967680 - 1                                       //本内存卡有多少扇区



extern uint8_t writeBuf[512];
extern uint8_t readBuf[512];





/*获取内存卡信息*/
void SD_Card_Info(void);
void SD_Write_Read_Test(void);

/*********************************************************************************/
uint16_t BlockofSize(uint32_t bufSize);
void SD_Read_Block(uint32_t BlockAdd);

void LCD_ShowPicture_SD_40_40(u16 x,u16 y,u8 AddrSD);
void LCD_ShowPicture_SD_170_320(u8 AddrSD);
    

void SD_Read_Block_Large(uint16_t BlockAdd, uint16_t BlockSize);


/*********************************************************************************/
/*数据写入内存卡示范*/
//    extern unsigned char gImage_ZhaoYue[108800];
//    HAL_SD_WriteBlocks(&hsd, (uint8_t *)gImage_ZhaoYue2, 240, BlockofSize(108800), HAL_MAX_DELAY);  
//    HAL_Delay(2000);




#endif //_DRIVER_SD_H
