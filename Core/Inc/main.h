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
#include "stm32f0xx_hal.h"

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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define con_pulse_Pin GPIO_PIN_0
#define con_pulse_GPIO_Port GPIOF
#define BUZZER_Pin GPIO_PIN_1
#define BUZZER_GPIO_Port GPIOF
#define LCD_D0_Pin GPIO_PIN_0
#define LCD_D0_GPIO_Port GPIOA
#define LCD_D1_Pin GPIO_PIN_1
#define LCD_D1_GPIO_Port GPIOA
#define LCD_D2_Pin GPIO_PIN_2
#define LCD_D2_GPIO_Port GPIOA
#define LCD_D3_Pin GPIO_PIN_3
#define LCD_D3_GPIO_Port GPIOA
#define LCD_D4_Pin GPIO_PIN_4
#define LCD_D4_GPIO_Port GPIOA
#define LCD_D5_Pin GPIO_PIN_5
#define LCD_D5_GPIO_Port GPIOA
#define LCD_D6_Pin GPIO_PIN_6
#define LCD_D6_GPIO_Port GPIOA
#define LCD_D7_Pin GPIO_PIN_7
#define LCD_D7_GPIO_Port GPIOA
#define Down_key_Pin GPIO_PIN_0
#define Down_key_GPIO_Port GPIOB
#define LCD_RS_Pin GPIO_PIN_8
#define LCD_RS_GPIO_Port GPIOA
#define LCD_EN_Pin GPIO_PIN_9
#define LCD_EN_GPIO_Port GPIOA
#define LCD_RW_Pin GPIO_PIN_10
#define LCD_RW_GPIO_Port GPIOA
#define LCD_RST_Pin GPIO_PIN_11
#define LCD_RST_GPIO_Port GPIOA
#define LCD_CS1_Pin GPIO_PIN_12
#define LCD_CS1_GPIO_Port GPIOA
#define LCD_CS2_Pin GPIO_PIN_15
#define LCD_CS2_GPIO_Port GPIOA
#define up_Key_Pin GPIO_PIN_3
#define up_Key_GPIO_Port GPIOB
#define Select_key_Pin GPIO_PIN_5
#define Select_key_GPIO_Port GPIOB
#define Start_Stop_Key_Pin GPIO_PIN_6
#define Start_Stop_Key_GPIO_Port GPIOB
#define Menu_key_Pin GPIO_PIN_7
#define Menu_key_GPIO_Port GPIOB

#define UP_KEY          HAL_GPIO_ReadPin(GPIOB,up_Key_Pin)==0
#define MENU_KEY        HAL_GPIO_ReadPin(GPIOB,Menu_key_Pin)==0
#define START_STOP_KEY  HAL_GPIO_ReadPin(GPIOB,Start_Stop_Key_Pin)==0
#define SELECT_KEY      HAL_GPIO_ReadPin(GPIOB, Select_key_Pin) == 0
#define DOWN_KEY        HAL_GPIO_ReadPin(GPIOB, Down_key_Pin) == 0


/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
