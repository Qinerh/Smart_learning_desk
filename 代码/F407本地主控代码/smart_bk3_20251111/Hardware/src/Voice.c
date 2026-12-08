#include "Voice.h"

Voice_rx_t Voice_rx;

void Voice_Init(void)
{
	Voice_rx.Voicecmd = 0x00;
	Voice_rx.VoiceRxBuff = NULL;
	Voice_rx.VoiceRX_dataRXok_flag = false;
	Voice_rx.VoiceRX_executed_flag = false;
	
	HAL_UART_Receive_IT(&VOICE_UARTHAND,&Voice_rx.VoiceRxBuff ,1);
}

Voice_RXCMD_t rx_data_scan_zs(void)
{
	Voice_RXCMD_t* pVoicecmd = &Voice_rx.Voicecmd;
	if(VOICE_UARTHAND.RxState != HAL_UART_STATE_BUSY_RX)
		if(HAL_UART_Receive(&VOICE_UARTHAND,&Voice_rx.VoiceRxBuff,1,0xffff) == HAL_OK)
		{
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
		}
		return Voice_rx.Voicecmd;
}