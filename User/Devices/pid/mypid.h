#ifndef __MYPID_H__
#define __MYPID_H__

#include <stdint.h>
#include "protocol.h"
#include "InterDef.h"
#include "stm32f4xx_hal.h"
#include "Fuzzy.h"

typedef struct
{
	
    float Kp;
    float Ki;
    float Kd;
	
    float i_max;
    float out_max;
    float out_min;
	
    float i_term;
	
		float error;
    float last_error;
		float Last_Target;
	
		uint16_t Count;
		uint8_t Flag;
	
}PID_Controller;

typedef struct
{

	PID_Controller pid;
	
	float Target;

	float Actual;
	
	float Output;

}Device_PID_t;

void PID_Init(PID_Controller* pid, float Kp, float Ki, float Kd, float i_max, float out_max, float out_min);

float PID_Calculate(PID_Controller* pid, float setpoint, float measured);
						 
float Pos_PID_Calculate(PID_Controller* pid, float setpoint, float measured);

extern Device_PID_t imu_pid;
extern Device_PID_t Pos_x_pid;
extern Device_PID_t Pos_y_pid;
extern Device_PID_t MTF_01_Px_pid;
extern Device_PID_t MTF_01_Py_pid;
extern Device_PID_t Vel_x_pid;
extern Device_PID_t Vel_y_pid;

#endif						 

