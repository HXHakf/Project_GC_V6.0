#include <rtthread.h>
#include "Wit_Handle.h"

static rt_thread_t wit_tid = RT_NULL;
/* 线程1的入口函数 */
static void wit_thread_entry(void *parameter)
{
	
	rt_kprintf("get in wit thread\n");
	
	JY901B_Init();
	
	while (1)
	{
		JY901B_Read();
	
		rt_thread_mdelay(20);
	}
	
}

/* 线程示例 */
void Wit_thread(void)
{

    wit_tid = rt_thread_create("wit_thread",
                            wit_thread_entry, RT_NULL,
                            THREAD_STACK_SIZE,
                            THREAD_PRIORITY, THREAD_TIMESLICE);

    if (wit_tid != RT_NULL)
        rt_thread_startup(wit_tid);
		else
		{
			rt_kprintf("Wit thread create fail");
		}
  
    return ;
}

MSH_CMD_EXPORT(Wit_thread, Wit thread);
