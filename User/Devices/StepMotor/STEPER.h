#ifndef __STEPER_H
#define __STEPER_H

#include "stm32f4xx_hal.h"   
#include "Emm_V5.h"

//ÂÖ¾¶D:60mm

#define SD_UP					0
#define SD_DOWM				11200
#define SD_PUT				4000
#define SD_WLP_C			4600
#define SD_WLP_LR			4000
#define SD_DM					6000
#define SD_VIS_WLP		2800
#define SD_VIS_O			8000
#define SD_VIS_ALL		0

#define PH_DIAMETER		5.6f
#define PH_MIN			 -4.0f
#define PH_MAX				10.0f
#define PH_RL					12.0f
#define PH_C_R				5.2f
#define PH_C_G				0.0f
#define PH_C_B				6.0f
#define PH_VIS_ALL		5.0f

typedef enum 
{
      Forward=1, Back=2, Left=3, Right=4, L_Forward=5, L_Back=6, R_Forward=7, R_Back=8,	//Æ½ÒÆ
	    Turn_R_90=9, Turn_L_90=10, Turn_R_180=11, Turn_L_180=12		//Ðý×ª
}Steper_Mode;

typedef struct
{

	float Now_Yaw;
	float Now_THE;
	float Yaw_Gyro;
	
	int32_t STP_Count_Now[4];
	int32_t STP_Count_Last[4];
	int32_t STP_Count_f[4];
	
	int32_t STP_EE_Last[4];

	float Last_EE_Pos_X;
	float Last_EE_Pos_Y;
	float Now_Pos_X;
	float Now_Pos_Y;
	float Now_Pos_Yaw;

	float Now_Pos_X_Ex;
	float Now_Pos_Y_Ex;
	
	float Vel_X;
	float Vel_Y;
	
	float Px;
	float Py;
	float Alt_c;

	float Vel_W[4];
	float Pos_W[4];
	
	float Push_Pos;
	
	int32_t Slide_Pos;	

}STP_CAR_t;

void STP_Pos_Read(uint8_t addr);
void STP_Pos_Read_Handle(uint8_t STP_ReByte);
void STP_Vel_Control(float Vel_W[4]);
void STP_Run_Thread_Create(void);
void STP_Pos_Calculate(void);
void STP_Vel_Calculate(float Vel_X, float Vel_Y);
void STP_Move(float Pos_X, float Pos_Y, float Vel_X, float Vel_Y, bool RaF);
void STP_Pos_Update(float Pos_X, float Pos_Y);
void STP_Slide_Control(int32_t Pos_Z);
void STP_Push_Control(float Pos_Z);
void STP_Circle(float Yaw);

extern STP_CAR_t STP_CAR;
extern uint8_t STP_ReByte;
extern uint8_t STP_ReData[8];
extern int32_t STP_Pos[5];

#endif
