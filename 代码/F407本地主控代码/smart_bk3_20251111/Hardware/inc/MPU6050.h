#ifndef __MPU6050_H
#define __MPU6050_H

#include "main.h"

/* MPU6050寄存器写入函数 */
/* 参数: RegAddress - 寄存器地址, Data - 要写入的数据 */
void MPU6050_WriteReg(uint8_t RegAddress, uint8_t Data);
/* MPU6050寄存器读取函数 */
/* 参数: RegAddress - 寄存器地址 */
/* 返回值: 读取到的数据 */
uint8_t MPU6050_ReadReg(uint8_t RegAddress);

/* MPU6050数据结构体定义 */
typedef struct
{
	float AX;    // X轴加速度
	float AY;    // Y轴加速度
	float AZ;    // Z轴加速度
	float GX;    // X轴角速度
	float GY;    // Y轴角速度
	float GZ;    // Z轴角速度
	float yaw;   // 偏航角
	float roll;  // 横滚角
	float pitch; // 俯仰角
}mpu6050_data_t;

/* MPU6050数据结构体变量声明 */
extern mpu6050_data_t mpu6050data;

/* MPU6050初始化函数 */
void MPU6050_Init(void);
/* 获取MPU6050设备ID函数 */
/* 返回值: 设备ID */
uint8_t MPU6050_GetID(void);
/* 获取MPU6050传感器数据函数 */
/* 参数: data - 指向存储数据的结构体指针 */
void MPU6050_GetData(mpu6050_data_t * data);

#endif
