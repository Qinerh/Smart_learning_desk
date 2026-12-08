#include "LEDcontrol.h"  // 包含LED控制模块头文件，获取宏定义、枚举及函数声明

/**
 * 全局LED状态结构体实例
 * 用于存储并同步LED当前的开关状态、输出电压、色调模式等信息
 */
LED_statu_t LED;


/**
 * @brief LED初始化函数
 * @details 初始化LED的默认状态，并调用相关函数应用初始设置
 *          初始状态：关闭状态、输出电压为最小值、色调为冷色调
 */
void LED_init(void)
{
    // 初始化LED开关状态为关闭
    LED.LED_ctl = LED_off;
    // 初始化LED输出电压为最小允许值（17.5V）
    LED.LED_power_v = LED_POWER_V_MIN;
    // 初始化LED色调为冷色调
    LED.LED_tone = LED_Cool_tone;
    
    // 应用初始电压设置
    LED_power_vol_set(LED.LED_power_v);
    // 应用初始开关状态设置
    LED_power_vol_ctl(LED.LED_ctl);
    // 应用初始色调设置
    LED_tone_set(LED.LED_tone);
}

/**
 * @brief 设置LED的色调模式（冷色调/暖色调）
 * @param tone 目标色调状态（LED_Cool_tone：冷色调；LED_warm_tone：暖色调）
 * @details 通过控制继电器1和继电器2的通断切换色调，同时更新全局LED状态
 *          继电器控制逻辑：低电平有效（0表示导通，1表示断开）
 */
void LED_tone_set(LED_tone_statu_t tone)
{
    if(tone == LED_Cool_tone)  // 若目标为冷色调
    {
        RELAY1CTL(1);  // 继电器1断开（高电平）
        RELAY2CTL(0);  // 继电器2导通（低电平）—— 冷色调对应电路工作
        LED.LED_tone = LED_Cool_tone;  // 更新全局状态为冷色调
    }
    else if(tone == LED_warm_tone)  // 若目标为暖色调
    {
        RELAY1CTL(0);  // 继电器1导通（低电平）—— 暖色调对应电路工作
        RELAY2CTL(1);  // 继电器2断开（高电平）
        LED.LED_tone = LED_warm_tone;  // 更新全局状态为暖色调
    }
		else if(tone == LED_CandW_tone)
		{
        RELAY1CTL(0);  
        RELAY2CTL(0);  
        LED.LED_tone = LED_CandW_tone;  
    }
}


/**
 * @brief 控制LED的开关状态
 * @param statu 目标开关状态（LED_on：开启；LED_off：关闭）
 * @details 通过串口发送预设指令（":wo1"开启/:wo0关闭）控制开关，同时更新全局LED状态
 *          USART_PRINTF_FLAG置1用于使能串口打印功能（视系统设计而定）
 */
void LED_power_vol_ctl(LED_ctl_statu_t statu)
{
    USART_PRINTF_FLAG = 1;  // 使能串口打印标志（用于允许printf输出）
    
    if(statu == LED_on)  // 若目标为开启LED
    {
        printf(":wo1\r\n");  // 发送开启指令（协议约定格式）
        LED.LED_ctl = LED_on;  // 更新全局状态为开启
    }
    else if(statu == LED_off)  // 若目标为关闭LED
    {
        printf(":wo0\r\n");  // 发送关闭指令（协议约定格式）
        LED.LED_ctl = LED_off;  // 更新全局状态为关闭
    }
}

/**
 * @brief 设置LED的电源输出电压
 * @param v 目标电压值（浮点型，范围被限制在[17.5V, 19.0V]）
 * @details 1. 先对输入电压进行限幅，确保不超过上下限
 *          2. 将电压值格式化为特定字符串（格式：":wuXXYY\r\n"，XX为两位整数，YY为两位小数）
 *          3. 通过LED_POWER_UARTHAND（USART1）发送格式化后的电压指令
 */
//设置LED电源输出电压
void LED_power_vol_set(float v)
{
    // 电压限幅处理：超过最大值则取最大值，低于最小值则取最小值
    if(v > LED_POWER_V_MAX) v = LED_POWER_V_MAX;
    else if(v < LED_POWER_V_MIN) v = LED_POWER_V_MIN;
    
    LED.LED_power_v = v;  // 更新全局LED输出电压值
    
    char result[9] = {0};  // 存储格式化后的指令（固定9字节）
    result[0] = ':';       // 指令起始符
    result[1] = 'w';       // 电压设置指令标识
    result[2] = 'u';       // 电压设置指令标识
    
    // 分离电压的整数部分和小数部分
    int integer_part = (int)v;               // 提取整数部分（如18.5→18）
    int decimal_part = (int)((v - integer_part) * 100 + 0.5);  // 提取两位小数（如18.5→50，+0.5实现四舍五入）
    
    // 将整数和小数部分格式化为4位字符串（不足两位补0，如18.5→"1850"）
    char num_str[5];
    sprintf(num_str, "%02d%02d", integer_part % 100, decimal_part % 100);  // 取模100确保不超过两位
    
    // 将4位数字字符串复制到指令的第3-6位
    memcpy(&result[3], num_str, 4);
    
    // 指令结束符（回车+换行）
    result[7] = '\r';
    result[8] = '\n';

    // 通过USART1发送电压指令，数据长度9字节，超时时间0xFFFF（等待发送完成）
    HAL_UART_Transmit(&LED_POWER_UARTHAND, (uint8_t*)result, 9, 0xffff);
}

/**
 * @brief 发送预设的电压相关指令
 * @return HAL_StatusTypeDef 发送状态（HAL_OK：发送成功；其他值：发送失败）
 * @details 发送SEND_CMD宏定义的指令（":ru\r\n"），通过LED_POWER_UARTHAND（USART1）传输
 */
HAL_StatusTypeDef SendVoltageCmd(void)
{
    // 发送SEND_CMD指令，长度为字符串实际长度，超时时间UART_TIMEOUT（2000ms）
    return HAL_UART_Transmit(&LED_POWER_UARTHAND, (uint8_t *)SEND_CMD, strlen(SEND_CMD), UART_TIMEOUT);
}