#include "InterDef.h"
#include "MTF-01.h"
#include "STEPER.h"

MTF MTFx;

uint8_t Flag=0;

float prevData=0;
float prevDataB=0;

static unsigned char ucRxBuffer3[250];
static unsigned char ucRxCnt3 = 0;	

float kalmanFilter_A(float inData)
{
 
  static float p=0.004, q=0.01, r=10.1, kGain=12;
    p = p+q;
    kGain = p/(p+r);
 
    inData = prevData+(kGain*(inData-prevData));
    p = (1-kGain)*p;
 
    prevData = inData;
 
    return inData;
	
}

float kalmanFilter_B(float inData)
{
	
  static float p=0.01, q=0.005, r=0.9, kGain=12;
    p = p+q;
    kGain = p/(p+r);
    inData = prevDataB+(kGain*(inData-prevDataB));
    p = (1-kGain)*p;
    prevDataB = inData;
    return inData;
	
}

void Get_MTF(MTF * MTFXX)
{
	if(MTFXX->Tof_status)
	{
		STP_CAR.Alt_c = MTFXX->Distance / 10.0;
		// STP_CAR.Alt_c = kalmanFilter_B(MTFXX->Distance / 10.0);
	}
	if(MTFXX->Flow_status)
	{
		// STP_CAR.Px = STP_CAR.Alt_c / 100.0 * MTFXX->Flow_x;
		STP_CAR.Px = kalmanFilter_A(STP_CAR.Alt_c / 100.0 * MTFXX->Flow_x);

		// STP_CAR.Py = -1 * STP_CAR.Alt_c / 100.0 * MTFXX->Flow_y;
		STP_CAR.Py = -1 * kalmanFilter_B(STP_CAR.Alt_c / 100.0 * MTFXX->Flow_y);
	}

}

void MTF_01_Handle(uint8_t UART_MTF_01_Byte)
{

	ucRxBuffer3[ucRxCnt3++] = UART_MTF_01_Byte;//i++表示先赋值后加一
		
	if (ucRxBuffer3[0]!=0x00) //数据头不对，则重新开始寻找0xfe数据头
	{
		ucRxCnt3=0;
		return;
	}

	switch (ucRxBuffer3[1])
	{
		case 0x51:
			if (ucRxCnt3<22) //上传pid
			{return;}//数据不满5个，则返回包括0xaf一共有5个数据
			else //满了
			{
				memcpy(&MTFx,&ucRxBuffer3[4],20);
				Get_MTF(&MTFx);
				ucRxCnt3=0; 
				ucRxBuffer3[1]=0xff;
			}
			
			break;
	}
	
}
