#ifndef __VOICE_H          // 防止头文件被重复包含的宏定义
#define __VOICE_H

#include "main.h"         // 包含主头文件
#include "usart.h"        // 包含串口通信相关的头文件

#define VOICE_UARTHAND huart2    // 定义语音模块使用的串口句柄为huart2



// 定义语音控制命令的宏
#define CMD_OPENLED 0x01         // 开灯命令
#define CMD_CLOSELED 0x02        // 关灯命令
#define CMD_ADDLED 0x03          // 增加亮度命令
#define CMD_SUBLED 0x04          // 降低亮度命令
#define CMD_WARMTONELED 0x05     // 暖色调命令
#define CMD_COOLTONELED 0x06     // 冷色调命令
#define CMD_CANDWTONELED 0x07    // 暖冷色调切换命令
#define CMD_OPENLEDAUTO 0x08     // 自动开灯命令
#define CMD_CLOSELEDAUTO 0x09    // 自动关灯命令

// 定义语音接收命令枚举类型
typedef enum
{
	VoicecmdNull,        // 无命令
	Openled,            // 开灯命令
	Closeled,           // 关灯命令
	Addled,             // 增加亮度命令
	Subled,             // 降低亮度命令
	Warmtoneled,        // 暖色调命令
	Cooltoneled,        // 冷色调命令
	CANDwtoneled,       // 暖冷色调切换命令
	OpenLedauto,        // 自动开灯命令
	CloseLedauto        // 自动关灯命令
}Voice_RXCMD_t;

// 定义语音接收数据结构体
typedef struct
{
	bool VoiceRX_executed_flag;    // 命令执行完成标志
	bool VoiceRX_dataRXok_flag;    // 数据接收完成标志
	uint8_t VoiceRxBuff;           // 接收数据缓冲区
	Voice_RXCMD_t Voicecmd;        // 当前接收到的命令
}Voice_rx_t;

extern Voice_rx_t Voice_rx;        // 声明语音接收数据结构体变量



// 函数声明
Voice_RXCMD_t rx_data_scan_zs(void);  // 接收数据扫描函数
void Voice_Init(void);                // 语音模块初始化函数

#endif __VOICE_H                     // 结束头文件包含