/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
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

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "LEDcontrol.h"
#include "Key.h"
#include "Voice.h"
#include "BH1750.h"
#include "Serial_screen.h"
#include "mpu6050.h"
#include "RobotArm.h"
#include "LED_PID.h"

#include "stdbool.h"
#include "stdio.h"
#include "string.h"
#include "main.h"
#include "cmsis_os.h"
#include "rtc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

extern RTC_TimeTypeDef Runtime;
extern RTC_DateTypeDef Rundata;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for idleTask */
osThreadId_t idleTaskHandle;
const osThreadAttr_t idleTask_attributes = {
  .name = "idleTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for houtaiTask */
osThreadId_t houtaiTaskHandle;
const osThreadAttr_t houtaiTask_attributes = {
  .name = "houtaiTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityRealtime7,
};
/* Definitions for VoiceTask */
osThreadId_t VoiceTaskHandle;
const osThreadAttr_t VoiceTask_attributes = {
  .name = "VoiceTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityRealtime5,
};
/* Definitions for AutoledTask */
osThreadId_t AutoledTaskHandle;
const osThreadAttr_t AutoledTask_attributes = {
  .name = "AutoledTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityRealtime5,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StarthoutaiTask(void *argument);
void RunVoiceTask(void *argument);
void RunAutoledTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of idleTask */
  idleTaskHandle = osThreadNew(StartDefaultTask, NULL, &idleTask_attributes);

  /* creation of houtaiTask */
  houtaiTaskHandle = osThreadNew(StarthoutaiTask, NULL, &houtaiTask_attributes);

  /* creation of VoiceTask */
  VoiceTaskHandle = osThreadNew(RunVoiceTask, NULL, &VoiceTask_attributes);

  /* creation of AutoledTask */
  AutoledTaskHandle = osThreadNew(RunAutoledTask, NULL, &AutoledTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
	vTaskSuspend(AutoledTaskHandle);
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the mainTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StarthoutaiTask */
/**
* @brief Function implementing the houtaiTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StarthoutaiTask */
void StarthoutaiTask(void *argument)
{
  /* USER CODE BEGIN StarthoutaiTask */
	uint16_t cnt = 0;
	uint16_t _1scnt = 0;
	uint16_t mpu6050_time_slice_cnt = 0;
	uint16_t bh1750_time_silice_cnt = 0;
  /* Infinite loop */
  for(;;)
  {
		cnt ++;
		_1scnt ++;
		mpu6050_time_slice_cnt ++;
		bh1750_time_silice_cnt ++;
		if(cnt == 200)
		{
			LED0_T();
			cnt = 0;
		}
		
		if(_1scnt == 1000)
		{
			HAL_RTC_GetTime(&hrtc,&Runtime,RTC_FORMAT_BIN);
			HAL_RTC_GetDate(&hrtc,&Rundata,RTC_FORMAT_BIN);
			_1scnt = 0;
		}
		
		if(bh1750_time_silice_cnt == 10)
		{
			bh_data_read();
			bh1750_time_silice_cnt = 0;
		}
		
		if(mpu6050_time_slice_cnt == 60)
		{
			MPU6050_GetData(&mpu6050data);
//			To_screen_send_data(PAGE1_ID,PAGE1_RUNTIME_ID,WRITE_TEXT_CMD,"121",3);
			mpu6050_time_slice_cnt = 0;
		}
		
		
    osDelay(1);
  }
  /* USER CODE END StarthoutaiTask */
}

/* USER CODE BEGIN Header_RunVoiceTask */
/**
* @brief Function implementing the VoiceTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_RunVoiceTask */
void RunVoiceTask(void *argument)
{
  /* USER CODE BEGIN RunVoiceTask */
	Voice_RXCMD_t Voicecmd;
  /* Infinite loop */
  for(;;)
  {
			if(Voice_rx.VoiceRX_dataRXok_flag == true)
		{
        // 获取语音命令
			Voicecmd = Voice_rx.Voicecmd;
        // 根据不同命令执行相应操作
			switch(Voicecmd)
			{
				case Openled:    // 打开LED
				{
					LED_power_vol_ctl(LED_on);
				}
				break;
				case Closeled:   // 关闭LED
				{
					LED_power_vol_ctl(LED_off);
				}
				break;
				case Addled:     // 增加亮度
				{
					LED_power_vol_set(LED.LED_power_v += LED_POWER_STEP_V);
				}
				break;
				case Subled:     // 减小亮度
				{
					LED_power_vol_set(LED.LED_power_v -= LED_POWER_STEP_V);
				}
				break;
				case Warmtoneled:// 设置暖色�?
				{
					 LED_tone_set(LED_warm_tone);
				}
				break;
				case Cooltoneled:// 设置冷色�?
				{
					 LED_tone_set(LED_Cool_tone);
				}
				break;
				case CANDwtoneled:// 设置冷暖色调
				{
					 LED_tone_set(LED_CandW_tone);
				}
				break;
				case OpenLedauto:// 打开自动模式
				{
					 BH1750dev.auto_ctl = AUTO_enable;
					 vTaskResume(AutoledTaskHandle);
				}
				break;
				case CloseLedauto:// 关闭自动模式
				{
					 BH1750dev.auto_ctl = AUTO_disable;
					 vTaskSuspend(AutoledTaskHandle);
				}
				break;
				default:;        // 默认处理
			}
        // 重置语音接收标志和相关变�?
			Voice_rx.VoiceRX_dataRXok_flag = false;
			Voice_rx.VoiceRX_executed_flag = true;
			Voice_rx.Voicecmd = VoicecmdNull;
			Voice_rx.VoiceRxBuff = VoicecmdNull;
		}
    osDelay(1);
  }
  /* USER CODE END RunVoiceTask */
}

/* USER CODE BEGIN Header_RunAutoledTask */
/**
* @brief Function implementing the AutoledTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_RunAutoledTask */
void RunAutoledTask(void *argument)
{
  /* USER CODE BEGIN RunAutoledTask */
  /* Infinite loop */
  for(;;)
  {
	 if (BH1750dev.auto_ctl == AUTO_enable && BH1750dev.BH1750_ok_flag)
	 {
		float current_lux = (float)BH1750dev.gzqd_v / 2.0f;
		float target_voltage = PID_Compute(current_lux);
		LED_power_vol_set(target_voltage);
	 }
    osDelay(20);
  }
  /* USER CODE END RunAutoledTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
