#include "Voice.h"

Voice_rx_t Voice_rx;

/**
 * @brief 初始化语音接收模块
 * @note 该函数用于初始化语音接收相关的变量和UART接收中断
 */
void Voice_Init(void)
{
    // 初始化语音命令为0
	Voice_rx.Voicecmd = 0x00;
    // 初始化语音接收缓冲区指针为NULL
	Voice_rx.VoiceRxBuff = NULL;
    // 初始化语音接收数据完成标志为false
	Voice_rx.VoiceRX_dataRXok_flag = false;
    // 初始化语音接收执行标志为false
	Voice_rx.VoiceRX_executed_flag = false;
	
    // 启动UART接收中断，每次接收1个字节
    // 参数：UART句柄、接收缓冲区指针、接收数据长度
	HAL_UART_Receive_IT(&VOICE_UARTHAND,&Voice_rx.VoiceRxBuff ,1);
}

/**
 * @brief 扫描并解析语音接收到的命令数据
 * @return Voice_RXCMD_t 返回解析后的语音命令类型
 */
Voice_RXCMD_t rx_data_scan_zs(void)
{
    // 指向语音命令结构体的指针
	Voice_RXCMD_t* pVoicecmd = &Voice_rx.Voicecmd;
    // 检查UART接收状态是否非忙碌
	if(VOICE_UARTHAND.RxState != HAL_UART_STATE_BUSY_RX)
        // 尝试通过UART接收1个字节，超时时间为0xFFFF
		if(HAL_UART_Receive(&VOICE_UARTHAND,&Voice_rx.VoiceRxBuff,1,0xffff) == HAL_OK)
		{
            // 根据接收到的字节值进行命令解析
			switch(Voice_rx.VoiceRxBuff)
			{
                // 打开LED命令
				case CMD_OPENLED:*pVoicecmd = Openled;break;
                // 关闭LED命令
				case CMD_CLOSELED:*pVoicecmd = Closeled;break;
                // LED亮度增加命令
				case CMD_ADDLED:*pVoicecmd = Addled;break;
                // LED亮度减少命令
				case CMD_SUBLED:*pVoicecmd = Subled;break;
                // LED冷色调命令
				case CMD_COOLTONELED:*pVoicecmd = Cooltoneled;break;
                // LED暖色调命令
				case CMD_WARMTONELED:*pVoicecmd = Warmtoneled;break;
                // LED冷暖混合色调命令
				case CMD_CANDWTONELED:*pVoicecmd = CANDwtoneled;break;
                // 打开LED自动模式命令
				case CMD_OPENLEDAUTO:*pVoicecmd = OpenLedauto;break;
                // 关闭LED自动模式命令
				case CMD_CLOSELEDAUTO:*pVoicecmd = CMD_CLOSELEDAUTO;break;

                // 默认情况，设置为空命令
				default:*pVoicecmd = VoicecmdNull;
			}
            // 设置数据接收完成标志为真
			Voice_rx.VoiceRX_dataRXok_flag = true;
		}
    // 返回解析后的语音命令
		return Voice_rx.Voicecmd;
}