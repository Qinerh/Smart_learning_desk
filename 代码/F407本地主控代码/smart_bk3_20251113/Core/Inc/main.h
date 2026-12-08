/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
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
#include "stdbool.h"
#include "stdio.h"
#include "string.h"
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
extern bool sysclkokflag;
extern bool sysclk1SITflag;
extern bool GDKGenable_flag;
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define BKEY2_Pin GPIO_PIN_2
#define BKEY2_GPIO_Port GPIOE
#define BKEY1_Pin GPIO_PIN_3
#define BKEY1_GPIO_Port GPIOE
#define BKEY0_Pin GPIO_PIN_4
#define BKEY0_GPIO_Port GPIOE
#define BH1750_IIC_SCK_Pin GPIO_PIN_5
#define BH1750_IIC_SCK_GPIO_Port GPIOE
#define BH1750_IIC_SDA_Pin GPIO_PIN_6
#define BH1750_IIC_SDA_GPIO_Port GPIOE
#define LED0_Pin GPIO_PIN_13
#define LED0_GPIO_Port GPIOC
#define GDKG_Pin GPIO_PIN_0
#define GDKG_GPIO_Port GPIOF
#define GDKG_EXTI_IRQn EXTI0_IRQn
#define LED_relay1_Pin GPIO_PIN_0
#define LED_relay1_GPIO_Port GPIOC
#define LED_relay2_Pin GPIO_PIN_1
#define LED_relay2_GPIO_Port GPIOC
#define GRIPPER_SERVO_SIGNAL_Pin GPIO_PIN_2
#define GRIPPER_SERVO_SIGNAL_GPIO_Port GPIOA
#define MIDDLE_SERVO_SIGNAL_Pin GPIO_PIN_3
#define MIDDLE_SERVO_SIGNAL_GPIO_Port GPIOA
#define BOTTOM_SERVO_SIGNAL_Pin GPIO_PIN_5
#define BOTTOM_SERVO_SIGNAL_GPIO_Port GPIOA
#define MPU6050_IIC_SCK_Pin GPIO_PIN_0
#define MPU6050_IIC_SCK_GPIO_Port GPIOE
#define MPU6050_IIC_SDA_Pin GPIO_PIN_1
#define MPU6050_IIC_SDA_GPIO_Port GPIOE
/* USER CODE BEGIN Private defines */
#define LED0(x) do{x ? \
	HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET): \
	 HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET); \
					}while(0)
#define LED1(x) do{x ? \
	HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,GPIO_PIN_RESET): \
	 HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,GPIO_PIN_SET); \
					}while(0)
#define LED0_T() do{HAL_GPIO_TogglePin(LED0_GPIO_Port,LED0_Pin);}while(0)
#define LED1_T() do{HAL_GPIO_TogglePin(LED1_GPIO_Port,LED1_Pin);}while(0)
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
