#ifndef __DRV_SERVO_H
#define __DRV_SERVO_H

/**************************************** Includes ****************************************/
/*  */
#include "main.h"
#include "tim.h"
#include "InterDef.h"
/*  */
#include <stdio.h>

/************************************** Inter Define **************************************/
/*  */
#define DISH_R											6.0f
#define DISH_G									  	135.0f
#define DISH_B									  	248.0f
/*  */
#define YT_OUT									  	170.5f
#define YT_OUT_R								  	154.0f
#define YT_OUT_L								  	186.0f
#define YT_OFF										  10.0f // 5.0f ???
#define YT_C_OUT_R									129.0f
#define YT_C_OUT_G									170.5f
#define YT_C_OUT_B									209.5f
/*  */
#define CLAW_ON											38.0f
#define CLAW_OFF										2.0f
#define CLAW_CON										16.0f

/***************************************** Struct *****************************************/
/*  */
typedef struct
{

	TIM_HandleTypeDef *htim;

	uint32_t           PWM_CHx;
	
	float 					 	 Target;
	
	float		 					 Angle_Value;
	
	uint16_t		 			 Angle_Count;

}drv_Servo_HandleTypeDef;

/**************************************** Function ****************************************/
/*  */
void drv_Servo_Init(void);
/*  */
void drv_Servo_Angle_Control(drv_Servo_HandleTypeDef *Handle, float Angle);
/*  */
void Servo_Dish(float Angle);
/*  */
void Servo_YT(float Angle);
/*  */
void Servo_Claw(float Angle);

/************************************ Public Variables ************************************/
/*  */
extern drv_Servo_HandleTypeDef drv_Servo_1, drv_Servo_2, drv_Servo_3, drv_Servo_4;
extern float Dish_Color[3];
extern float YT_Pos[3];


#endif
