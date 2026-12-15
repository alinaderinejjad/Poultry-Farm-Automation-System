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
#include "stm32l0xx_hal.h"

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
extern ADC_HandleTypeDef hadc;
extern SPI_HandleTypeDef hspi1;
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define DS18B20_Pin GPIO_PIN_3
#define DS18B20_GPIO_Port GPIOA
#define LED_1_Pin GPIO_PIN_0
#define LED_1_GPIO_Port GPIOB
#define LED_2_Pin GPIO_PIN_1
#define LED_2_GPIO_Port GPIOB
#define Obay_Signal_Pin GPIO_PIN_2
#define Obay_Signal_GPIO_Port GPIOB
#define ESP_Heartbeat_Pin GPIO_PIN_10
#define ESP_Heartbeat_GPIO_Port GPIOB
#define LED_3_Pin GPIO_PIN_11
#define LED_3_GPIO_Port GPIOB
#define EXP_INT1_O3_Pin GPIO_PIN_12
#define EXP_INT1_O3_GPIO_Port GPIOB
#define EXP_SCL_O4_Pin GPIO_PIN_13
#define EXP_SCL_O4_GPIO_Port GPIOB
#define EXP_SDA_O5_Pin GPIO_PIN_14
#define EXP_SDA_O5_GPIO_Port GPIOB
#define EXP_Reset_O6_Pin GPIO_PIN_15
#define EXP_Reset_O6_GPIO_Port GPIOB
#define STM_Buzzer_Pin GPIO_PIN_8
#define STM_Buzzer_GPIO_Port GPIOA
#define EXP_INT2_O1_Pin GPIO_PIN_11
#define EXP_INT2_O1_GPIO_Port GPIOA
#define EXP_INT3_O2_Pin GPIO_PIN_12
#define EXP_INT3_O2_GPIO_Port GPIOA
#define LED_4_Pin GPIO_PIN_3
#define LED_4_GPIO_Port GPIOB
#define LED_5_Pin GPIO_PIN_4
#define LED_5_GPIO_Port GPIOB
#define EXP_INT8_I1_Pin GPIO_PIN_5
#define EXP_INT8_I1_GPIO_Port GPIOB
#define EXP_INT7_I2_Pin GPIO_PIN_6
#define EXP_INT7_I2_GPIO_Port GPIOB
#define EXP_INT6_I3_Pin GPIO_PIN_7
#define EXP_INT6_I3_GPIO_Port GPIOB
#define EXP_INT5_I4_Pin GPIO_PIN_8
#define EXP_INT5_I4_GPIO_Port GPIOB
#define EXP_INT4_I5_Pin GPIO_PIN_9
#define EXP_INT4_I5_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
