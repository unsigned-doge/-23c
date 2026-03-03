/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    usart.h
 * @brief   This file contains all the function prototypes for
 *          the usart.c file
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
#ifndef __USART_H__
#define __USART_H__

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

  /* USER CODE BEGIN Includes */

  /* USER CODE END Includes */

  extern UART_HandleTypeDef huart1;

  extern UART_HandleTypeDef huart6;

/* USER CODE BEGIN Private defines */
#define uart_buffer_size 100
  extern uint8_t uart1_buffer[uart_buffer_size];
  extern uint8_t uart1_RXlen; // 串口1接收数据长度
  extern uint8_t uart6_buffer[uart_buffer_size];
  extern uint8_t uart6_RXlen; // 串口6接收数据长度
  /* USER CODE END Private defines */

  void MX_USART1_UART_Init(void);
  void MX_USART6_UART_Init(void);

  /* USER CODE BEGIN Prototypes */
  void UART_DMA_Begin(UART_HandleTypeDef *huart, uint8_t *buffer);
  void press_to_next1(char c);
  void press_to_next6(char c);
  void serial1_printf(char *format, ...);
  void serial6_printf(char *format, ...);

  /* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */
