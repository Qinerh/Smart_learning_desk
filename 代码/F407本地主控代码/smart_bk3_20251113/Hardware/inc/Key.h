#ifndef __KEY_H
#define __KEY_H
/**
 * @file key.h
 * @brief 按键控制模块头文件，定义按键相关的枚举、结构体、宏及函数声明
 * @note 依赖main.h提供GPIO端口和引脚的定义，用于实现按键扫描和状态管理
 */

#include "main.h"  // 包含主头文件，提供GPIO端口、引脚等硬件定义


/**
 * @brief 按键值枚举
 * @details 定义系统支持的按键标识，用于区分不同按键
 */
typedef enum
{
	KNULL = 0,  // 无按键（默认值）
	Bkey0 = 1,  // 按键0标识
	Bkey1,      // 按键1标识
	Bkey2       // 按键2标识
}Keyvalue_t;

/**
 * @brief 按键状态枚举
 * @details 定义按键的三种状态，用于描述按键的当前操作
 */
typedef enum
{
	Kup,        // 按键释放状态
	Kdown,      // 按键短按状态
	Klongdown   // 按键长按状态
}Keystatu_t;

/**
 * @brief 按键状态结构体
 * @details 用于存储当前按键的标识和对应的状态信息
 */
typedef struct
{
	Keyvalue_t keyv;    // 当前按键的标识（对应Keyvalue_t枚举）
	Keystatu_t keystatu;// 当前按键的状态（对应Keystatu_t枚举）
}key_t;

/**
 * @brief 全局按键状态变量
 * @note 用于实时存储当前按键的标识和状态，供其他模块读取
 */
extern key_t Bkeynow;

/**
 * @brief 按键值缓冲区变量
 * @note 用于临时存储扫描到的按键值，可能用于防抖或状态过渡
 */
extern Keyvalue_t keyvbuff;


/**
 * @brief 按键0引脚电平读取宏
 * @return GPIO_PinState 按键0引脚的电平状态（GPIO_PIN_SET高电平/GPIO_PIN_RESET低电平）
 * @note 封装了读取BKEY0对应GPIO引脚电平的操作
 */
#define BKEY0_R HAL_GPIO_ReadPin(BKEY0_GPIO_Port,BKEY0_Pin)

/**
 * @brief 按键1引脚电平读取宏
 * @return GPIO_PinState 按键1引脚的电平状态（GPIO_PIN_SET高电平/GPIO_PIN_RESET低电平）
 * @note 封装了读取BKEY1对应GPIO引脚电平的操作
 */
#define BKEY1_R HAL_GPIO_ReadPin(BKEY1_GPIO_Port,BKEY1_Pin)

/**
 * @brief 按键2引脚电平读取宏
 * @return GPIO_PinState 按键2引脚的电平状态（GPIO_PIN_SET高电平/GPIO_PIN_RESET低电平）
 * @note 封装了读取BKEY2对应GPIO引脚的操作
 */
#define BKEY2_R HAL_GPIO_ReadPin(BKEY2_GPIO_Port,BKEY2_Pin)


/**
 * @brief 按键扫描函数
 * @return Keyvalue_t 扫描到的按键标识（KNULL表示无按键）
 * @note 用于周期性扫描按键状态，识别按键按下、释放或长按，并返回对应的按键值
 */
Keyvalue_t Key_scan(void);

#endif