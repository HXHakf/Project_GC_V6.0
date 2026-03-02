#include "STEPER.h"
#include "main.h"
#include "User_Semaphore.h"
#include "oled.h"
#include "mypid.h"

extern uint8_t STP_ReByte;
extern uint8_t STP_ReData[8];
extern int32_t STP_Pos[5];

static rt_thread_t STP_Pos_Read_tid = RT_NULL;
static rt_thread_t STP_Check_tid = RT_NULL;
static rt_thread_t STP_Run_tid = RT_NULL;

void STP_Check_Thread_Create(void);

/****************************************  ****************************************/
/* */
static void STP_Pos_Read_Thread(void *parameter)
{

	// rt_err_t STP_Pos_Read_Addr_Sem_Result;

	rt_kprintf("get in STP_Pos_Read thread\n");

	while (1)
	{
		rt_mutex_take(STP_Pos_Read_Mutex, RT_WAITING_FOREVER);

		rt_sem_release(STP_Pos_Read_Addr_Sem);
		
		__HAL_UART_FLUSH_DRREGISTER(SPT_USART);
		
		for(uint8_t addr = 1; addr <= 5; addr++)
		{
			rt_thread_mdelay(5);

			if(rt_sem_take(STP_Pos_Read_Addr_Sem, 2) != RT_EOK)
			{
				addr--;
				
				 __HAL_UART_DISABLE_IT(&huart2, UART_IT_RXNE);
				
				 while (__HAL_UART_GET_FLAG(&huart2, UART_FLAG_RXNE)) {
        (void)huart2.Instance->DR; // 读取并丢弃接收数据
    }
				__HAL_UART_ENABLE_IT(&huart2, UART_IT_RXNE);
				
				// rt_kprintf("Pos_Error\n");
								
				break;
			}

			HAL_UART_Receive_IT(SPT_USART, STP_ReData, 8);

			STP_Pos_Read(addr);
		}

		// for(uint8_t addr = 1; addr <= 4; addr++) rt_kprintf("STP%d_Pos_Read : %d\n", addr, STP_Pos[addr - 1]);

		rt_sem_take(STP_Pos_Read_Addr_Sem, 2);

		rt_mutex_release(STP_Pos_Read_Mutex);

		for(uint8_t i = 0; i < 4; i++)
		{
			STP_CAR.STP_Count_Last[i] = STP_CAR.STP_Count_Now[i];

			STP_CAR.STP_Count_Now[i] = STP_Pos[i];

			STP_CAR.STP_Count_f[i] = STP_CAR.STP_Count_Now[i] - STP_CAR.STP_Count_Last[i];

		//	rt_kprintf("STP_Pos[%d] = %d  ", i, STP_Pos[i]);
		}
		
		rt_kprintf("\n");

		STP_Pos_Calculate();

	  rt_kprintf("Pos_X = %d, Pos_Y = %d\n", (int)STP_CAR.Now_Pos_X*100, (int)STP_CAR.Now_Pos_Y*100);
		
		 // rt_kprintf("Z: %d \r\n", (int)imu_pid.Actual*100);
		
		// rt_kprintf(Pos);

		//rt_kprintf("xout:%d,yout:%d",(int)Pos_x_pid.Output*100,(int)Pos_y_pid.Output*100);
		
		rt_thread_mdelay(10);
	}

}
/* */
void STP_Pos_Read_Thread_Create(void)
{

	STP_Pos_Read_tid = rt_thread_create("STP_Pos_Read_Thread",
																		STP_Pos_Read_Thread, RT_NULL,
																		THREAD_STACK_SIZE,
																		THREAD_PRIORITY - 5, THREAD_TIMESLICE);

	if (STP_Pos_Read_tid != RT_NULL) rt_thread_startup(STP_Pos_Read_tid);
	else rt_kprintf("STP_Pos_Read_Thread create fail\n");

	return ;

}
/* */
// MSH_CMD_EXPORT(STP_Pos_Read_Thread_Create, STP_Pos_Read_Thread_Create thread);

/****************************************  ****************************************/
/* */
static void STP_Run_Thread(void *parameter)
{
	
	float Vel_W[4];

	rt_kprintf("get in STP_Run thread\r\n");
	//IMU pid

	////LUNZI D=80
   PID_Init(&(imu_pid.pid), 2.0f, 0.02f, 0.3f, 1.0f, 55.0f, -55.0f);

////LUNZI D=97
//   PID_Init(&(imu_pid.pid), 1.8f, 0.01f, 0.5f, 1.0f, 70.0f, -70.0f);

	//position pid

	//LUNZI D=80	//快速
	PID_Init(&(Pos_x_pid.pid), 0.65f, 0.2f,0.0f, 0.2f, 25.0f, -25.0f);
	PID_Init(&(Pos_y_pid.pid), 0.5f, 0.1f,0.0f, 0.2f, 20.0f, -20.0f);
	//慢
	// PID_Init(&(Pos_x_pid.pid), 1.0f, 0.1f, 0.0f, 1.0f, 10.0f, -10.0f);
	// PID_Init(&(Pos_y_pid.pid), 1.0f, 0.1f,0.0f, 1.0f, 10.0f, -10.0f);
	
	//LUNZI D=97
//	 PID_Init(&(Pos_x_pid.pid), 0.4f, 0.1f,0.0f, 0.2f, 30.0f, -30.0f);
//	 PID_Init(&(Pos_y_pid.pid), 0.4f, 0.1f,0.0f, 0.2f, 30.0f, -30.0f);

//PID_Init(&(Pos_x_pid.pid), 0.0f, 0.00f,0.0f, 0.0f, 30.0f, -30.0f);
//PID_Init(&(Pos_y_pid.pid), 0.0f, 0.0f,0.0f, 0.1f, 30.0f, -30.0f);

	// PID_Init(&(MTF_01_Px_pid.pid), 1.44f, 0.078f, 0.0f, 1.0f, 90.0f, -90.0f);
	// PID_Init(&(MTF_01_Py_pid.pid), 1.44f, 0.078f, 0.0f, 1.0f, 90.0f, -90.0f);

	while(1)
	{
		rt_mutex_take(STP_Pos_Read_Mutex, RT_WAITING_FOREVER);

		Pos_x_pid.Actual = STP_CAR.Now_Pos_X;
		Pos_y_pid.Actual = STP_CAR.Now_Pos_Y;

		MTF_01_Px_pid.Actual = STP_CAR.Px;
		MTF_01_Py_pid.Actual = STP_CAR.Py;

		while((imu_pid.Target - imu_pid.Actual > 180.0f) || (imu_pid.Target - imu_pid.Actual < -180.0f))
		{
			if(imu_pid.Target - imu_pid.Actual > 180.0f) imu_pid.Target -= 360.0f;
			if(imu_pid.Target - imu_pid.Actual < -180.0f) imu_pid.Target += 360.0f;
		}

		if(imu_pid.pid.last_error > 0.02f || imu_pid.pid.last_error < -0.02f)
		imu_pid.Output = PID_Calculate(&(imu_pid.pid),imu_pid.Target ,imu_pid.Actual);
		else PID_Calculate(&(imu_pid.pid),imu_pid.Target ,imu_pid.Actual);

		//if(Pos_x_pid.pid.last_error > 0.02f || Pos_x_pid.pid.last_error < -0.02f)
		Pos_x_pid.Output = Pos_PID_Calculate(&(Pos_x_pid.pid),Pos_x_pid.Target ,Pos_x_pid.Actual);
		//else Pos_PID_Calculate(&(Pos_x_pid.pid),Pos_x_pid.Target ,Pos_x_pid.Actual);

		//if(Pos_y_pid.pid.last_error > 0.02f || Pos_y_pid.pid.last_error < -0.02f)
		Pos_y_pid.Output = Pos_PID_Calculate(&(Pos_y_pid.pid), Pos_y_pid.Target ,Pos_y_pid.Actual);
		//else Pos_PID_Calculate(&(Pos_y_pid.pid),Pos_y_pid.Target ,Pos_y_pid.Actual);

//		if(Pos_x_pid.Output > STP_CAR.Vel_X) Pos_x_pid.Output = STP_CAR.Vel_X;
//		else if(Pos_x_pid.Output < -STP_CAR.Vel_X) Pos_x_pid.Output = -STP_CAR.Vel_X;

//		if(Pos_y_pid.Output > STP_CAR.Vel_Y) Pos_y_pid.Output = STP_CAR.Vel_Y;
//		else if(Pos_y_pid.Output < -STP_CAR.Vel_Y) Pos_y_pid.Output = -STP_CAR.Vel_Y;

 		STP_Vel_Calculate(Pos_x_pid.Output + MTF_01_Px_pid.Output, Pos_y_pid.Output + MTF_01_Py_pid.Output);

		Vel_W[0] = STP_CAR.Vel_W[0] - imu_pid.Output;
		Vel_W[1] = STP_CAR.Vel_W[1] + imu_pid.Output;
		Vel_W[2] = STP_CAR.Vel_W[2] + imu_pid.Output;
		Vel_W[3] = STP_CAR.Vel_W[3] - imu_pid.Output;

		STP_Slide_Control(STP_CAR.Slide_Pos);

		STP_Push_Control(STP_CAR.Push_Pos);

		STP_Vel_Control(Vel_W);

		if((Pos_x_pid.pid.error < 1.0f && Pos_x_pid.pid.error > -1.0f) && 
			 (Pos_y_pid.pid.error < 1.0f && Pos_y_pid.pid.error > -1.0f)) 
		{
			if(rt_sem_trytake(STP_Start_Sem) == RT_EOK)
			{
				rt_sem_release(STP_Finally_Sem);
			}
		}

		if((imu_pid.pid.error < 0.5f && imu_pid.pid.error > -0.5f))
		{
			if(rt_sem_trytake(Circle_Start_Sem) == RT_EOK) 
			{
				rt_sem_release(Circle_Finally_Sem);
			}
		}

		rt_mutex_release(STP_Pos_Read_Mutex);

		rt_thread_mdelay(10);
	}
	
}
/* */
void STP_Run_Thread_Create(void)
{

	STP_Run_tid = rt_thread_create("STP_Run_Thread",
																		STP_Run_Thread, RT_NULL,
																		THREAD_STACK_SIZE + 512,
																		THREAD_PRIORITY - 4, THREAD_TIMESLICE);

	if (STP_Run_tid != RT_NULL) rt_thread_startup(STP_Run_tid);
	else rt_kprintf("STP_Run_Thread create fail\r\n");

	return ;

}
/* */
MSH_CMD_EXPORT(STP_Run_Thread_Create, STP_Run_Thread_Create thread);

/****************************************  ****************************************/
/* */
static void STP_Check_Thread(void *parameter)
{
	
	// rt_err_t result;
	
	while (1)
	{
		rt_sem_take(STP_Start_Sem, RT_WAITING_FOREVER);
		
		rt_kprintf("get in STP_Check thread\r\n");
		
		while(HAL_GPIO_ReadPin(STP_DIR5_GPIOx, STP_DIR5_PIN) != 1);

		rt_kprintf("STP_Check Finally\r\n");
		
		rt_sem_release(STP_Finally_Sem);

		rt_thread_mdelay(50);
	}
	
}
/* */
void STP_Check_Thread_Create(void)
{

	STP_Check_tid = rt_thread_create("STP_Check_Thread",
																		STP_Check_Thread, RT_NULL,
																		THREAD_STACK_SIZE,
																		THREAD_PRIORITY, THREAD_TIMESLICE);

	if (STP_Check_tid != RT_NULL) rt_thread_startup(STP_Check_tid);
	else rt_kprintf("STP_Check_Thread create fail\r\n");

	return ;

}
/* */
MSH_CMD_EXPORT(STP_Check_Thread_Create, STP_Check_Thread_Create thread);
