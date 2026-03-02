#include "Wit_Handle.h"
#include "oled.h"
#include "mypid.h"

uint8_t JY901_RxBuffer;

Wit_JY901B_t JY901B_Date;
static volatile char s_cDataUpdate = 0, s_cCmd = 0xff;
const uint32_t c_uiBaud[10] = {0, 4800, 9600, 19200, 38400, 57600, 115200, 230400, 460800, 921600};

void JY901B_Init(void)
{

		WitInit(WIT_PROTOCOL_NORMAL, 0x50);
		WitSerialWriteRegister(SensorUartSend);
		WitRegisterCallBack(SensorDataUpdata);
		WitDelayMsRegister(Delayms);

		HAL_UART_Receive_IT(JY901B_USART, &JY901_RxBuffer, 1);

		rt_thread_mdelay(100);

}

// MSH_CMD_EXPORT(JY901B_Init, JY901B_Init);

void JY901B_Read(void)
{

	if(s_cDataUpdate)
	{
		for(uint8_t i = 0; i < 3; i++)
		{
			JY901B_Date.fAcc[i] = sReg[AX+i] / 32768.0f * 16.0f;
			JY901B_Date.fGyro[i] = sReg[GX+i] / 32768.0f * 2000.0f;
			JY901B_Date.fAngle[i] = sReg[Roll+i] / 32768.0f * 180.0f;
		}

		if(s_cDataUpdate & ACC_UPDATE) s_cDataUpdate &= ~ACC_UPDATE;

		if(s_cDataUpdate & GYRO_UPDATE) s_cDataUpdate &= ~GYRO_UPDATE;
		
		if(s_cDataUpdate & ANGLE_UPDATE) s_cDataUpdate &= ~ANGLE_UPDATE;
		
		if(s_cDataUpdate & MAG_UPDATE) s_cDataUpdate &= ~MAG_UPDATE;
	}

	// rt_kprintf("%d\r\n", (int)(JY901B_Date.fAngle[2] * 1000));		//z角度
	
	STP_CAR.Yaw_Gyro = JY901B_Date.fGyro[2]; 

	STP_CAR.Now_Yaw = JY901B_Date.fAngle[2] > 0 ? JY901B_Date.fAngle[2] : 360.0f + JY901B_Date.fAngle[2];
	
	if(STP_CAR.Now_Yaw == 360.0f) STP_CAR.Now_Yaw = 0.0f;
	
	imu_pid.Actual = JY901B_Date.fAngle[2];
	
}

// MSH_CMD_EXPORT(JY901B_Read, JY901B_Read);

static void SensorUartSend(uint8_t *p_data, uint32_t uiSize)
{
	
	HAL_UART_Transmit(JY901B_USART, p_data, uiSize, 999);

}

static void Delayms(uint16_t ucMs)
{

	rt_thread_mdelay(ucMs);

}

static void SensorDataUpdata(uint32_t uiReg, uint32_t uiRegNum)
{

	int i;

	for(i = 0; i < uiRegNum; i++)
	{
		switch(uiReg)
		{
			case AZ:
							s_cDataUpdate |= ACC_UPDATE;
							break;
			case GZ:
							s_cDataUpdate |= GYRO_UPDATE;
							break;
			case HZ:
							s_cDataUpdate |= MAG_UPDATE;
							break;
			case Yaw:
							s_cDataUpdate |= ANGLE_UPDATE;
							break;
			default:
							s_cDataUpdate |= READ_UPDATE;
							break;
		}

		uiReg++;
	}

}
