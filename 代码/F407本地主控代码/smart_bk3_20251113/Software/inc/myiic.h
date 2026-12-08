/**
 ****************************************************************************************************
 * @file        myiic.h
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2021-10-23
 * @brief       IIC 驱动代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 探索者 F407开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 * 修改说明
 * V1.0 20211023
 * 第一次发布
 *
 ****************************************************************************************************
 */
 
#ifndef __MYIIC_H
#define __MYIIC_H

#include "main.h"
													
typedef enum
{
	sda_read,
	sda_write
}Myiic_sda_mode_t;

typedef struct
{
	uint16_t sck_gpio_pin;
	GPIO_TypeDef* sck_gpio_port;
	uint16_t sda_gpio_pin;
	GPIO_TypeDef* sda_gpio_port;
}Myiic_pin_t;
									

/* IIC所有操作函数 */
void iic_init(Myiic_pin_t myiic);          /* 初始化IIC的IO口 */
void iic_start(Myiic_pin_t myiic);          /* 发送IIC开始信号 */
void iic_stop(Myiic_pin_t myiic);           /* 发送IIC停止信号 */
void iic_ack(Myiic_pin_t myiic);             /* IIC发送ACK信号 */
void iic_nack(Myiic_pin_t myiic);           /* IIC不发送ACK信号 */
uint8_t iic_wait_ack(Myiic_pin_t myiic);     /* IIC等待ACK信号 */
void iic_send_byte(Myiic_pin_t myiic,uint8_t data);/* IIC发送一个字节 */
uint8_t iic_read_byte(Myiic_pin_t myiic);/* IIC读取一个字节 */

#endif

