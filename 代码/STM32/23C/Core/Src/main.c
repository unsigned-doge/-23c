/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "fft.h"
#include "AD9833_Soft.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

uint8_t adc_flag = 0;

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
	/* Prevent unused argument(s) compilation warning */
	UNUSED(hadc);
	if (hadc == &hadc1)
	{
		HAL_ADC_Stop_DMA(&hadc1); // 停止DMA传输
		adc_flag = 1;
	}
}
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_USART1_UART_Init();
  MX_USART6_UART_Init();
  /* USER CODE BEGIN 2 */

	UART_DMA_Begin(&huart1, uart1_buffer);
	HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buffer, NPT);
	UART_DMA_Begin(&huart6, uart6_buffer);
	delay(10);
	serial6_printf("\xff\xff\xff");
	serial6_printf("page start\xff\xff\xff");
	delay(500);
	AD9833_Init(CS1_CS2_DOUBLE);
	AD9833_Enable(CS_BOTH, 0);
	AD9833_SetWave(CS1, SINE_WAVE); // 设置CS1为正弦波
	AD9833_SetWave(CS2, SINE_WAVE); // 设置CS2为正弦波
	AD9833_SetFreq(CS1, 100000);
	AD9833_SetFreq(CS2, 100000); // 设置CS2为20kHz
	AD9833_SetPhase(CS1, 0);	 // 设置CS1相位为0度
	AD9833_SetPhase(CS2, 0);	 // 设置CS2相位为0度
	// AD9833_Enable(CS_BOTH, 1);
	AD9833_Enable(CS1, 1);
	AD9833_Enable(CS2, 1);
	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1)
	{
		if (adc_flag == 1)
		{
			ledSet(1);
			fft_calculate();
			fft_get_amp_freq_datas();
			fft_get_wave();

			// 频率在wave_out[].freq中,float类型
			// 波形在wave_out[].name中，字符串类型 Sine Triangle
			// 或者wave_out[].wave中，0:错误 1:正弦波 2:三角波
			serial1_printf("Wave0: %s, Freq: %.2f Hz, Amp: %.2f V\r\n", wave_out[0].name, wave_out[0].freq, wave_out[0].amp);
			serial1_printf("Wave1: %s, Freq: %.2f Hz, Amp: %.2f V\r\n", wave_out[1].name, wave_out[1].freq, wave_out[1].amp);
			
			AD9833_Enable(CS1, 0);
			AD9833_Enable(CS2, 0);
			AD9833_SetFreq(CS1, wave_out[0].freq);
			AD9833_SetFreq(CS2, wave_out[1].freq);
			AD9833_Enable(CS1, 1);
			AD9833_Enable(CS2, 1);

			serial6_printf("\xff\xff\xff");
			serial6_printf("main.freq0.val=%.0f\xff\xff\xff", wave_out[0].freq);
			serial6_printf("main.freq1.val=%.0f\xff\xff\xff", wave_out[1].freq);
			press_to_next6('R'); // 按R键继续
			
			ledSet(0);
			delay(100);
			adc_flag = 0;
			HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buffer, NPT);
		}
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	}
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state */
	__disable_irq();
	while (1)
	{
	}
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
	/* User can add his own implementation to report the file name and line number,
	   ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
