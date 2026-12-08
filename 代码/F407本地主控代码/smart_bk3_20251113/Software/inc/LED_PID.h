#ifndef __LED_PID_H
#define __LED_PID_H

#include "main.h"
#include "LEDcontrol.h"
#include "BH1750.h"

#define INITTARGET_LUX 80

typedef struct {
    float Kp;               // 比老系数
    float Ki;               // 积分系数
    float Kd;               // 微分系数
    float target;           // 目标值
    float last_error;       // 上次误差
    float integral;         // 积分项
    float integral_limit;   // 积分限幅
    float output_min;       // 输出最小
    float output_max;       // 输出最大
} PID_HandleTypeDef;

extern PID_HandleTypeDef pid_illumination;

void PID_Init(void);
float PID_Compute(float current);

#endif