#include <rtthread.h>
#include "oled.h"
#include "InterDef.h"
#include "k230.h"

void STP_Pos_Read_Thread_Create(void);
void Wit_thread(void);

static rt_thread_t OLED_tid = RT_NULL;
/* 线程1的入口函数 */
static void OLED_thread_entry(void *parameter)
{

	uint8_t Color_Rank[3] ={0x01, 0x02, 0x04};	
	uint8_t wit_str[30];
	uint8_t Pos_X_Print[10];
	uint8_t Pos_Y_Print[10];
	uint8_t Pos_Yaw_Print[10];
	uint8_t Pos_X_Ex_Print[10];
	uint8_t Pos_Y_Ex_Print[10];
	uint8_t Px_Print[10];
	uint8_t Py_Print[10];
	uint8_t Alt_c_Print[10];
	uint8_t Color_List[8] = {0};
	
	VIS_MES.Color_List[0] = '1' - 48;
	VIS_MES.Color_List[1] = '2' - 48;
	VIS_MES.Color_List[2] = '3' - 48;
	VIS_MES.Color_List[3] = '+' - 48;
	VIS_MES.Color_List[4] = '1' - 48;
	VIS_MES.Color_List[5] = '2' - 48;
	VIS_MES.Color_List[6] = '3' - 48;
	
	rt_kprintf("get in OLED thread\n");

	OLED_Init();
	
	Wit_thread();

	STP_Pos_Read_Thread_Create();

	while (1)
	{
		for(uint8_t i = 0; i < 7; i++) Color_List[i] = VIS_MES.Color_List[i] + 48;
		
		OLED_ShowString(0, 0, Color_List, 36, 1);
		
		OLED_Refresh();
			
		/*
		sprintf(Pos_X_Print, "X:%.2f ", STP_CAR.Now_Pos_X);
		sprintf(Pos_Y_Print, "Y:%.2f ", STP_CAR.Now_Pos_Y);

		sprintf(Pos_X_Ex_Print, "x:%.2f ", STP_CAR.Now_Pos_X_Ex);
		sprintf(Pos_Y_Ex_Print, "y:%.2f ", STP_CAR.Now_Pos_Y_Ex);

		sprintf(Px_Print, "Px:%.2f ", STP_CAR.Px);
		sprintf(Py_Print, "Py:%.2f ", STP_CAR.Py);
		sprintf(Alt_c_Print, "Alt_c:%.2f ", STP_CAR.Alt_c);

		sprintf(wit_str, "Yaw:%.2f  %.2f    ", STP_CAR.Now_Yaw, STP_CAR.Yaw_Gyro);
		
		sprintf(Pos_Yaw_Print, "Pos_Yaw:%.2f     ", STP_CAR.Now_Pos_Yaw);
			
		OLED_ShowString(0, 0, Pos_X_Print, 12, 1);
		OLED_ShowString(70, 0, Pos_Y_Print, 12, 1);
		
		OLED_ShowString(0, 12, Pos_X_Ex_Print, 12, 1);
		OLED_ShowString(70, 12, Pos_Y_Ex_Print, 12, 1);
		
		OLED_ShowString(0, 24, Px_Print, 12, 1);
		OLED_ShowString(70, 24, Py_Print, 12, 1);
		OLED_ShowString(0, 36, Alt_c_Print, 12, 1);

		OLED_ShowString(0, 48, wit_str, 12, 1);
		
		OLED_ShowString(0, 36, Pos_Yaw_Print, 12, 1);*/
			
	  // OLED_Refresh();

		rt_thread_mdelay(20);
	}
	
}

int OLED_thread(void)
{
	/* 创建wit线程，名称是wit_thread，入口是wit_thread_entry*/
	OLED_tid = rt_thread_create("OLED_thread",
													OLED_thread_entry, RT_NULL,
													THREAD_STACK_SIZE + 512,
													THREAD_PRIORITY, THREAD_TIMESLICE);
	/* 如果获得线程控制块，启动这个线程 */
	if (OLED_tid != RT_NULL)
			rt_thread_startup(OLED_tid);
	else
	{
		rt_kprintf("OLED thread create fail");
	}

	return 0;
}
/* 导出到 msh 命令列表中 */
// MSH_CMD_EXPORT(OLED_thread, OLED thread);
