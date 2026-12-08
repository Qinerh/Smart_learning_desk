/**
 ****************************************************************************************************
 * @file        myiic.c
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

#include "myiic.h"

extern void delay_us(uint16_t time);
/**
 * @brief       初始化IIC
 * @param       无
 * @retval      无
 */
void iic_init(Myiic_pin_t myiic)
{
    iic_stop(myiic);     /* 停止总线上所有设备 */
}


void iic_sda_mode_set(Myiic_pin_t myiic,Myiic_sda_mode_t sdamode)
{
	GPIO_InitTypeDef GPIO_structIIC_SDA;
	GPIO_structIIC_SDA.Pin = myiic.sda_gpio_pin;
	if(sdamode == sda_read) GPIO_structIIC_SDA.Mode = GPIO_MODE_INPUT;
	else if(sdamode == sda_write) GPIO_structIIC_SDA.Mode = GPIO_MODE_OUTPUT_PP;
	HAL_GPIO_Init(myiic.sda_gpio_port,&GPIO_structIIC_SDA);
}

void iic_sda_write_cmd(Myiic_pin_t myiic,bool cmd)
{
	HAL_GPIO_WritePin(myiic.sda_gpio_port,myiic.sda_gpio_pin,cmd);
}

bool iic_sda_read_cmd(Myiic_pin_t myiic)
{
	return HAL_GPIO_ReadPin(myiic.sda_gpio_port,myiic.sda_gpio_pin);
}

void iic_sck_set(Myiic_pin_t myiic,bool v)
{
	HAL_GPIO_WritePin(myiic.sck_gpio_port,myiic.sck_gpio_pin,v);
}
/**
 * @brief       IIC延时函数,用于控制IIC读写速度
 * @param       无
 * @retval      无
 */
static void iic_delay(void)
{
    delay_us(10);    /* 2us的延时, 读写速度在250Khz以内 */
}

/**
 * @brief       产生IIC起始信号
 * @param       无
 * @retval      无
 */
void iic_start(Myiic_pin_t myiic)
{
		iic_sda_mode_set(myiic,sda_write);
    iic_sda_write_cmd(myiic,1);
    iic_sck_set(myiic,1);
    iic_delay();
    iic_sda_write_cmd(myiic,0);     /* START信号: 当SCL为高时, SDA从高变成低, 表示起始信号 */
    iic_delay();
    iic_sck_set(myiic,0);     /* 钳住I2C总线，准备发送或接收数据 */
}

/**
 * @brief       产生IIC停止信号
 * @param       无
 * @retval      无
 */
void iic_stop(Myiic_pin_t myiic)
{
		iic_sda_mode_set(myiic,sda_write);
    iic_sda_write_cmd(myiic,0);     /* STOP信号: 当SCL为高时, SDA从低变成高, 表示停止信号 */
    iic_sck_set(myiic,1);
    iic_delay();
    iic_sda_write_cmd(myiic,1);     /* 发送I2C总线结束信号 */
    iic_delay();
}

/**
 * @brief       等待应答信号到来
 * @param       无
 * @retval      1，接收应答失败
 *              0，接收应答成功
 */
uint8_t iic_wait_ack(Myiic_pin_t myiic)
{
    uint8_t mcy = 0;

    iic_sck_set(myiic,1);     /* SCL=1, 此时从机可以返回ACK */
    iic_delay();

    if (iic_sda_read_cmd(myiic))    /* 等待应答 */
        mcy = 1;
		else 
				mcy = 0;
		iic_sck_set(myiic,0);
		iic_delay();
		
		return mcy;
}

/**
 * @brief       产生ACK应答
 * @param       无
 * @retval      无
 */
void iic_ack(Myiic_pin_t myiic)
{
		iic_sda_mode_set(myiic,sda_write);
    iic_sda_write_cmd(myiic,0);      /* SCL 0 -> 1 时 SDA = 0,表示应答 */
    iic_delay();
    iic_sck_set(myiic,1);     /* 产生一个时钟 */
    iic_delay();
    iic_sck_set(myiic,0);
    iic_delay();
    iic_sda_write_cmd(myiic,1);       /* 主机释放SDA线 */
    iic_delay();
}

/**
 * @brief       不产生ACK应答
 * @param       无
 * @retval      无
 */
void iic_nack(Myiic_pin_t myiic)
{
		iic_sda_mode_set(myiic,sda_write);
    iic_sda_write_cmd(myiic,1);    /* SCL 0 -> 1  时 SDA = 1,表示不应答 */
    iic_delay();
    iic_sck_set(myiic,1);      /* 产生一个时钟 */
    iic_delay();
    iic_sck_set(myiic,0);
    iic_delay();
}

/**
 * @brief       IIC发送一个字节
 * @param       data: 要发送的数据
 * @retval      无
 */
void iic_send_byte(Myiic_pin_t myiic,uint8_t data)
{
    uint8_t t;
    iic_sda_mode_set(myiic,sda_write);
    for (t = 0; t < 8; t++)
    {
        if(0x80 & data)
					iic_sda_write_cmd(myiic, 1);  
				else
					iic_sda_write_cmd(myiic, 0); 
        iic_delay();
				
				data <<= 1;
				
        iic_sck_set(myiic,1);  // 时钟高电平，数据有效
        iic_delay();
        iic_sck_set(myiic,0);  // 时钟低电平，准备下一位
				iic_delay();
        
    }
    iic_sda_write_cmd(myiic,1);  // 释放SDA
}

/**
 * @brief       IIC读取一个字节
 * @param       ack:  ack=1时，发送ack; ack=0时，发送nack
 * @retval      接收到的数据
 */
uint8_t iic_read_byte(Myiic_pin_t myiic)
{
    uint8_t i, bit, receive = 0;
		iic_sda_write_cmd(myiic,1);
		iic_sda_mode_set(myiic,sda_read);
    for (i = 0; i < 8; i++ )    /* 接收1个字节数据 */
    {
        receive <<= 1;  /* 高位先输出,所以先收到的数据位要左移 */
        iic_sck_set(myiic,1);
        iic_delay();

        if (iic_sda_read_cmd(myiic))
					bit = 0x01;
				else
					bit = 0x00;
				
				receive |= bit;
        
        iic_sck_set(myiic,0);
        iic_delay();
    }

    return receive;
}









