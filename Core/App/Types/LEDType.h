#ifndef TEST1_LED_TASK_LEDTYPE_H
#define TEST1_LED_TASK_LEDTYPE_H

typedef  enum
{
    Color_Red = 0,
    Color_Green = 1,
    Color_Blue = 2
}LEDColor;

typedef enum
{
    LEDState_OFF = 0,
    LEDState_ON = 1
}LEDState;

typedef struct
{
    LEDColor color;
    LEDState state;

}LEDMessage;


#endif //TEST1_LED_TASK_LEDTYPE_H
