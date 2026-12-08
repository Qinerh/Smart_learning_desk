/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f4xx_it.c
  * @brief   Interrupt Service Routines.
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

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f4xx_it.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "LEDcontrol.h"
#include "Key.h"
#include "Voice.h"
#include "BH1750.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/*
 * 系统全局变量定义
 * 用于记录系统时间、按键计数和系统状态标志
 */
uint16_t systimecnt = 0;     // 系统时间计数器，用于记录系统运行时间
uint16_t keycnt = 0;         // 按键延时计数器，用于区分长短按
uint16_t sys1SITcnt = 0;     // 系统1秒间隔计数器，用于定时1秒的计数
bool keyjcflag = false;      
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/
extern RTC_HandleTypeDef hrtc;
extern UART_HandleTypeDef huart2;
/* USER CODE BEGIN EV */

/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M4 Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */
  while (1)
  {
  }
  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
  * @brief This function handles Memory management fault.
  */
void MemManage_Handler(void)
{
  /* USER CODE BEGIN MemoryManagement_IRQn 0 */

  /* USER CODE END MemoryManagement_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_MemoryManagement_IRQn 0 */
    /* USER CODE END W1_MemoryManagement_IRQn 0 */
  }
}

/**
  * @brief This function handles Pre-fetch fault, memory access fault.
  */
void BusFault_Handler(void)
{
  /* USER CODE BEGIN BusFault_IRQn 0 */

  /* USER CODE END BusFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_BusFault_IRQn 0 */
    /* USER CODE END W1_BusFault_IRQn 0 */
  }
}

/**
  * @brief This function handles Undefined instruction or illegal state.
  */
void UsageFault_Handler(void)
{
  /* USER CODE BEGIN UsageFault_IRQn 0 */

  /* USER CODE END UsageFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_UsageFault_IRQn 0 */
    /* USER CODE END W1_UsageFault_IRQn 0 */
  }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
  /* USER CODE BEGIN SVCall_IRQn 0 */

  /* USER CODE END SVCall_IRQn 0 */
  /* USER CODE BEGIN SVCall_IRQn 1 */

  /* USER CODE END SVCall_IRQn 1 */
}

/**
  * @brief This function handles Debug monitor.
  */
void DebugMon_Handler(void)
{
  /* USER CODE BEGIN DebugMonitor_IRQn 0 */

  /* USER CODE END DebugMonitor_IRQn 0 */
  /* USER CODE BEGIN DebugMonitor_IRQn 1 */

  /* USER CODE END DebugMonitor_IRQn 1 */
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
  /* USER CODE BEGIN PendSV_IRQn 0 */

  /* USER CODE END PendSV_IRQn 0 */
  /* USER CODE BEGIN PendSV_IRQn 1 */

  /* USER CODE END PendSV_IRQn 1 */
}

/**
  * @brief This function handles System tick timer.
  */
/**
 * @brief 系统滴答定时器中断处理函数
 * @note 该函数处理系统定时器中断，包括按键扫描、按键状态处理、系统时钟更新等功能
 */
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */
  /* 执行按键扫描函数 */
  Key_scan();  
  
  
  /* 检查按键值缓冲区是否有按键值 */
  if(keyvbuff != KNULL)
  {
    /* 设置按键检测标志为真，按键计数器加一 */
    keyjcflag = true;  
    keycnt ++;         
    /* 将当前按键值存入结构体变量 */
    Bkeynow.keyv = keyvbuff;  
  }
 
  /* 检查按键值缓冲区是否为空 */
  else if(keyvbuff == KNULL)
  {
    
    /* 检查按键检测标志 */
    if(keyjcflag)
    {
      
      /* 判断按键持续时间，设置按键状态 */
      if(keycnt > 1000)
        Bkeynow.keystatu = Klongdown;    /* 长按状态 */
      else 
        Bkeynow.keystatu = Kdown;              /* 短按状态 */
      /* 清除按键检测标志 */
      keyjcflag = false;  
    }
    /* 重置按键计数器 */
    keycnt = 0; 
  }
  
  /* 设置系统时钟正常标志，系统时间计数器加一，1ms定时计数器加一 */
  sysclkokflag = true;  
  systimecnt++;        
  sys1SITcnt++;
	
  /* 处理1s定时标志 */
	if(sysclk1SITflag == false)
		if(sys1SITcnt >= 1000)
		{
			/* 设置1秒定时标志，并重置计数器 */
			sysclk1SITflag = true;
			sys1SITcnt = 0;
		}
  
  /* 处理200ms定时任务 */
  if(systimecnt == 200)
  {
    LED0_T();            /* 切换LED0状态 */
    systimecnt = 0; 
  }
  /* USER CODE END SysTick_IRQn 0 */
  /* 增加HAL库的tick计数 */
  HAL_IncTick();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32F4xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f4xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles EXTI line0 interrupt.
  */
void EXTI0_IRQHandler(void)
{
  /* USER CODE BEGIN EXTI0_IRQn 0 */

  /* USER CODE END EXTI0_IRQn 0 */
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
  /* USER CODE BEGIN EXTI0_IRQn 1 */

  /* USER CODE END EXTI0_IRQn 1 */
}

/**
  * @brief This function handles USART2 global interrupt.
  */
void USART2_IRQHandler(void)
{
  /* USER CODE BEGIN USART2_IRQn 0 */

  /* USER CODE END USART2_IRQn 0 */
  HAL_UART_IRQHandler(&huart2);
  /* USER CODE BEGIN USART2_IRQn 1 */

  /* USER CODE END USART2_IRQn 1 */
}

/**
  * @brief This function handles RTC alarms A and B interrupt through EXTI line 17.
  */
void RTC_Alarm_IRQHandler(void)
{
  /* USER CODE BEGIN RTC_Alarm_IRQn 0 */

  /* USER CODE END RTC_Alarm_IRQn 0 */
  HAL_RTC_AlarmIRQHandler(&hrtc);
  /* USER CODE BEGIN RTC_Alarm_IRQn 1 */

  /* USER CODE END RTC_Alarm_IRQn 1 */
}

/* USER CODE BEGIN 1 */
/**
 * @brief UART接收完成回调函数
 * @param huart UART句柄指针
 * @note 当UART接收到数据时，此函数会被自动调用
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  // 判断是否为语音模块UART
  if(huart == &VOICE_UARTHAND)
	{
    // 获取语音命令指针
		Voice_RXCMD_t* pVoicecmd = &Voice_rx.Voicecmd;
    // 根据接收到的缓冲区值执行不同的命令
			switch(Voice_rx.VoiceRxBuff)
			{
				case CMD_OPENLED:*pVoicecmd = Openled;break;
				case CMD_CLOSELED:*pVoicecmd = Closeled;break;
				case CMD_ADDLED:*pVoicecmd = Addled;break;
				case CMD_SUBLED:*pVoicecmd = Subled;break;
				case CMD_COOLTONELED:*pVoicecmd = Cooltoneled;break;
				case CMD_WARMTONELED:*pVoicecmd = Warmtoneled;break;
				case CMD_CANDWTONELED:*pVoicecmd = CANDwtoneled;break;
				case CMD_OPENLEDAUTO:*pVoicecmd = OpenLedauto;break;
				case CMD_CLOSELEDAUTO:*pVoicecmd = CMD_CLOSELEDAUTO;break;
				default:*pVoicecmd = VoicecmdNull;
			}
		Voice_rx.VoiceRX_dataRXok_flag = true;
		HAL_UART_Receive_IT(&VOICE_UARTHAND,&Voice_rx.VoiceRxBuff,1);
	}
}

/**
 * @brief  GPIO外部中断回调函数
 * @param  GPIO_Pin: 触发中断的GPIO引脚
 * @retval 无
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  // 判断是否为特定引脚(GDKG_Pin)的中断触发
  if(GPIO_Pin == GDKG_Pin)
	{
    // 读取引脚电平状态
		if(HAL_GPIO_ReadPin(GDKG_GPIO_Port,GDKG_Pin))
      // 如果引脚为高电平，关闭LED
			LED_power_vol_ctl(LED_off);
		else
      // 如果引脚为低电平，打开LED
			LED_power_vol_ctl(LED_on);
	}
}

/* USER CODE END 1 */
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
