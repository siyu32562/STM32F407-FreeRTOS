#ifndef _DRIVER_GUI_H
#define _DRIVER_GUI_H

#include "stm32f4xx_hal.h"
#include "main.h"
#include "./lcd/driver_lcd.h"
#include "./led/driver_led.h"
#include "./key/driver_key.h"
#include "usart.h"




#define       LCD_Showx        60
#define       LCD_Showy        260
#define       LCD_Width        32


extern uint8_t KEYNUM;




void LCD_GUI_SHOW(void);
void LCD_GUI_Updata(void);










#endif //_DRIVER_GUI_H
