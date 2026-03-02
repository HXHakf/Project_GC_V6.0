#include <rtthread.h>
#include "InterDef.h"

static rt_thread_t Servo_tid = RT_NULL;
/* 线程1的入口函数 */
static void Servo_thread_entry(void *parameter)
{
	rt_kprintf("get in Servo thread\n");
    while (1)
    {
        rt_thread_mdelay(20);
    }
}

/* 线程示例 */
int Servo_thread(void)
{
    /* 创建wit线程，名称是wit_thread，入口是wit_thread_entry*/
    Servo_tid = rt_thread_create("Servo_thread",
                            Servo_thread_entry, RT_NULL,
                            THREAD_STACK_SIZE,
                            THREAD_PRIORITY, THREAD_TIMESLICE);
    /* 如果获得线程控制块，启动这个线程 */
    if (Servo_tid != RT_NULL)
        rt_thread_startup(Servo_tid);
		else
		{
			rt_kprintf("Servo thread create fail");
		}
  
    return 0;
}
/* 导出到 msh 命令列表中 */
MSH_CMD_EXPORT(Servo_thread, Servo thread);
