#ifndef __LEDCONTROL_H
#define __LEDCONTROL_H
/**
 * @file LEDcontrol.h
 * @brief LED控制模块头文件，定义了LED控制相关的宏、枚举、结构体及函数接口
 * @details 该文件用于统一管理LED的开关、亮度（电压）、色温控制，依赖main.h（外设定义）和usart.h（串口通信）
 */

#include "main.h"    // 包含主头文件，提供GPIO端口、引脚等基础硬件定义
#include "usart.h"   // 包含串口头文件，提供UART句柄及通信相关定义


/**
 * @brief 继电器1控制宏（低电平有效）
 * @param x 控制状态：1表示继电器断开（输出高电平），0表示继电器导通（输出低电平）
 * @note 通过操作LED_relay1对应的GPIO引脚实现控制，do-while(0)结构确保宏在条件语句中语法正确
 */
#define RELAY1CTL(x) do{x? \
	HAL_GPIO_WritePin(LED_relay1_GPIO_Port,LED_relay1_Pin,GPIO_PIN_SET): \
	HAL_GPIO_WritePin(LED_relay1_GPIO_Port,LED_relay1_Pin,GPIO_PIN_RESET); \
}while(0)

/**
 * @brief 继电器2控制宏（低电平有效）
 * @param x 控制状态：1表示继电器断开（输出高电平），0表示继电器导通（输出低电平）
 * @note 功能同RELAY1CTL，对应LED_relay2的GPIO引脚控制
 */
#define RELAY2CTL(x) do{x? \
	HAL_GPIO_WritePin(LED_relay2_GPIO_Port,LED_relay2_Pin,GPIO_PIN_SET): \
	HAL_GPIO_WritePin(LED_relay2_GPIO_Port,LED_relay2_Pin,GPIO_PIN_RESET); \
}while(0)


/**
 * @brief LED电源控制使用的UART句柄
 * @note 绑定到huart1（USART1），用于发送电压调节等控制指令
 */
#define LED_POWER_UARTHAND huart1

/**
 * @brief 预设的串口发送指令
 * @note 指令格式为":ru\r\n"，具体功能由通信协议定义（如查询状态等）
 */
#define SEND_CMD ":ru\r\n"  

/**
 * @brief 串口接收响应的前缀标识
 * @note 用于识别有效响应数据，前缀为"#ru"
 */
#define RESPONSE_PREFIX "#ru"  

/**
 * @brief 串口接收缓冲区大小
 * @note 定义为16字节，用于临时存储串口接收到的数据
 */
#define RX_BUF_SIZE 16        

/**
 * @brief 串口通信超时时间（单位：毫秒）
 * @note 用于UART发送/接收函数的超时判断，此处设置为2000ms
 */
#define UART_TIMEOUT 2000                 

/**
 * @brief 电压指令中的有效数字位数
 * @note 定义为4位，用于电压值的解析或格式化（如整数部分+小数部分共4位）
 */
#define VALID_DIGITS 4     

/**
 * @brief LED电源输出电压上限
 * @note 限制LED电源输出的最大电压为19.0V
 */
#define LED_POWER_V_MAX 19.0f 	
/**
 * @brief LED电源输出电压下限
 * @note 限制LED电源输出的最小电压为17.5V
 */
#define LED_POWER_V_MIN 17.5f	

// LED电源输出电压的调节步长（单位：伏）
// 用于控制每次亮度调节时的电压变化量，此处设置为0.1V，即每次按键增减亮度时，电压按0.1V的幅度变化
#define LED_POWER_STEP_V 0.1f


/**
 * @brief LED色调状态枚举
 * @details 定义LED支持的两种色调模式
 */
typedef enum
{
	LED_Cool_tone,   // 冷色调模式
	LED_warm_tone,    // 暖色调模式
	LED_CandW_tone
}LED_tone_statu_t;		

/**
 * @brief LED开关状态枚举
 * @details 定义LED的两种工作状态
 */
typedef enum
{
	LED_off,   // LED关闭状态
	LED_on     // LED开启状态
}LED_ctl_statu_t;		

/**
 * @brief LED状态结构体
 * @details 用于存储LED当前的所有状态信息，供控制函数读取和修改
 */
typedef struct
{
	LED_tone_statu_t LED_tone;   // 当前色调状态（冷色调/暖色调）
	LED_ctl_statu_t LED_ctl;     // 当前开关状态（关闭/开启）
	float LED_power_v;           // 当前电源输出电压值（单位：V）
}LED_statu_t;

/**
 * @brief 全局LED状态变量声明
 * @note 该变量在.c文件中定义，用于全局保存和同步LED的状态信息
 */
extern LED_statu_t LED;

/**
 * @brief 控制LED的开关状态
 * @param statu 目标开关状态（LED_on表示开启，LED_off表示关闭）
 */
void LED_power_vol_ctl(LED_ctl_statu_t statu);

/**
 * @brief 设置LED的电源输出电压
 * @param v 目标电压值（实际输出会被限制在[LED_POWER_V_MIN, LED_POWER_V_MAX]范围内）
 */
void LED_power_vol_set(float v);

/**
 * @brief 设置LED的色调模式
 * @param tone 目标色调（LED_Cool_tone为冷色调，LED_warm_tone为暖色调）
 */
void LED_tone_set(LED_tone_statu_t tone);

/**
 * @brief 初始化LED相关状态和硬件
 * @note 初始化后LED默认处于关闭状态，电压为最小值（17.5V），色调为冷色调
 */
void LED_init(void);

#endif