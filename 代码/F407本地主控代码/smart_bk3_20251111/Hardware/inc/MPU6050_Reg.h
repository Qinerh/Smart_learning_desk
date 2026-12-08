#ifndef __MPU6050_REG_H
#define __MPU6050_REG_H



/* MPU6050配置寄存器地址定义 */
#define	MPU6050_SMPLRT_DIV		0x19    // 采样率分频寄存器地址
#define	MPU6050_CONFIG			0x1A    // 配置寄存器地址
#define	MPU6050_GYRO_CONFIG		0x1B    // 陀螺仪配置寄存器地址
#define	MPU6050_ACCEL_CONFIG	0x1C    // 加速度计配置寄存器地址



/* MPU6050传感器数据寄存器地址定义 */
#define	MPU6050_ACCEL_XOUT_H	0x3B    // 加速度计X轴高8位数据寄存器地址
#define	MPU6050_ACCEL_XOUT_L	0x3C    // 加速度计X轴低8位数据寄存器地址
#define	MPU6050_ACCEL_YOUT_H	0x3D    // 加速度计Y轴高8位数据寄存器地址
#define	MPU6050_ACCEL_YOUT_L	0x3E    // 加速度计Y轴低8位数据寄存器地址
#define	MPU6050_ACCEL_ZOUT_H	0x3F    // 加速度计Z轴高8位数据寄存器地址
#define	MPU6050_ACCEL_ZOUT_L	0x40    // 加速度计Z轴低8位数据寄存器地址
#define	MPU6050_TEMP_OUT_H		0x41    // 温度数据高8位寄存器地址
#define	MPU6050_TEMP_OUT_L		0x42    // 温度数据低8位寄存器地址
#define	MPU6050_GYRO_XOUT_H		0x43    // 陀螺仪X轴高8位数据寄存器地址
#define	MPU6050_GYRO_XOUT_L		0x44    // 陀螺仪X轴低8位数据寄存器地址
#define	MPU6050_GYRO_YOUT_H		0x45    // 陀螺仪Y轴高8位数据寄存器地址
#define	MPU6050_GYRO_YOUT_L		0x46    // 陀螺仪Y轴低8位数据寄存器地址
#define	MPU6050_GYRO_ZOUT_H		0x47    // 陀螺仪Z轴高8位数据寄存器地址
#define	MPU6050_GYRO_ZOUT_L		0x48    // 陀螺仪Z轴低8位数据寄存器地址



/* MPU6050电源管理和设备ID寄存器地址定义 */
#define	MPU6050_PWR_MGMT_1		0x6B    // 电源管理寄存器1地址
#define	MPU6050_PWR_MGMT_2		0x6C    // 电源管理寄存器2地址
#define	MPU6050_WHO_AM_I		0x75    // 设备ID寄存器地址

#endif
