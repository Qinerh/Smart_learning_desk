#include "key.h"  // 包含按键模块头文件，获取按键相关枚举、结构体及宏定义

/**
 * 全局按键状态结构体实例初始化
 * 初始状态：无按键，按键状态为释放（Kup）
 */
key_t Bkeynow = {KNULL,Kup};

/**
 * 按键值缓冲区变量初始化
 * 初始状态：无按键值
 */
Keyvalue_t keyvbuff = KNULL;

/**
 * @brief 按键扫描函数
 * @return Keyvalue_t 扫描到的按键值（Bkey0/Bkey1/Bkey2/KNULL）
 * @details 通过读取按键引脚电平判断按键状态（假设按键按下时引脚为低电平RESET）
 *          若按键按下（引脚为RESET），则将对应按键值存入keyvbuff；无按键按下时keyvbuff为KNULL
 */
Keyvalue_t Key_scan(void)
{
    // 若BKEY0引脚为低电平（按键按下），则缓冲区存储Bkey0
    if(BKEY0_R == RESET)
        keyvbuff = Bkey0;
    // 若BKEY1引脚为低电平（按键按下），则缓冲区存储Bkey1
    else if(BKEY1_R == RESET)
        keyvbuff = Bkey1;
    // 若BKEY2引脚为低电平（按键按下），则缓冲区存储Bkey2
    else if(BKEY2_R == RESET)
        keyvbuff = Bkey2;
    // 无按键按下时，缓冲区存储无按键标识KNULL
    else
        keyvbuff = KNULL;
	return keyvbuff;
}