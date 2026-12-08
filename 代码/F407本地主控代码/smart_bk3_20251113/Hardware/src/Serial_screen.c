#include "Serial_screen.h"

void To_screen_send_data(uint16_t pageid,uint16_t kjid,uint16_t cmd,uint8_t* data,uint8_t datalen)
{
	//写text文本例：AA B1 10 00 15 00 01 38 CC 33 C3 3C
	//bit0 帧头
	//bit1:2 命令
	//bit3:4 页面ID
	//bit5:6 控件ID
	//bit7 DATA数据
	//bit9:11 帧尾
	uint8_t databuff[SCREEN_TXBUFF_SIZE] = {0};
	uint16_t total_len = 1+2+2+2+datalen+4;
	
	 if (total_len > SCREEN_TXBUFF_SIZE || (data == NULL && datalen > 0))
        return;
   
	databuff[0] = 0xAA;
	databuff[1] = (cmd >> 8)&0x00FF;
	databuff[2] = cmd & 0x00FF;
	databuff[3] = (pageid >> 8)&0x00FF;
	databuff[4] = pageid & 0x00FF;
	databuff[5] = (kjid >> 8)&0x00FF;
	databuff[6] = kjid & 0x00FF;
	
	memcpy(&databuff[7],data,datalen);
	
	databuff[7+datalen] = 0xCC;
	databuff[7+datalen+1] = 0x33;
	databuff[7+datalen+2] = 0xC3;
	databuff[7+datalen+3] = 0x3C;	
	
	HAL_UART_Transmit(&SCREEN_UARTHAND,databuff,total_len,0xffff);
	
}