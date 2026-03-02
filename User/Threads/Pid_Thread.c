#include <rtthread.h>
#include "InterDef.h"
#include "protocol.h"
#include "mypid.h"
#include "steper.h"
#include "Y_Plot.h"

extern uint8_t pid_Res;
static rt_thread_t pid_tid = RT_NULL;
static void Pid_thread_entry(void *parameter)
{
	int Yaw;
	int Pos_X;
	rt_kprintf("get in Pid thread\n");
	HAL_UART_Receive_IT(VIS_USART,&pid_Res,1);
    while (1)
    {
			
			//ye huo
				// receiving_process();		
			
			//set_computer_value(SEND_TARGET_CMD,CURVES_CH1,&imu_pid.imu_target,1);
//			Yaw = (int)imu_pid.Actual;
			//set_computer_value(0x02, 0x01,&Yaw, 1);
			send_wave();
			
      rt_thread_mdelay(10);
    }
}

int Pid_thread(void)
{
      pid_tid = rt_thread_create("Pid_thread",
                            Pid_thread_entry, RT_NULL,
                            THREAD_STACK_SIZE,
                            THREAD_PRIORITY, THREAD_TIMESLICE);
   if (pid_tid != RT_NULL)
        rt_thread_startup(pid_tid);
		else
		{
			rt_kprintf("Pid thread create fail");
		}
  
    return 0;
}

MSH_CMD_EXPORT(Pid_thread, Pid thread);
