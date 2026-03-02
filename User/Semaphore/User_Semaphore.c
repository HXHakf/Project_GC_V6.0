#include "User_Semaphore.h"

rt_sem_t Uart_Handle_Sem = RT_NULL;

rt_sem_t STP_Start_Sem = RT_NULL;
rt_sem_t STP_Finally_Sem = RT_NULL;
rt_sem_t STP_Pos_Read_Addr_Sem = RT_NULL;
rt_sem_t Servo_Finally_Sem = RT_NULL;
rt_sem_t Circle_Start_Sem = RT_NULL;
rt_sem_t Circle_Finally_Sem = RT_NULL;
rt_sem_t VIS_Sem = RT_NULL;

rt_mutex_t STP_Pos_Read_Mutex = RT_NULL;

void User_Semaphore_Create(void)
{

	/*  */
	Uart_Handle_Sem = rt_sem_create("Uart_Handle_Sem", 0, RT_IPC_FLAG_PRIO);

	if (Uart_Handle_Sem == RT_NULL)
	{
			rt_kprintf("create Uart_Handle_Sem failed.\n");

			return ;
	}
	else
	{
			rt_kprintf("create Uart_Handle_Sem done.\n");
	}
	
	/*  */
	STP_Start_Sem = rt_sem_create("STP_Check_Sem", 0, RT_IPC_FLAG_PRIO);

	if (STP_Start_Sem == RT_NULL)
	{
			rt_kprintf("create STP_Start_Sem failed.\n");
		
			return ;
	}
	else
	{
			rt_kprintf("create STP_Start_Sem done.\n");
	}
	
	/*  */
	STP_Finally_Sem = rt_sem_create("STP_Finally_Sem", 0, RT_IPC_FLAG_PRIO);
	
	if (STP_Finally_Sem == RT_NULL)
	{
			rt_kprintf("create STP_Finally_Sem failed.\n");
			return ;
	}
	else
	{
			rt_kprintf("create STP_Finally_Sem done.\n");
	}

	/*  */
	STP_Pos_Read_Addr_Sem = rt_sem_create("STP_Pos_Read_Addr_Sem", 0, RT_IPC_FLAG_PRIO);
	
	if (STP_Pos_Read_Addr_Sem == RT_NULL)
	{
			rt_kprintf("create STP_Pos_Read_Addr_Sem failed.\n");
			return ;
	}
	else
	{
			rt_kprintf("create STP_Pos_Read_Addr_Sem done.\n");
	}

	/*  */	
	Servo_Finally_Sem = rt_sem_create("Servo_Finally_Sem", 0, RT_IPC_FLAG_PRIO);
	
	if (Servo_Finally_Sem == RT_NULL)
	{
			rt_kprintf("create Servo_Finally_Sem failed.\n");
			return ;
	}
	else
	{
			rt_kprintf("create Servo_Finally_Sem done.\n");
	}

	/*  */
	Circle_Start_Sem = rt_sem_create("Circle_Start_Sem", 0, RT_IPC_FLAG_PRIO);
	
	if (Circle_Start_Sem == RT_NULL)
	{
			rt_kprintf("create Circle_Start_Sem failed.\n");
			return ;
	}
	else
	{
			rt_kprintf("create Circle_Start_Sem done.\n");
	}
	
	/*  */
	Circle_Finally_Sem = rt_sem_create("Circle_Finally_Sem", 0, RT_IPC_FLAG_PRIO);
	
	if (Circle_Finally_Sem == RT_NULL)
	{
			rt_kprintf("create Circle_Finally_Sem failed.\n");
			return ;
	}
	else
	{
			rt_kprintf("create Circle_Finally_Sem done.\n");
	}

	/*  */
	VIS_Sem = rt_sem_create("VIS_Sem", 0, RT_IPC_FLAG_PRIO);
	
	if (Circle_Finally_Sem == RT_NULL)
	{
			rt_kprintf("create VIS_Sem failed.\n");
			return ;
	}
	else
	{
			rt_kprintf("create VIS_Sem done.\n");
	}
	
}

void User_Mutex_Create(void)
{
	
	STP_Pos_Read_Mutex = rt_mutex_create("STP_Pos_Read_Mutex", RT_IPC_FLAG_PRIO);
	
	if (STP_Pos_Read_Mutex == RT_NULL)
	{
			rt_kprintf("create STP_Pos_Read_Mutex failed.\n");
			return ;
	}
	else
	{
			rt_kprintf("create STP_Pos_Read_Mutex done.\n");
	}
	
}

