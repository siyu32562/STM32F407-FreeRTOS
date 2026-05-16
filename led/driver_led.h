#ifndef _DRIVER_LED_H
#define _DRIVER_LED_H

#include "stm32f4xx_hal.h"
#include "main.h"
#include "tim.h"



#define     LED_GREEN         0x5A         //TIM_CHANNEL_1
#define     LED_RED           0x5B         //TIM_CHANNEL_2
#define     LED_BLUE          0x5C         //TIM_CHANNEL_3



void LED_ON(void);
void LED_OFF(void);
void LED_TURN(void);


void Color_Green_PWM(void);
void Color_Red_PWM(void);
void Color_Blue_PWM(void);


void Color_ON(uint8_t Color);
void Color_OFF(uint8_t Color);


void LED_Tick(void);

#endif //_DRIVER_LED_H
