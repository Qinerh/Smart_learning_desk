/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "LEDcontrol.h"
#include "Key.h"
#include "Voice.h"
#include "BH1750.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
bool sysclkokflag = false;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/**
 * @brief 功能测试1ms周期执行的主功能函数，用于处理按键事件并控制LED的各种状�?
 * @note 该函数�?�常由定时器中断或系统调度器�?1毫秒调用�?次，实现按键响应的实时�??
 */
void logictest_mainfunction1ms(void)
{
		uint16_t gz_v;
    // 处理Bkey1按键事件（假设为功能键，用于切换LED�?关或色温�?
    if(Bkeynow.keyv == Bkey1)
    {
        // 当Bkey1处于"按下"状�?�（短按�?
        if(Bkeynow.keystatu == Kdown)
        {
            // 切换LED�?关状态：若当前关闭则打开，若当前打开则关�?
            if(LED.LED_ctl == LED_off)
                LED_power_vol_ctl(LED_on);  // 打开LED
            else if(LED.LED_ctl == LED_on)
                LED_power_vol_ctl(LED_off); // 关闭LED
            
            // 重置按键状�?�和按键值，避免重复响应同一按键事件
            Bkeynow.keystatu = Kup;    // 标记按键�?"释放"状�??
            Bkeynow.keyv = KNULL;      // 清除当前按键�?
        }
        // 当Bkey1处于"长按"状�??
        else if(Bkeynow.keystatu == Klongdown)
        {
            // 切换LED色温：若当前为冷色调则切换为暖色调，反之亦然
            if(LED.LED_tone == LED_Cool_tone)
                LED_tone_set(LED_warm_tone);  // 设置为暖色调
            else if(LED.LED_tone == LED_warm_tone)
                LED_tone_set(LED_Cool_tone);  // 设置为冷色调
            
            // 重置按键状�?�和按键值，避免重复响应同一按键事件
            Bkeynow.keystatu = Kup;    // 标记按键�?"释放"状�??
            Bkeynow.keyv = KNULL;      // 清除当前按键�?
        }   
    }
    // 处理Bkey0按键事件（假设为亮度增加键）
    else if(Bkeynow.keyv == Bkey0)
    {
        // 将LED亮度�?+1并设置新亮度（LED.LED_power_v为当前亮度变量）
        LED_power_vol_set(LED.LED_power_v += LED_POWER_STEP_V);
        // 延迟100ms，用于按键防抖（避免短时间内多次触发亮度增加�?
        HAL_Delay(100);
        // 重置按键状�?�和按键值，避免重复响应
        Bkeynow.keystatu = Kup;
        Bkeynow.keyv = KNULL;
    }
    // 处理Bkey2按键事件（假设为亮度减少键）
    else if(Bkeynow.keyv == Bkey2)
    {
        // 将LED亮度�?-1并设置新亮度（LED.LED_power_v为当前亮度变量）
        LED_power_vol_set(LED.LED_power_v -= LED_POWER_STEP_V);
        // 延迟100ms，用于按键防抖（避免短时间内多次触发亮度减少�?
        HAL_Delay(100);
        // 重置按键状�?�和按键值，避免重复响应
        Bkeynow.keystatu = Kup;
        Bkeynow.keyv = KNULL;
    }
		
		Voice_RXCMD_t Voicecmd;
		
		if(Voice_rx.VoiceRX_dataRXok_flag == true)
		{
			Voicecmd = Voice_rx.Voicecmd;
			switch(Voicecmd)
			{
				case Openled:
				{
					LED_power_vol_ctl(LED_on);
				}
				break;
				case Closeled:
				{
					LED_power_vol_ctl(LED_off);
				}
				break;
				case Addled:
				{
					LED_power_vol_set(LED.LED_power_v += LED_POWER_STEP_V);
				}
				break;
				case Subled:
				{
					LED_power_vol_set(LED.LED_power_v -= LED_POWER_STEP_V);
				}
				break;
				case Warmtoneled:
				{
					 LED_tone_set(LED_warm_tone);
				}
				break;
				case Cooltoneled:
				{
					 LED_tone_set(LED_Cool_tone);
				}
				break;
				case CANDwtoneled:
				{
					 LED_tone_set(LED_CandW_tone);
				}
				break;
				default:;
			}
			Voice_rx.VoiceRX_dataRXok_flag = false;
			Voice_rx.VoiceRX_executed_flag = true;
			Voice_rx.Voicecmd = VoicecmdNull;
			Voice_rx.VoiceRxBuff = VoicecmdNull;
		}

		if(BH1750_ok_flag == true)
		{
			bh_data_read();
			BH1750_ok_flag = false;
		}
}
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
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_TIM6_Init();
  /* USER CODE BEGIN 2 */
	LED_init();
	Voice_Init();
	BH1750_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		
		if(sysclkokflag)
		{
			logictest_mainfunction1ms();  //1ms进程
			sysclkokflag = false; //清标�?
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

#ifdef  USE_FULL_ASSERT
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
