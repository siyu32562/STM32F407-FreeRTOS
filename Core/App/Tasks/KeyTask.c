#include <stdlib.h>
#include "cmsis_os2.h"
#include "driver_key.h"
#include "FreeRTOS.h"
#include "main.h"
#include "Types/LEDType.h"


void StartKeyTask(void *argument)
{

    uint8_t KeyNumber;

    for (;;)
    {
        KeyNumber = Key_GetNum();
        if (KeyNumber == 1)
        {

            HAL_GPIO_TogglePin(BSP_LED_GPIO_Port,BSP_LED_Pin);

        }
        if (KeyNumber == 2)
        {

            HAL_GPIO_TogglePin(BSP_LED_GPIO_Port,BSP_LED_Pin);

        }


        osDelay(10);
    }
}
