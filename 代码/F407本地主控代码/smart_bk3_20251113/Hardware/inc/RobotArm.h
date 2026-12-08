#ifndef __ROBOTARM_H
#define __ROBOTARM_H

#include "main.h"
#include "tim.h"

#define SERVO_CCR_DIFF (0.5f/20.0f)*TIM2->ARR
#define SERVO_ANGLE_CCR (((2.5f-0.5f)/20.0f)*TIM2->ARR)/180.0f

typedef enum
{
	angle_270,
	angle_180
}Servo_angle_type_t;

typedef struct
{
	TIM_HandleTypeDef servo_timhand;
	uint32_t servo_timch;
	Servo_angle_type_t angle_type;
	float angle;
	uint16_t angledata;
	float initial_angle;
	float maxlimit_angle;
	float minlimit_angle;
}Arm_servo_t;

extern Arm_servo_t Bottom_servo;
extern Arm_servo_t	Middle_servo;
extern Arm_servo_t	Gripper_servo;

void Servo_Init(void);
void Servo_Enable(Arm_servo_t * servo);
void Servo_Disable(Arm_servo_t * servo);
void Servo_angle_set(Arm_servo_t * servo,float angle);

#endif