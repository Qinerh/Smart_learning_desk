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
#include "cmsis_os.h"
#include "rtc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "LEDcontrol.h"
#include "Key.h"
#include "Voice.h"
#include "BH1750.h"
#include "Serial_screen.h"
#include "mpu6050.h"
#include "RobotArm.h"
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
// 系统时钟状�?�标志位，用于指示系统时钟是否正�?
bool sysclkokflag = false;
// 系统时钟1SIT标志位，用于指示系统时钟是否处于1SIT模式
bool sysclk1SITflag = false;
// GDKG使能标志位，用于控制GDKG功能的启用状�?
bool GDKGenable_flag = false;
// 运行时间结构体，用于存储当前的时间信�?
RTC_TimeTypeDef Runtime;
// 运行日期结构体，用于存储当前的日期信�?
RTC_DateTypeDef Rundata;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
 * 自动LED控制函数
 * 根据光照传感器自动控制LED灯的状�??
 */
void Autoled_function(void)
{
    // �?查自动控制是否启�?
	if(BH1750dev.auto_ctl == AUTO_enable)
	{
		
        // 此处为自动控制LED的代码块，目前为�?
	}
}




/**
 * @brief 逻辑测试主函数，�?1ms执行�?�?
 * @details 该函数处理按键输入�?�语音控制�?�传感器数据读取和系统时间更�?
 */
void logictest_mainfunction1ms(void)
{
		uint16_t gz_v;  // 定义变量gz_v，但未使�?
    
    // 处理Bkey1按键事件
    if(Bkeynow.keyv == Bkey1)
    {
        
        // 按键按下状�?�处�?
        if(Bkeynow.keystatu == Kdown)
        {
            
            // 根据当前LED状�?�切换开�?
            if(LED.LED_ctl == LED_off)
                LED_power_vol_ctl(LED_on);  // 打开LED
            else if(LED.LED_ctl == LED_on)
                LED_power_vol_ctl(LED_off); // 关闭LED
            
           
            // 重置按键状�??
            Bkeynow.keystatu = Kup;    
            Bkeynow.keyv = KNULL;      
        }
       
        // 按键长按状�?�处�?
        else if(Bkeynow.keystatu == Klongdown)
        {
            
            // 切换LED色温
            if(LED.LED_tone == LED_Cool_tone)
                LED_tone_set(LED_warm_tone);  
            else if(LED.LED_tone == LED_warm_tone)
                LED_tone_set(LED_Cool_tone);  
            
           
            // 重置按键状�??
            Bkeynow.keystatu = Kup;   
            Bkeynow.keyv = KNULL;     
        }   
    }
    
    // 处理Bkey0按键事件（增加亮度）
    else if(Bkeynow.keyv == Bkey0)
    {

        // 增加LED亮度
        LED_power_vol_set(LED.LED_power_v += LED_POWER_STEP_V);
       
        HAL_Delay(100);  // 延时100ms
       
        // 重置按键状�??
        Bkeynow.keystatu = Kup;
        Bkeynow.keyv = KNULL;
    }
    
    // 处理Bkey2按键事件（减小亮度）
    else if(Bkeynow.keyv == Bkey2)
    {
       
        // 减小LED亮度
        LED_power_vol_set(LED.LED_power_v -= LED_POWER_STEP_V);
      
        HAL_Delay(100);  // 延时100ms
        
        // 重置按键状�??
        Bkeynow.keystatu = Kup;
        Bkeynow.keyv = KNULL;
    }
		
    // 语音命令处理
		Voice_RXCMD_t Voicecmd;
		
    // �?查是否有语音命令接收完成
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
				}
				break;
				case CloseLedauto:// 关闭自动模式
				{
					 BH1750dev.auto_ctl = AUTO_disable;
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
		
    // 读取环境光传感器数据
			bh_data_read();
    // 读取MPU6050传感器数�?
			MPU6050_GetData(&mpu6050data);
//			USART_PRINTF_FLAG =5;
//		printf("test:%.2f,%.2f,%.2f\n",mpu6050data.pitch,mpu6050data.roll,mpu6050data.yaw);
    // 每秒更新�?次系统时�?
			if(sysclk1SITflag == true)
			{
        // 获取当前时间和日�?
				HAL_RTC_GetTime(&hrtc,&Runtime,RTC_FORMAT_BIN);
				HAL_RTC_GetDate(&hrtc,&Rundata,RTC_FORMAT_BIN);
				
        // 清除秒标�?
				sysclk1SITflag = false;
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
  MX_UART4_Init();
  MX_RTC_Init();
  MX_UART5_Init();
  MX_TIM2_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
	LED_init();
	Voice_Init();
//	BH1750_Init();
//	MPU6050_Init();
//	Servo_Init();
	GDKGenable_flag = true;
//	char testdata[] = "1212155555";
//	To_screen_send_data(PAGE1_ID,PAGE1_RUNTIME_ID,WRITE_TEXT_CMD,(uint8_t*)testdata,sizeof(testdata));
//	
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();  /* Call init function for freertos objects (in freertos.c) */
  MX_FREERTOS_Init();
  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		
		if(sysclkokflag)
		{
			logictest_mainfunction1ms();  
			sysclkokflag = false; 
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE|RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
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
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM7 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM7) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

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
