#ifndef __MTF_01_H
#define __MTF_01_H

#include "InterDef.h"

typedef struct //光流传感器结构体
{
	u32    Timestamp;
	u32    Distance;
	u8     Strength;
	u8  	 Precision;
	u8  	 Tof_status;
	u8  	 Reserved_1;
	short  Flow_x;
	short  Flow_y;
	u8  	 Quality;
	u8		 Flow_status;
	u16    Reserved_2;
}MTF;

float kalmanFilter_A(float inData);
float kalmanFilter_B(float inData);
void Get_MTF(MTF * MTFXX);
void MTF_01_Handle(uint8_t UART_MTF_01_Byte);

#endif
