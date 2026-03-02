#ifndef __WIT_HANDLE_H
#define __WIT_HANDLE_H

#include "InterDef.h"
#include "wit_c_sdk.h"

#define ACC_UPDATE		0x01
#define GYRO_UPDATE		0x02
#define ANGLE_UPDATE	0x04
#define MAG_UPDATE		0x08
#define READ_UPDATE		0x80

typedef struct
{

	float fAcc[3];
	float fGyro[3];
	float fAngle[3];

}Wit_JY901B_t;

static void CmdProcess(void);
static void AutoScanSensor(void);
static void SensorUartSend(uint8_t *p_data, uint32_t uiSize);
static void SensorDataUpdata(uint32_t uiReg, uint32_t uiRegNum);
static void Delayms(uint16_t ucMs);

void JY901B_Init(void);
void JY901B_Read(void);

extern uint8_t JY901_RxBuffer;

#endif
