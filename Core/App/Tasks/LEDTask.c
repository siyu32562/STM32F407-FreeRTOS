#include "cmsis_os2.h"
#include "FreeRTOS.h"
#include "main.h"
#include "tim.h"
#include "Types/LEDType.h"

void StartLEDTask(void *argument)
{

    for (;;)
    {


        osDelay(1000);
    }
}
