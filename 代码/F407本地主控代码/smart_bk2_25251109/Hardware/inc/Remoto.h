#ifndef __REMOTO_H
#define __REMOTO_H

#include "main.h"

#define NEC_IR HAL_GPIO_ReadPin(RemotoOUT_GPIO_Port,RemotoOUT_Pin)

uint32_t Infrared_GetTime_H(void);
uint32_t Infrared_GetTime_L(void);

#endif