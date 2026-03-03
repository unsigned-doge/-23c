/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.h
 * @brief          : Header for main.c file.
 *                   This file contains the common defines of the application.
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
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
#define delay(ms) HAL_Delay(ms)
#define NPT 4096                   // FFT点数 4^n
  extern uint16_t adc_buffer[NPT]; // ADC采样原始数据数组

  
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define GPIO_LED_Pin GPIO_PIN_2
#define GPIO_LED_GPIO_Port GPIOB
#define AD9833_CS1_Pin_Pin GPIO_PIN_0
#define AD9833_CS1_Pin_GPIO_Port GPIOD
#define AD9833_CS2_Pin_Pin GPIO_PIN_1
#define AD9833_CS2_Pin_GPIO_Port GPIOD
#define AD9833_SCLK_Pin_Pin GPIO_PIN_4
#define AD9833_SCLK_Pin_GPIO_Port GPIOD
#define AD9833_MOSI_Pin_Pin GPIO_PIN_5
#define AD9833_MOSI_Pin_GPIO_Port GPIOD

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
