#include "main.h"
#include "STEPER.h"
#include "mypid.h"

STP_CAR_t STP_CAR;

uint8_t STP_ReByte;
uint8_t STP_ReData[8];

int32_t STP_Pos[5];

void Stop(void)
{

	STP_CAR.Vel_X =0;
	STP_CAR.Vel_Y =0;
	STP_Vel_Calculate(0, 0);

}

MSH_CMD_EXPORT(Stop, STP_Stop);

void STP_Pos_Read(uint8_t addr)
{

	rt_mutex_take(STP_Pos_Read_Mutex, RT_WAITING_FOREVER);
	
	Emm_V5_Read_Sys_Params(addr, S_CPOS);
	
	rt_thread_mdelay(1);
	
	rt_mutex_release(STP_Pos_Read_Mutex);

}

void STP_Pos_Read_Handle(uint8_t STP_ReByte)
{

	static bool STP_FrameHeader = false;
	static bool STP_FrameHeader_2 = 0;
	static uint8_t STP_ReData_Count = 0;
	
	if(!STP_FrameHeader)
	{
		if((STP_FrameHeader_2) || (STP_ReByte > 0 && STP_ReByte < 5)) 
		{
			STP_ReData[STP_ReData_Count] = STP_ReByte;
			
			STP_ReData_Count++;
			
			STP_FrameHeader_2 = true;
			
			if(STP_ReByte == 0x36)
			{
				STP_FrameHeader_2 = false;

				STP_FrameHeader = true;

				STP_ReData_Count = 2;
			}
		}
		else
		{
			STP_FrameHeader_2 = false;
				
			STP_FrameHeader = false;
			
			STP_ReData_Count = 0;
			
			// rt_sem_trytake(STP_Pos_Read_Addr_Sem);
				
			// rt_sem_release(STP_Pos_Read_Addr_Sem);
		}
	}

	if(STP_FrameHeader)
	{
		STP_ReData[STP_ReData_Count] = STP_ReByte;

		if(STP_ReData_Count == 2)
		{
			if(STP_ReData[STP_ReData_Count] == 0xEE)
			{
				STP_FrameHeader = false;

				STP_ReData_Count = 0;

				rt_sem_release(STP_Pos_Read_Addr_Sem);
			}
		}

		STP_ReData_Count++;

		if(STP_ReData_Count == 8)
		{
			if(STP_ReData[STP_ReData_Count] == 0x6B)
			{
				STP_Pos[STP_ReData[0] - 1] = (int32_t)(STP_ReData[3] << 24) |
																		 (int32_t)(STP_ReData[4] << 16) |
																		 (int32_t)(STP_ReData[5] << 8)  |
																		 (int32_t)(STP_ReData[6] << 0);

				STP_Pos[STP_ReData[0] - 1] *= (-2 * STP_ReData[2] + 1);

				if(STP_ReData[0] == 4) STP_Pos[STP_ReData[0] - 1] *= -1;
			}

			STP_FrameHeader = false;

			STP_ReData_Count = 0;

			rt_sem_release(STP_Pos_Read_Addr_Sem);
		}
	}

}

void STP_Vel_Control(float Vel_W[4])
{

	for(uint8_t Addr = 1; Addr <= 4; Addr++)
	{
		Emm_V5_Vel_Control(Addr, (Vel_W[Addr - 1] < 0), 
											(uint16_t )((-2 * (Vel_W[Addr - 1] < 0) + 1) * Vel_W[Addr - 1] * 60 / (PI * WHEEL_DIAMETER)), 250, true);		//250

		rt_thread_mdelay(1);
	}

	Emm_V5_Synchronous_motion(0);

	rt_thread_mdelay(5);
	
}

void STP_Vel_Calculate(float Vel_X, float Vel_Y)
{

	STP_CAR.Now_THE = (STP_CAR.Now_Yaw - 360.0f) * PI /180.0f;

	while((STP_CAR.Now_THE >= 2.0f * PI) || (STP_CAR.Now_THE < 0))
	{
		if(STP_CAR.Now_THE >= 2.0f * PI) STP_CAR.Now_THE = STP_CAR.Now_THE - 2.0f * PI;
		if(STP_CAR.Now_THE < 0) STP_CAR.Now_THE = STP_CAR.Now_THE + 2.0f * PI;
	}
	
//	STP_CAR.Vel_W[0] = Vel_X - Vel_Y;
//	STP_CAR.Vel_W[1] = Vel_X + Vel_Y;
//	STP_CAR.Vel_W[2] = Vel_X - Vel_Y;
//	STP_CAR.Vel_W[3] = Vel_X + Vel_Y;

	float Vel_X_Body = Vel_X * arm_cos_f32(STP_CAR.Now_THE) + Vel_Y * arm_sin_f32(STP_CAR.Now_THE);
	float Vel_Y_Body = -Vel_X * arm_sin_f32(STP_CAR.Now_THE) + Vel_Y * arm_cos_f32(STP_CAR.Now_THE);

	STP_CAR.Vel_W[0] = Vel_X_Body - Vel_Y_Body;
	STP_CAR.Vel_W[1] = Vel_X_Body + Vel_Y_Body;
	STP_CAR.Vel_W[2] = Vel_X_Body - Vel_Y_Body;
	STP_CAR.Vel_W[3] = Vel_X_Body + Vel_Y_Body;

}

void STP_Pos_Calculate(void)
{

	float Pos_X_dt, Pos_Y_dt, Pos_Yaw_dt;
	float Pos_X_Ex, Pos_Y_Ex;
	float Pos_X, Pos_Y;

	STP_CAR.Now_THE = (STP_CAR.Now_Yaw - 360.0f) * PI /180.0f;

	while((STP_CAR.Now_THE >= 2.0f * PI) || (STP_CAR.Now_THE < 0))
	{
		if(STP_CAR.Now_THE >= 2.0f * PI) STP_CAR.Now_THE = STP_CAR.Now_THE - 2.0f * PI;
		if(STP_CAR.Now_THE < 0) STP_CAR.Now_THE = STP_CAR.Now_THE + 2.0f * PI;
	}

	Pos_X_dt = ((STP_CAR.STP_Count_f[0] + STP_CAR.STP_Count_f[1]) / (2.0f) ) * WHEEL_DIAMETER * PI / 65536.0f;
	Pos_Y_dt = ((STP_CAR.STP_Count_f[1] - STP_CAR.STP_Count_f[2]) / (2.0f) ) * WHEEL_DIAMETER * PI / 65536.0f;
	Pos_Yaw_dt = (STP_CAR.STP_Count_f[0] - STP_CAR.STP_Count_f[2]) / (2.0f * WHELL_TRACK_CALI);
	
	Pos_X_Ex = ((STP_CAR.STP_Count_Now[0] + STP_CAR.STP_Count_Now[1]) / (2.0f) ) * WHEEL_DIAMETER * PI / 65536.0f;
	Pos_Y_Ex = ((STP_CAR.STP_Count_Now[1] - STP_CAR.STP_Count_Now[2]) / (2.0f) ) * WHEEL_DIAMETER * PI / 65536.0f;

	// rt_kprintf("Pos_X_dt = %d, Pos_Y_dt = %d  ", (int)Pos_X_dt, (int)Pos_Y_dt);

	if(STP_CAR.Now_THE >= 0 && STP_CAR.Now_THE < (PI / 2.0f)) // 第一象限
	{
		Pos_X = Pos_X_dt * arm_cos_f32(STP_CAR.Now_THE) - Pos_Y_dt * arm_sin_f32(STP_CAR.Now_THE);
		Pos_Y = Pos_X_dt * arm_sin_f32(STP_CAR.Now_THE) + Pos_Y_dt * arm_cos_f32(STP_CAR.Now_THE);

		STP_CAR.Now_Pos_X_Ex = Pos_X_Ex * arm_cos_f32(STP_CAR.Now_THE) - Pos_Y_Ex * arm_sin_f32(STP_CAR.Now_THE);
		STP_CAR.Now_Pos_Y_Ex = Pos_X_Ex * arm_sin_f32(STP_CAR.Now_THE) + Pos_Y_Ex * arm_cos_f32(STP_CAR.Now_THE);
	}
	else if(STP_CAR.Now_THE >= (PI / 2.0f) && STP_CAR.Now_THE < PI) // 第二象限
	{
		Pos_X = Pos_X_dt * arm_cos_f32(STP_CAR.Now_THE) - Pos_Y_dt * arm_sin_f32(STP_CAR.Now_THE);
		Pos_Y = Pos_X_dt * arm_sin_f32(STP_CAR.Now_THE) + Pos_Y_dt * arm_cos_f32(STP_CAR.Now_THE);
		
		STP_CAR.Now_Pos_X_Ex = Pos_X_Ex * arm_cos_f32(STP_CAR.Now_THE) - Pos_Y_Ex * arm_sin_f32(STP_CAR.Now_THE);
		STP_CAR.Now_Pos_Y_Ex = Pos_X_Ex * arm_sin_f32(STP_CAR.Now_THE) + Pos_Y_Ex * arm_cos_f32(STP_CAR.Now_THE);
	}
	else if(STP_CAR.Now_THE >= PI && STP_CAR.Now_THE < (3.0f * PI / 2.0f)) // 第三象限
	{
		Pos_X = Pos_X_dt * arm_cos_f32(STP_CAR.Now_THE) - Pos_Y_dt * arm_sin_f32(STP_CAR.Now_THE);
		Pos_Y = Pos_X_dt * arm_sin_f32(STP_CAR.Now_THE) + Pos_Y_dt * arm_cos_f32(STP_CAR.Now_THE);
		
		STP_CAR.Now_Pos_X_Ex = Pos_X_Ex * arm_cos_f32(STP_CAR.Now_THE) - Pos_Y_Ex * arm_sin_f32(STP_CAR.Now_THE);
		STP_CAR.Now_Pos_Y_Ex = Pos_X_Ex * arm_sin_f32(STP_CAR.Now_THE) + Pos_Y_Ex * arm_cos_f32(STP_CAR.Now_THE);
	}
	else if(STP_CAR.Now_THE >= (3.0f * PI / 2.0f) && STP_CAR.Now_THE < (2.0f * PI)) // 第四象限
	{
		Pos_X = Pos_X_dt * arm_cos_f32(STP_CAR.Now_THE) - Pos_Y_dt * arm_sin_f32(STP_CAR.Now_THE);
		Pos_Y = Pos_X_dt * arm_sin_f32(STP_CAR.Now_THE) + Pos_Y_dt * arm_cos_f32(STP_CAR.Now_THE);
		
		STP_CAR.Now_Pos_X_Ex = Pos_X_Ex * arm_cos_f32(STP_CAR.Now_THE) - Pos_Y_Ex * arm_sin_f32(STP_CAR.Now_THE);
		STP_CAR.Now_Pos_Y_Ex = Pos_X_Ex * arm_sin_f32(STP_CAR.Now_THE) + Pos_Y_Ex * arm_cos_f32(STP_CAR.Now_THE);
	}

	STP_CAR.Now_Pos_X += Pos_X;
	STP_CAR.Now_Pos_Y += Pos_Y;
	STP_CAR.Now_Pos_Yaw += Pos_Yaw_dt;

}

void STP_Move(float Pos_X, float Pos_Y, float Vel_X, float Vel_Y, bool RaF)
{
	
	rt_mutex_take(STP_Pos_Read_Mutex, RT_WAITING_FOREVER);
	
	if(RaF == true)
	{
		Pos_x_pid.Target = Pos_X;
		Pos_y_pid.Target = Pos_Y;
	}
	else
	{
		Pos_x_pid.Target = STP_CAR.Now_Pos_X + Pos_X;
		Pos_y_pid.Target = STP_CAR.Now_Pos_Y + Pos_Y;
	}

	STP_CAR.Vel_X = Vel_X;
	STP_CAR.Vel_Y = Vel_Y;
	
	rt_mutex_release(STP_Pos_Read_Mutex);

}

void STP_Pos_Update(float Pos_X, float Pos_Y)
{

	STP_CAR.Now_Pos_X = Pos_X;
	STP_CAR.Now_Pos_Y = Pos_Y;
	
}

void STP_Slide_Control(int32_t Pos_Z)
{

	Emm_V5_Pos_Control(5, (Pos_Z > 0), 450, 0, (-2 * (Pos_Z < 0) + 1) * Pos_Z, 1, 1);

	rt_thread_mdelay(1);

}

void STP_Push_Control(float Pos_Z)
{

	Emm_V5_Pos_Control(7, (Pos_Z > 0), 220, 250, 
										(uint32_t )((-2 * (Pos_Z < 0) + 1) * (Pos_Z / (PI * PH_DIAMETER)) * 3200), 
											true, true);

	rt_thread_mdelay(1);

}

void STP_Circle(float Yaw)
{

	rt_mutex_take(STP_Pos_Read_Mutex, RT_WAITING_FOREVER);
	
	imu_pid.Target = Yaw;

	rt_mutex_release(STP_Pos_Read_Mutex);

}

void P(int argc, char**argv)
{
	
	int Push_Pos;

	if (argc < 2)
	{
			rt_kprintf("Please input'C <server|client>'\n");
			return;
	}

	sscanf(argv[1], "%d", &Push_Pos);
	// sscanf(argv[2], "%d", &Pos_Y);
	
	// if(Slide_Pos == 0) STP_CAR.Slide_Pos = 0;
	// else if(Slide_Pos == 1) STP_CAR.Slide_Pos =  -6600;
	// else if(Slide_Pos == 2) STP_CAR.Slide_Pos = -12700;
	
	STP_CAR.Push_Pos = (float)Push_Pos;
	
}
MSH_CMD_EXPORT(P, STP_Push);

void H(int argc, char**argv)
{
	
	int Slide_Pos;

	if (argc < 2)
	{
			rt_kprintf("Please input'C <server|client>'\n");
			return;
	}

	sscanf(argv[1], "%d", &Slide_Pos);
	// sscanf(argv[2], "%d", &Pos_Y);
	
	// if(Slide_Pos == 0) STP_CAR.Slide_Pos = 0;
	// else if(Slide_Pos == 1) STP_CAR.Slide_Pos =  -6600;
	// else if(Slide_Pos == 2) STP_CAR.Slide_Pos = -12700;
	
	STP_CAR.Slide_Pos = Slide_Pos;
	
}
MSH_CMD_EXPORT(H, STP_Slide);

void HH(int argc, char**argv)
{

	int Slide_Pos;

	if (argc < 2)
	{
			rt_kprintf("Please input'C <server|client>'\n");
			return;
	}

	sscanf(argv[1], "%d", &Slide_Pos);
	// sscanf(argv[2], "%d", &Pos_Y);
	
  STP_CAR.Slide_Pos = Slide_Pos;
	
}

MSH_CMD_EXPORT(HH, STP_Slide);

void E(int argc, char**argv)
{

	int Pos_X;
	int Pos_Y;
	
	if (argc < 2)
	{
			rt_kprintf("Please input'C <server|client>'\n");
			return;
	}

	sscanf(argv[1], "%d", &Pos_X);
	sscanf(argv[2], "%d", &Pos_Y);
		
	STP_Move((float)Pos_X, (float)Pos_Y, 70, 70, 1);
	
}
MSH_CMD_EXPORT(E, STP_Move);

void D(int argc, char**argv)
{

	int Yaw;
	
	if (argc < 2)
	{
			rt_kprintf("Please input'C <server|client>'\n");
			return;
	}

	sscanf(argv[1], "%d", &Yaw);
	
	STP_Circle((float)Yaw);
	
	// STP_Pos_Read_Thread_Create();

}
MSH_CMD_EXPORT(D, STP_Circle);

void F(void)
{

	while(1){
		STP_CAR.Vel_X = 50;
		STP_CAR.Vel_Y = 0;

		rt_thread_mdelay(2000);

		STP_CAR.Vel_X = -50;
		STP_CAR.Vel_Y = 0;
		
		rt_thread_mdelay(2000);
	}
	
}
MSH_CMD_EXPORT(F, F_Circle);

void G(void)
{

	while(1){
		STP_CAR.Vel_X = 0;
		STP_CAR.Vel_Y = 50;

		rt_thread_mdelay(2000);

		STP_CAR.Vel_X = 0;
		STP_CAR.Vel_Y = -50;
		
		rt_thread_mdelay(2000);
	}
	
}

MSH_CMD_EXPORT(G, G_Circle);

void I(int argc, char**argv)
{
	int a;

	if (argc < 2)
	{
			rt_kprintf("Please input'C <server|client>'\n");
			return;
	}

	sscanf(argv[1], "%d", &a);
	
	if(a == 0) 
	{
		uint8_t k230_arr[]={0xAA,0x55,0x01,0xBB,0x55,0xAA};

		HAL_UART_Transmit(VIS_USART, k230_arr, 6,1000);
	}
	else if(a == 1)
	{
		uint8_t k230_arr[]={0xAA,0x55,0x01,0xCC,0x55,0xAA};
		
		HAL_UART_Transmit(VIS_USART, k230_arr, 6,1000);
	}
	else if(a == 2)
	{
		uint8_t k230_arr[]={0xAA,0x55,0x01,0xEE,0x55,0xAA};
		
		HAL_UART_Transmit(VIS_USART, k230_arr, 6,1000);
		
	}
	else if(a == 3)
	{
		uint8_t k230_arr[]={0xAA,0x55,0x01,0xDD,0x55,0xAA};
		
		HAL_UART_Transmit(VIS_USART, k230_arr, 6,1000);

	}
 	
}

MSH_CMD_EXPORT(I, I_K230);

void W(void)
{


	while(1)
	{
	
		STP_CAR.Slide_Pos = -12450;
		
		rt_thread_mdelay(3000);
	
		STP_CAR.Slide_Pos = 0;
		
		rt_thread_mdelay(3000);
	
	}


}

MSH_CMD_EXPORT(W, WWW);
/*  */
void STP_Error_Erase(void)
{

	for(uint8_t i = 0; i < 4; i++) 
	{
		STP_CAR.STP_Count_f[i] = STP_Pos[i] - STP_CAR.STP_EE_Last[i];
		                                      
		STP_CAR.STP_EE_Last[i] = STP_Pos[i];
	}
	
	STP_CAR.Now_Pos_X = STP_CAR.Last_EE_Pos_X;
	STP_CAR.Now_Pos_Y = STP_CAR.Last_EE_Pos_Y;
	
	STP_Pos_Calculate();
	
	STP_CAR.Last_EE_Pos_X = STP_CAR.Now_Pos_X;
	STP_CAR.Last_EE_Pos_Y = STP_CAR.Now_Pos_Y;

}

void EE(void){STP_Error_Erase();}
MSH_CMD_EXPORT(EE, EE);
