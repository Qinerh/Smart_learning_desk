#include "RobotArm.h"

Arm_servo_t Bottom_servo;
Arm_servo_t	Middle_servo;
Arm_servo_t	Gripper_servo;

/**
 * @brief 初始化舵机配置
 * @details 该函数用于初始化三个舵机（底座舵机、中间舵机和夹爪舵机）的定时器和通道配置
 */
void Servo_Init(void)
{

    /* 底座舵机初始化配置 */
	Bottom_servo.servo_timhand = htim2;    // 设置底座舵机定时器为htim2
	Bottom_servo.servo_timch = TIM_CHANNEL_1;  // 设置底座舵机通道为TIM通道1
	Bottom_servo.angle_type = angle_180;       // 设置底座舵机角度类型为180度


    
    /* 中间舵机初始化配置 */
	Middle_servo.servo_timhand = htim2;    // 设置中间舵机定时器为htim2
	Middle_servo.servo_timch = TIM_CHANNEL_3;  // 设置中间舵机通道为TIM通道3
	Middle_servo.angle_type = angle_180;       // 设置中间舵机角度类型为180度
	

    
    /* 夹爪舵机初始化配置 */
	Gripper_servo.servo_timhand = htim2;   // 设置夹爪舵机定时器为htim2
	Gripper_servo.servo_timch = TIM_CHANNEL_4; // 设置夹爪舵机通道为TIM通道4
	Gripper_servo.angle_type = angle_180;      // 设置夹爪舵机角度类型为180度
	
	Servo_angle_set(&Bottom_servo,90);
	Servo_angle_set(&Middle_servo,90);
	Servo_angle_set(&Gripper_servo,90);
	
	Servo_Enable(&Bottom_servo);
	HAL_Delay(1000);
	Servo_Enable(&Middle_servo);
	HAL_Delay(1000);
	Servo_Enable(&Gripper_servo);
//	Servo_Enable(&Middle_servo);
//	Servo_Enable(&Gripper_servo);
}

void Servo_Enable(Arm_servo_t * servo)
{
	HAL_TIM_PWM_Start(&servo->servo_timhand,servo->servo_timch);
}

void Servo_Disable(Arm_servo_t * servo)
{
	HAL_TIM_PWM_Stop(&servo->servo_timhand,servo->servo_timch);
}

void Servo_duty_set(Arm_servo_t * servo,float duty)
{
	if(duty > 100) duty = 100;
	else if(duty < 0) duty = 0;
	
	uint16_t ccr = (uint16_t)(TIM2->ARR * duty);
	__HAL_TIM_SetCompare(&servo->servo_timhand,servo->servo_timch,ccr);
}

void Servo_angle_set(Arm_servo_t * servo,float angle)
{
	if(angle > 180) angle = 180;
	else if(angle < 0) angle = 0;
	
	uint16_t data = 	(uint16_t)(angle * SERVO_ANGLE_CCR + SERVO_CCR_DIFF);
		__HAL_TIM_SetCompare(&servo->servo_timhand,servo->servo_timch,data);
	servo->angledata = data;
	servo->angle = angle;
}
