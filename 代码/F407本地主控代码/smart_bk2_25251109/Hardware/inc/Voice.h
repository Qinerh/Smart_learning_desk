#ifndef __VOICE_H
#define __VOICE_H

#include "main.h"
#include "usart.h"

#define VOICE_UARTHAND huart2

#define CMD_OPENLED 0x01
#define CMD_CLOSELED 0x02
#define CMD_ADDLED 0x03
#define CMD_SUBLED 0x04
#define CMD_WARMTONELED 0x05
#define CMD_COOLTONELED 0x06
#define CMD_CANDWTONELED 0x07

typedef enum
{
	VoicecmdNull,
	Openled,
	Closeled,
	Addled,
	Subled,
	Warmtoneled,
	Cooltoneled,
	CANDwtoneled
}Voice_RXCMD_t;

typedef struct
{
	bool VoiceRX_executed_flag;
	bool VoiceRX_dataRXok_flag;
	uint8_t VoiceRxBuff;
	Voice_RXCMD_t Voicecmd;
}Voice_rx_t;

extern Voice_rx_t Voice_rx;

Voice_RXCMD_t rx_data_scan_zs(void);
void Voice_Init(void);

#endif __VOICE_H