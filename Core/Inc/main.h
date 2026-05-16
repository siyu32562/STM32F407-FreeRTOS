/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "cmsis_os2.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
extern osMessageQueueId_t LEDQueueHandle;
extern osMessageQueueId_t CommandQueueHandle;
/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define TOUCH_EINT_Pin GPIO_PIN_2
#define TOUCH_EINT_GPIO_Port GPIOE
#define LCD_KEY3_Pin GPIO_PIN_13
#define LCD_KEY3_GPIO_Port GPIOC
#define BSP_KEY_Pin GPIO_PIN_0
#define BSP_KEY_GPIO_Port GPIOA
#define LCD_BLK_Pin GPIO_PIN_1
#define LCD_BLK_GPIO_Port GPIOA
#define LCD_RES_Pin GPIO_PIN_2
#define LCD_RES_GPIO_Port GPIOA
#define LCD_DC_Pin GPIO_PIN_3
#define LCD_DC_GPIO_Port GPIOA
#define LCD_CS_Pin GPIO_PIN_4
#define LCD_CS_GPIO_Port GPIOA
#define BSP_LED_Pin GPIO_PIN_2
#define BSP_LED_GPIO_Port GPIOB
#define LCD_KEY2_Pin GPIO_PIN_8
#define LCD_KEY2_GPIO_Port GPIOE
#define TOUCH_I2C_SDA_Pin GPIO_PIN_13
#define TOUCH_I2C_SDA_GPIO_Port GPIOE
#define LCD2_CS_Pin GPIO_PIN_14
#define LCD2_CS_GPIO_Port GPIOE
#define TOUCH_I2C_SCL_Pin GPIO_PIN_10
#define TOUCH_I2C_SCL_GPIO_Port GPIOD
#define LCD2_DC_Pin GPIO_PIN_14
#define LCD2_DC_GPIO_Port GPIOD
#define AT24C512_SCL_Pin GPIO_PIN_6
#define AT24C512_SCL_GPIO_Port GPIOC
#define AT24C512_SDA_Pin GPIO_PIN_7
#define AT24C512_SDA_GPIO_Port GPIOC
#define LCD2_RST_Pin GPIO_PIN_1
#define LCD2_RST_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
