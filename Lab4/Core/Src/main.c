/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdint.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum{
	PRE_JUEGO,
	CONTEO,
	EN_JUEGO,
	FINALIZADO
}Estados;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define J1 1
#define J2 2
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t timestart = 0;

uint8_t BTN1_Flag = 0;
uint8_t BTN2_Flag = 0;
uint8_t BTN3_Flag = 0;

uint8_t P1_Score = 0;
uint8_t P2_Score = 0;

Estados Estado = PRE_JUEGO;
uint8_t Ganador = 2;
uint8_t Conteo = 0;


const uint8_t tabla_display7seg[10] = // LOOKUP TABLE PARA 7Segmentos
{
    0xB7, // 0
    0x30, // 1
    0xD3, // 2
    0x73, // 3
    0x74, // 4
    0x67, // 5
    0xE7, // 6
    0x32, // 7
    0xF7, // 8
    0x77  // 9
};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
void WriteDecada(uint8_t valor, uint16_t pin0);
void RefreshPort(uint8_t scoreP1, uint8_t scoreP2);
void RefreshLCD(uint8_t numconteo);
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
  /* USER CODE BEGIN 2 */
  RefreshLCD(0);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
//	  HAL_GPIO_TogglePin(GPIOB, D7SEG_Pin);
//	  HAL_Delay(500);
//	  HAL_GPIO_TogglePin(GPIOB, A7SEG_Pin);
//	  HAL_Delay(500);
//	  HAL_GPIO_TogglePin(GPIOB, F7SEG_Pin);
//	  HAL_Delay(500);
//	  HAL_GPIO_TogglePin(GPIOB, DP7SEG_Pin);
//	  HAL_Delay(500);
//	  HAL_GPIO_TogglePin(GPIOB, B7SEG_Pin);
//	  HAL_Delay(500);
//	  HAL_GPIO_TogglePin(GPIOB, C7SEG_Pin);
//	  HAL_Delay(500);
//	  HAL_GPIO_TogglePin(GPIOB, G7SEG_Pin);
//	  HAL_Delay(500);
//	  HAL_GPIO_TogglePin(GPIOB, E7SEG_Pin);
//	  HAL_Delay(500);
	  switch (Estado){
	  case PRE_JUEGO:

		  if (BTN1_Flag){
			  P1_Score = 0;
			  P2_Score = 0;
			  RefreshPort(P1_Score, P2_Score);
			  Conteo = 5;
			  BTN1_Flag = 0;
			  Estado = CONTEO;
		  }
		  if (BTN2_Flag){
			  BTN2_Flag = 0;
		  }
		  if (BTN3_Flag){
			  BTN3_Flag = 0;
		  }
		  break;

	  case CONTEO:

		  if (BTN1_Flag){
			  BTN1_Flag = 0;
		  }
		  if (BTN2_Flag){
			  BTN2_Flag = 0;
		  }
		  if (BTN3_Flag){
			  BTN3_Flag = 0;
		  }

		  RefreshLCD(Conteo);
		  if (Conteo != 0){
			  Conteo -= 1;
		  }else{
			  Estado = EN_JUEGO;
		  }
		  HAL_Delay(1000);
		  break;

	  case EN_JUEGO:

		  if (BTN1_Flag){
			  BTN1_Flag = 0;
			  break;
		  }
		  if(BTN2_Flag){
			  P1_Score += 1;
			  BTN2_Flag = 0;
		  }
		  if(BTN3_Flag){
			  P2_Score += 1;
			  BTN3_Flag = 0;
		  }

		  // J1 tiene prioridad si los dos conteos son iguales (Oof)
		  if(P1_Score == 4){
			  Estado = FINALIZADO;
			  Ganador = J1;
		  }else if (P2_Score ==4){
			  Estado = FINALIZADO;
			  Ganador = J2;
		  }

		  RefreshPort(P1_Score, P2_Score);
		  break;

	  case FINALIZADO:
		  if (Ganador == J1){
			  RefreshLCD(J1);
		  }else{
			  RefreshLCD(J2);
		  }
		  HAL_Delay(500);
		  Estado = PRE_JUEGO;
		  if (BTN1_Flag){
			  BTN1_Flag = 0;
		  }
		  if (BTN2_Flag){
			  BTN2_Flag = 0;
		  }
		  if (BTN3_Flag){
			  BTN3_Flag = 0;
		  }
		  break;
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, P1L1_Pin|P1L2_Pin|P1L3_Pin|P1L4_Pin
                          |P2L1_Pin|P2L2_Pin|P2L3_Pin|P2L4_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, D7SEG_Pin|A7SEG_Pin|F7SEG_Pin|DP7SEG_Pin
                          |B7SEG_Pin|C7SEG_Pin|G7SEG_Pin|E7SEG_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : BTN1_Pin BTN2_Pin BTN3_Pin */
  GPIO_InitStruct.Pin = BTN1_Pin|BTN2_Pin|BTN3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : P1L1_Pin P1L2_Pin P1L3_Pin P1L4_Pin
                           P2L1_Pin P2L2_Pin P2L3_Pin P2L4_Pin */
  GPIO_InitStruct.Pin = P1L1_Pin|P1L2_Pin|P1L3_Pin|P1L4_Pin
                          |P2L1_Pin|P2L2_Pin|P2L3_Pin|P2L4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : D7SEG_Pin A7SEG_Pin F7SEG_Pin DP7SEG_Pin
                           B7SEG_Pin C7SEG_Pin G7SEG_Pin E7SEG_Pin */
  GPIO_InitStruct.Pin = D7SEG_Pin|A7SEG_Pin|F7SEG_Pin|DP7SEG_Pin
                          |B7SEG_Pin|C7SEG_Pin|G7SEG_Pin|E7SEG_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  HAL_NVIC_SetPriority(EXTI1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);

  HAL_NVIC_SetPriority(EXTI2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI2_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if(GPIO_Pin == BTN1_Pin){
		BTN1_Flag = 1;
	}
	if(GPIO_Pin == BTN2_Pin){
		BTN2_Flag = 1;
	}
	if(GPIO_Pin == BTN3_Pin){
			BTN3_Flag = 1;
	}
}

void WriteDecada(uint8_t valor, uint16_t pin0){
    uint8_t decada = 0;

    if(valor >= 1 && valor <= 3){
    	decada = 1 << (valor - 1);
    }
    else if (valor == 4){
    	decada = 0x0F;
    }
    else
    {
    	decada = 0;   // caso 0 u otro valor
    }

    HAL_GPIO_WritePin(GPIOA, pin0, (decada >> 0) & 1);
    HAL_GPIO_WritePin(GPIOA, pin0<<1, (decada >> 1) & 1);
    HAL_GPIO_WritePin(GPIOA, pin0<<2, (decada >> 2) & 1);
    HAL_GPIO_WritePin(GPIOA, pin0<<3, (decada >> 3) & 1);
}

void RefreshPort(uint8_t scoreP1, uint8_t scoreP2){
    WriteDecada(scoreP1, P1L1_Pin);  // PA0 a PA3
    WriteDecada(scoreP2, P2L1_Pin);  // PA4 a PA7
}

void RefreshLCD(uint8_t numconteo){
	uint8_t numero = tabla_display7seg[numconteo];

	for(uint8_t i = 0; i < 8; i++){
		HAL_GPIO_WritePin(GPIOB, (1 << i), (numero & (1 << i)) ? GPIO_PIN_SET : GPIO_PIN_RESET); // Si el valor en cada posición es 1 entonces se hace Set
	}
}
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
