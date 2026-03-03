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
#define B1_Pin GPIO_PIN_13
#define B1_GPIO_Port GPIOC
#define BTN1_Pin GPIO_PIN_0
#define BTN1_GPIO_Port GPIOC
#define BTN1_EXTI_IRQn EXTI0_IRQn
#define BTN2_Pin GPIO_PIN_1
#define BTN2_GPIO_Port GPIOC
#define BTN2_EXTI_IRQn EXTI1_IRQn
#define BTN3_Pin GPIO_PIN_2
#define BTN3_GPIO_Port GPIOC
#define BTN3_EXTI_IRQn EXTI2_IRQn
#define P1L1_Pin GPIO_PIN_0
#define P1L1_GPIO_Port GPIOA
#define P1L2_Pin GPIO_PIN_1
#define P1L2_GPIO_Port GPIOA
#define P1L3_Pin GPIO_PIN_2
#define P1L3_GPIO_Port GPIOA
#define P1L4_Pin GPIO_PIN_3
#define P1L4_GPIO_Port GPIOA
#define P2L1_Pin GPIO_PIN_4
#define P2L1_GPIO_Port GPIOA
#define P2L2_Pin GPIO_PIN_5
#define P2L2_GPIO_Port GPIOA
#define P2L3_Pin GPIO_PIN_6
#define P2L3_GPIO_Port GPIOA
#define P2L4_Pin GPIO_PIN_7
#define P2L4_GPIO_Port GPIOA
#define D7SEG_Pin GPIO_PIN_0
#define D7SEG_GPIO_Port GPIOB
#define A7SEG_Pin GPIO_PIN_1
#define A7SEG_GPIO_Port GPIOB
#define F7SEG_Pin GPIO_PIN_2
#define F7SEG_GPIO_Port GPIOB
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define DP7SEG_Pin GPIO_PIN_3
#define DP7SEG_GPIO_Port GPIOB
#define B7SEG_Pin GPIO_PIN_4
#define B7SEG_GPIO_Port GPIOB
#define C7SEG_Pin GPIO_PIN_5
#define C7SEG_GPIO_Port GPIOB
#define G7SEG_Pin GPIO_PIN_6
#define G7SEG_GPIO_Port GPIOB
#define E7SEG_Pin GPIO_PIN_7
#define E7SEG_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
