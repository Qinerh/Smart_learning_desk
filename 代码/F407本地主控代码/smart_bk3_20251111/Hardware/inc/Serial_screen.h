#ifndef __SERIAL_SCREEN_H
#define __SERIAL_SCREEN_H

#include "main.h"
#include "usart.h"

/* 串口句柄定义 */
#define SCREEN_UARTHAND huart4

/* 页面ID定义 */
#define PAGE1_ID 0x0052
/* 命令定义 */
#define WRITE_TEXT_CMD 0xB110


/* 页面1各功能ID定义 */
#define PAGE1_RUNTIME_ID 0x1010      // 运行时间ID
#define PAGE1_SETTIME_ID 0x1020      // 设置时间ID
#define PAGE1_RAMIANINGTIME_ID 0x1030 // 剩余时间ID



/* 缓冲区大小定义 */
#define SCREEN_TXBUFF_SIZE 32         // 发送缓冲区大小
#define SCREEN_RXBUFF_SIZE 512        // 接收缓冲区大小

void To_screen_send_data(uint16_t pageid,uint16_t kjid,uint16_t cmd,uint8_t* data,uint8_t datalen);

#endif