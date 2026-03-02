#include "mypid.h"

Device_PID_t imu_pid;
Device_PID_t Pos_x_pid;
Device_PID_t Pos_y_pid;
Device_PID_t Vel_x_pid;
Device_PID_t Vel_y_pid;
Device_PID_t MTF_01_Px_pid;
Device_PID_t MTF_01_Py_pid;

void PID_Init(PID_Controller* pid, float Kp, float Ki, float Kd, float i_max, float out_max, float out_min) 
{

	pid->Kp = Kp;
	pid->Ki = Ki;
	pid->Kd = Kd;
	pid->i_max = i_max;
	pid->out_max = out_max;
	pid->out_min = out_min;
	pid->i_term = 0.0f;
	pid->last_error = 0.0f;
	pid->Flag = 0;

}


float Pos_PID_Calculate(PID_Controller* pid, float setpoint, float measured)
{

	if(pid->Last_Target != setpoint)
	{
		pid->Last_Target = setpoint;
		pid->i_term=0;
		pid->Count = 0;
	}

	float error = setpoint - measured;
	
	pid->error = error;
	
	float P=0;

	P = pid->Kp * error;
	pid->Count++;
	pid->i_term += error * pid->Ki;
	
	if(pid->i_term > pid->i_max)
	{
		pid->i_term = pid->i_max;
	}
	else if(pid->i_term < -pid->i_max)
	{
		pid->i_term = -pid->i_max;
	}
	float I = pid->i_term;
	
	float D = pid->Kd * (error - pid->last_error);
	pid->last_error = error;

	float output = P + I + D;
	
	if(output > pid->out_max)
	{
		output = pid->out_max;
	}
	else if(output < pid->out_min)
	{
		output = pid->out_min;
	}

	if(pid->Count < 50 && !(pid->Flag))
	{
		output = output * (0.2 * pid->Count);
	}

	// rt_kprintf("%d\n",(int)error);
  rt_kprintf("P:%d I:%d D:%d\n",(int)P,(int)I,(int)D);
	
	return output;
}



float PID_Calculate(PID_Controller* pid, float setpoint, float measured)
{
    
	float error = setpoint - measured;
		
	if(error<0.1&&error>-0.1) error=0.0;
	
	pid->error = error;
	
	float Fuzzy_E =Normalization(error,90);

	float Fuzzy_EC =Normalization(error - pid->last_error,180);

	float det_p = De_Fuzzy(Fuzzy_EC,Fuzzy_E,Table_I);
	float det_i = De_Fuzzy(Fuzzy_EC,Fuzzy_E,Table_I);
	float det_d = De_Fuzzy(Fuzzy_EC,Fuzzy_E,Table_D);

	float P = (pid->Kp*det_p) * error;
	
	pid->i_term += error * (pid->Ki*det_i);
	
	if (pid->i_term > pid->i_max)
	{
		pid->i_term = pid->i_max;
	}
	else if (pid->i_term < -pid->i_max)
	{
		pid->i_term = -pid->i_max;
	}
	float I = pid->i_term;
	
	float D = (pid->Kd*det_d) * (error - pid->last_error);
	pid->last_error = error;
	
	float output = P + I + D;
	
	if (output > pid->out_max)
	{
		output = pid->out_max;
	}
	else if (output < pid->out_min)
	{
		output = pid->out_min;
	}

	return output;
}
