/**************************************** Includes ****************************************/
/*  */
#include "drv_Servo.h"

/************************************ Public Variables ************************************/
/*  */
drv_Servo_HandleTypeDef drv_Servo_1, drv_Servo_2, drv_Servo_3, drv_Servo_4;

/**************************************** Function ****************************************/
/*  */
void drv_Servo_Init(void)
{

	/*  */
	drv_Servo_1.htim 				= SEV_1_TIM;
	drv_Servo_1.PWM_CHx 		= SEV_1_PWM_CHx;
	drv_Servo_1.Angle_Value = 0.0f;

	/*  */
	drv_Servo_2.htim 				= SEV_2_TIM;
	drv_Servo_2.PWM_CHx 		= SEV_2_PWM_CHx;
	drv_Servo_2.Angle_Value = 0.0f;
	
	/*  */
	drv_Servo_3.htim 				= SEV_3_TIM;
	drv_Servo_3.PWM_CHx 		= SEV_3_PWM_CHx;
	drv_Servo_3.Angle_Value = 0.0f;

	/*  */
	drv_Servo_4.htim 				= SEV_4_TIM;
	drv_Servo_4.PWM_CHx 		= SEV_4_PWM_CHx;
	drv_Servo_4.Angle_Value = 0.0f;
	
	/*  */
	HAL_TIM_PWM_Start(drv_Servo_1.htim, drv_Servo_1.PWM_CHx);
	HAL_TIM_PWM_Start(drv_Servo_2.htim, drv_Servo_2.PWM_CHx);
	HAL_TIM_PWM_Start(drv_Servo_3.htim, drv_Servo_3.PWM_CHx);
	HAL_TIM_PWM_Start(drv_Servo_4.htim, drv_Servo_4.PWM_CHx);

	/*  */
	drv_Servo_Angle_Control(&drv_Servo_1,  6.0f * 180.0f / 270.0f);
	drv_Servo_Angle_Control(&drv_Servo_2, 12.0f * 180.0f / 270.0f);
	// drv_Servo_Angle_Control(&drv_Servo_3, 90.0f);
	drv_Servo_Angle_Control(&drv_Servo_4, 0.0f);

}
/**************************************** Function ****************************************/
/*  */
void drv_Servo_Angle_Control(drv_Servo_HandleTypeDef *Handle, float Angle)
{

	/*  */
	Handle->Angle_Value = Angle;
	
	/*  */
	__HAL_TIM_SetCompare(Handle->htim, Handle->PWM_CHx, (uint32_t)(Angle * 200 / 180) + 50);

}
/**************************************** Function ****************************************/
/*  */
