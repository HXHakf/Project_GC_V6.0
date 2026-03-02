#include "InterDef.h"

uint8_t UART_MTF01_Buf[16];

static rt_thread_t MTF01_tid = RT_NULL;

void MTF01_DataIN(uint8_t Byte)
{

	

}

/****************************************  ****************************************/
/* */
static void MTF01_Thread(void *parameter)
{

	while(1)
	{
	
	
		
		rt_thread_mdelay(20);
	}

}
/* */
void MTF01Thread_Create(void)
{

	MTF01_tid = rt_thread_create("MTF01_Thread",
																MTF01_Thread, RT_NULL,
																THREAD_STACK_SIZE,
																THREAD_PRIORITY-1, THREAD_TIMESLICE);

	if (MTF01_tid != RT_NULL)
	{
		rt_thread_startup(MTF01_tid);
	}
	else rt_kprintf("MTF01 Thread create fail\n");

	return ;

}
/* */
// MSH_CMD_EXPORT(STP_Start_Thread_2_Create, STP_Start_Thread_2_Create);
