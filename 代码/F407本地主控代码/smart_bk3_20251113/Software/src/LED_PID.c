#include "LED_PID.h"

PID_HandleTypeDef pid_illumination;

void PID_Init(void) 
{
    
    pid_illumination.Kp = 0.02f;        
    pid_illumination.Ki = 0.005f;
    pid_illumination.Kd = 0.01f;       
    pid_illumination.target = INITTARGET_LUX;
    pid_illumination.last_error = 0.0f;
    pid_illumination.integral = 0.0f;
    pid_illumination.integral_limit = 5.0f; 
    pid_illumination.output_min = LED_POWER_V_MIN;  
    pid_illumination.output_max = LED_POWER_V_MAX;  
}

float PID_Compute(float current)
{
    
    float error = pid_illumination.target - current;
    
    
    float proportional = pid_illumination.Kp * error;
    
    
    pid_illumination.integral += pid_illumination.Ki * error;
    if (pid_illumination.integral > pid_illumination.integral_limit) {
        pid_illumination.integral = pid_illumination.integral_limit;
    } else if (pid_illumination.integral < -pid_illumination.integral_limit) {
        pid_illumination.integral = -pid_illumination.integral_limit;
    }
    
    
    float derivative = pid_illumination.Kd * (error - pid_illumination.last_error);
    pid_illumination.last_error = error;
    
    
    float output = proportional + pid_illumination.integral + derivative;
    
    
    if (output > pid_illumination.output_max) {
        output = pid_illumination.output_max;
    } else if (output < pid_illumination.output_min) {
        output = pid_illumination.output_min;
    }
    
    return output;
}
