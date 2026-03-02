/**************************************** Includes ****************************************/
/*  */
#include "drv_Servo.h"

/************************************ Public Variables ************************************/
/*  */
float Dish_Color[3] = {DISH_R, DISH_G, DISH_B};
float YT_Pos[3] = {YT_OUT, YT_OUT_L, YT_OUT_R};

/**************************************** Function ****************************************/
/*  */
void Servo_Dish(float Angle)
{

	drv_Servo_Angle_Control(&drv_Servo_1, Angle * 180.0f / 270.0f);

}
/**************************************** Function ****************************************/
/*  */
void Servo_YT(float Angle)
{

	drv_Servo_Angle_Control(&drv_Servo_2, Angle * 180.0f / 270.0f);

}
/**************************************** Function ****************************************/
/*  */
void Servo_Claw(float Angle)
{
	
	drv_Servo_Angle_Control(&drv_Servo_4, Angle);

}
/****************************************  Commend ****************************************/
/*  */
void S1(int argc, char**argv)
{

	float Angle;

	if(argc < 2)
	{
		rt_kprintf("Please input'S1 <Angle>'\n");
		
		return;
	}

	sscanf(argv[1], "%f", &Angle);
	
	Servo_Dish(Angle);	

}
/*  */
MSH_CMD_EXPORT(S1, Servo_Dish);
/****************************************  Commend ****************************************/
/*  */
void S2(int argc, char**argv)
{

	float Angle;
	
	if(argc < 2)
	{
		rt_kprintf("Please input'S2 <Angle>'\n");
		
		return;
	}

	sscanf(argv[1], "%f", &Angle);
	
	Servo_YT(Angle);	

}
/*  */
MSH_CMD_EXPORT(S2, Servo_YT);
/****************************************  Commend ****************************************/
/*  */
void S3(int argc, char**argv)
{

	float Angle;
	
	if(argc < 2)
	{
		rt_kprintf("Please input'S3 <Angle>'\n");
		
		return;
	}

	sscanf(argv[1], "%f", &Angle);
	
	Servo_Claw(Angle);	

}
/*  */
MSH_CMD_EXPORT(S3, Servo_Claw);
