#ifndef _DRIVER_AT24C512_H
#define _DRIVER_AT24C512_H

#include "stm32f4xx_hal.h"
#include "main.h"

#define First_Flag       0xAA
#define Count_Max        200
                    

void AT24C512_WriteByte(uint16_t WordAddress,unsigned char Data);
unsigned char AT24C512_ReadByte(uint16_t WordAddress);
void AT24C512_WriteBytes(uint16_t WordAddress,unsigned char *Data,uint16_t Length);
void AT24C512_ReadBytes(uint16_t WordAddress,unsigned char *Data,uint16_t Length);
void AT24C512_printf(uint16_t WordAddress, uint16_t Length);
uint16_t AT24C512_START(void);




void AT24C512_POWER(void);
void AT24C512_Test(void);



#endif //_DRIVER_AT24C512_H


