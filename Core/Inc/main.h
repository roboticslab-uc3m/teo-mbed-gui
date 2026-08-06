/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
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
#include "stm32f7xx_hal.h"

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
#define PIERNA_IZQUIERDA_Pin GPIO_PIN_4
#define PIERNA_IZQUIERDA_GPIO_Port GPIOB
#define CPU_CABEZA_Pin GPIO_PIN_3
#define CPU_CABEZA_GPIO_Port GPIOI
#define LCD_BL_CTRL_Pin GPIO_PIN_3
#define LCD_BL_CTRL_GPIO_Port GPIOK
#define FAN3_Pin GPIO_PIN_1
#define FAN3_GPIO_Port GPIOI
#define LCD_DISP_Pin GPIO_PIN_12
#define LCD_DISP_GPIO_Port GPIOI
#define CPU_MANIPULACION_Pin GPIO_PIN_0
#define CPU_MANIPULACION_GPIO_Port GPIOI
#define BRAZO_DERECHO_Pin GPIO_PIN_7
#define BRAZO_DERECHO_GPIO_Port GPIOC
#define BRAZO_IZQUIERDO_Pin GPIO_PIN_6
#define BRAZO_IZQUIERDO_GPIO_Port GPIOC
#define CABEZA_CUELLO_Pin GPIO_PIN_7
#define CABEZA_CUELLO_GPIO_Port GPIOG
#define PIERNA_DERECHA_Pin GPIO_PIN_6
#define PIERNA_DERECHA_GPIO_Port GPIOG
#define CPU_LOCOMOCION_Pin GPIO_PIN_6
#define CPU_LOCOMOCION_GPIO_Port GPIOH
#define FAN2_Pin GPIO_PIN_14
#define FAN2_GPIO_Port GPIOB
#define FAN1_Pin GPIO_PIN_15
#define FAN1_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
