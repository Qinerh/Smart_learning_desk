#ifndef __BH1750_H
#define __BH1750_H

#include "main.h"

/* BH1750 IIC SDA引脚输出控制宏定义 */
#define BH1750_IIC_SDA_OUT_SET(x) do{x ? \
	 HAL_GPIO_WritePin(BH1750_IIC_SDA_GPIO_Port,BH1750_IIC_SDA_Pin,GPIO_PIN_SET): \
	 HAL_GPIO_WritePin(BH1750_IIC_SDA_GPIO_Port,BH1750_IIC_SDA_Pin,GPIO_PIN_RESET); \
					}while(0)

/* BH1750 IIC SCK引脚输出控制宏定义 */
#define BH1750_IIC_SCK_OUT_SET(x) do{x ? \
	 HAL_GPIO_WritePin(BH1750_IIC_SCK_GPIO_Port,BH1750_IIC_SCK_Pin,GPIO_PIN_SET): \
	 HAL_GPIO_WritePin(BH1750_IIC_SCK_GPIO_Port,BH1750_IIC_SCK_Pin,GPIO_PIN_RESET); \
					}while(0)

/* BH1750 IIC SDA引脚输入读取宏定义 */
#define BH1750_IIC_SDA_IN HAL_GPIO_ReadPin(BH1750_IIC_SDA_GPIO_Port,BH1750_IIC_SDA_Pin)
/* BH1750设备地址定义 */
#define ADDR 0x23//0100011
#define uchar unsigned char 


#define BHAddWrite     0x46      //从机地址+最后写方向位
#define BHAddRead      0x47      //从机地址+最后读方向位
#define BHPowDown      0x00      //关闭模块
#define BHPowOn        0x01      //打开模块等待测量指令
#define BHReset        0x07      //重置数据寄存器值在PowerOn模式下有效
#define BHModeH1       0x10      //高分辨率 单位1lx 测量时间120ms
#define BHModeH2       0x11      //高分辨率模式2 单位0.5lx 测量时间120ms
#define BHModeL        0x13      //低分辨率 单位4lx 测量时间16ms
#define BHSigModeH     0x20      //一次高分辨率 测量 测量后模块转到 PowerDown模式
#define BHSigModeH2    0x21      //同上类似
#define BHSigModeL     0x23      // 上类似

/**
 * @brief 向BH1750传感器写入单个寄存器地址
 * @param REG_Address 要写入的寄存器地址
 */
void Single_Write_BH1750(uchar REG_Address);
/**
 * @brief BH1750传感器初始化函数
 */
void BH1750_Init(void);
/**
 * @brief 向BH1750传感器发送数据命令
 * @param command 要发送的命令
 */
void bh_data_send(uint8_t command);
/**
 * @brief 从BH1750传感器读取数据
 * @return 返回读取到的16位数据
 */
uint16_t bh_data_read(void);

/**
 * @brief BH1750自动测量控制枚举
 * 包含启用和禁用自动测量两种状态
 */
typedef enum
{
	AUTO_enable,    // 启用自动测量模式
	AUTO_disable    // 禁用自动测量模式
}BH1750_Auto_ctl;

typedef struct
{
	 bool BH1750_ok_flag;
	 uint16_t gzqd_v;
	 BH1750_Auto_ctl auto_ctl;
}BH1750_t;

extern BH1750_t BH1750dev;

//IIC所有操作函数
void BH1750_IIC_Init(void);                //初始化IIC的IO口				 
void BH1750_IIC_Start(void);				//发送IIC开始信号
void BH1750_IIC_Stop(void);	  			//发送IIC停止信号
void BH1750_IIC_Send_Byte(uint8_t txd);			//IIC发送一个字节
uint8_t BH1750_IIC_Read_Byte(unsigned char ack);//IIC读取一个字节
uint8_t BH1750_IIC_Wait_Ack(void); 				//IIC等待ACK信号
void BH1750_IIC_Ack(void);					//IIC发送ACK信号
void BH1750_IIC_NAck(void);				//IIC不发送ACK信号

void BH1750_IIC_Write_One_Byte(uint8_t daddr,uint8_t addr,uint8_t data);
uint8_t BH1750_IIC_Read_One_Byte(uint8_t daddr,uint8_t addr);	

#endif
