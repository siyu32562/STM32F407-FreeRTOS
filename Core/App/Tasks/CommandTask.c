#include "usart.h"
#include "cmsis_os2.h"
#include "FreeRTOS.h"
#include "Types/LEDType.h"

void StartCommandTask(void *argument){


    for (;;)
    {

        osDelay(1000);
    }

}
