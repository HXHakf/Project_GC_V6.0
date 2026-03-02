#include "InterDef.h"
#include "STEPER.h"
#include "LobotServoController.h"
#include "k230.h"
#include "mypid.h"
#include "drv_Servo.h"

int8_t Color_DIS_1[3] = {15, 0, -15};
int8_t Color_DIS_2[3] = {-15, 0, 15};
float Color_Angle[3] = {YT_C_OUT_R, YT_C_OUT_G, YT_C_OUT_B};
float Color_Len[3]   = {PH_C_R, PH_C_G, PH_C_B};
float Color_Angle_Get[3] = {YT_OUT_L, YT_OUT, YT_OUT_R};
float Color_Len_Get[3] = {PH_RL, PH_MIN, PH_RL};
uint8_t Color_Get[3] = {0}; 

uint8_t Stage_Flag = 0;

static rt_thread_t STP_Start_1_tid = RT_NULL;
static rt_thread_t STP_Start_2_tid = RT_NULL;
static rt_thread_t STP_Start_3_tid = RT_NULL;
static rt_thread_t STP_Start_4_tid = RT_NULL;
static rt_thread_t STP_Start_5_tid = RT_NULL;
static rt_thread_t STP_Start_6_tid = RT_NULL;
static rt_thread_t STP_Start_7_tid = RT_NULL;
static rt_thread_t STP_Start_8_tid = RT_NULL;
static rt_thread_t STP_Start_9_tid = RT_NULL;

void STP_Start_Thread_1_Create(void);
void STP_Start_Thread_2_Create(void);
void STP_Start_Thread_3_Create(void);
void STP_Start_Thread_4_Create(void);
void STP_Start_Thread_5_Create(void);
void STP_Start_Thread_6_Create(void);
void STP_Start_Thread_7_Create(void);
void STP_Start_Thread_8_Create(void);
void STP_Start_Thread_9_Create(void);

void ON(void)
{

	VIS_MES.Color_List[0] = 1;
	VIS_MES.Color_List[1] = 2;
	VIS_MES.Color_List[2] = 3;
	VIS_MES.Color_List[4] = 3;
	VIS_MES.Color_List[5] = 2;
	VIS_MES.Color_List[6] = 1;
	
	STP_Start_Thread_1_Create();
	
}

MSH_CMD_EXPORT(ON, ON);

/****************************************  ****************************************/
/* */
static void STP_Start_Thread_1(void *parameter)
{

	rt_kprintf("**********\n");

	rt_kprintf("get in Step_Start_Thread_1: Go To Material Area\n");
	
	VIS_MES.List_Num = 0 + Stage_Flag * 4;

	/* */
	if(Stage_Flag == 0) 
	{
		STP_Move(88.05f - CAR_LENGTH / 2, 7.0f + CAR_WIDTH / 2, 70, 70, true);

		rt_thread_mdelay(2000);
	}
	
	// Servo_YT(YT_OUT);

	STP_CAR.Push_Pos = PH_MIN;

	/* */
	if(Stage_Flag == 0) STP_Move(156.0f - CAR_LENGTH / 2, -6.5f + CAR_WIDTH / 2, 70, 70, true);
	else STP_Move(-25 + 156.0f - CAR_LENGTH / 2, -7 -6.5f + CAR_WIDTH / 2, 70, 70, true);

	rt_sem_release(STP_Start_Sem);

	/* SERVOR */

	rt_kprintf("Run Servo_Action_1: Finally\n");
	
	/* */
	rt_sem_take(STP_Finally_Sem, RT_WAITING_FOREVER);

	rt_kprintf("Step_Start_Thread_1: Go To Material Area Finally\n");

	rt_kprintf("**********\n");
	
	printf("t0.txt=\"%d%d%d+%d%d%d\"\xff\xff\xff", VIS_MES.Color_List[0],
																								 VIS_MES.Color_List[1],
																								 VIS_MES.Color_List[2],
																								 VIS_MES.Color_List[4],
																								 VIS_MES.Color_List[5],
																								 VIS_MES.Color_List[6]);

	/* */
	// STP_Move(5, 5, 70, 70, true);
	
	// rt_thread_mdelay(1000);

	// STP_Move(0, -2, 70, 70, true);
 
	STP_Start_Thread_2_Create();
	// STP_Start_Thread_3_Create();
	
//	STP_Move(-10.0f - CAR_LENGTH / 2, -5.0f + CAR_WIDTH / 2, 70, 70, true);

	rt_thread_mdelay(2000);

}
/* */
void STP_Start_Thread_1_Create(void)
{

	STP_Start_1_tid = rt_thread_create("STP_Start_Thread_1",
																			STP_Start_Thread_1, RT_NULL,
																			THREAD_STACK_SIZE,
																			THREAD_PRIORITY - 10, THREAD_TIMESLICE);

	if (STP_Start_1_tid != RT_NULL)
	{
		rt_thread_startup(STP_Start_1_tid);
	}
	else rt_kprintf("STP_Start_Thread_1 create fail\n");

	return ;
	
}
/* */
// MSH_CMD_EXPORT(STP_Start_Thread_1, STP_Start_Thread_1_Create);

/****************************************  ****************************************/
/* */
static void STP_Start_Thread_2(void *parameter)
{

	rt_kprintf("get in Step_Start_Thread_2: Grab Material\n");

	/* */
//	if(Stage_Flag == 0)
//	{
//		STP_CAR.Now_Pos_Y = 7.0f + CAR_WIDTH / 2;
//	  Pos_y_pid.Target = 7.0f + CAR_WIDTH / 2;
//	}

	/* */
	Servo_YT(YT_OUT);
	STP_CAR.Push_Pos = PH_MIN;

// 	STP_CAR.Slide_Pos = SD_VIS_O;
	STP_CAR.Push_Pos  = PH_MIN;

	rt_thread_mdelay(700);

	rt_kprintf("Slide_Start \n");	

	rt_kprintf("Slide_Finally \n");

	rt_thread_mdelay(700);

	LED();

	VIS_Send_cmd(RA_CMD_COLOR_CIRCLE_DETECT);

	while(ABS(VIS_MES.Pos_Y_CR - VIS_WLP_Circle_X) > 10.0f || ABS(VIS_MES.Pos_X_CR - VIS_WLP_Circle_Y) > 10.0f)
	// while(1)
	{
		// while(rt_sem_trytake(VIS_Sem) == RT_EOK);

		rt_kprintf("k230 Start\n");

		rt_sem_take(VIS_Sem, RT_WAITING_FOREVER);

		// VIS_Send_cmd(CMD_STOP);

		// rt_kprintf("k230 Finally\n");

		// if(ABS(Pos_x_pid.Output) && (ABS(Pos_x_pid.pid.error) < ABS(Pos_x_pid.pid.last_error)))
		// {
		/* */
		STP_CAR.Now_Pos_X = 143.85f - CAR_LENGTH / 2 + (VIS_MES.Pos_X_CR - VIS_WLP_Circle_Y) / 20.0f;
		STP_CAR.Now_Pos_Y = 3.5f + CAR_WIDTH / 2 + (VIS_MES.Pos_Y_CR - VIS_WLP_Circle_X) / 20.0f;
		Pos_x_pid.Target = 143.85f - CAR_LENGTH / 2;
		Pos_y_pid.Target = 3.5f + CAR_WIDTH / 2;

		PID_Init(&(Pos_x_pid.pid), 0.9f, 0.205f, 0.0f, 1.2f, 3.0f, -3.0f);		// 0.6f, 0.04f
		PID_Init(&(Pos_y_pid.pid), 0.7f, 0.205f, 0.0f, 1.2f,  3.0f, -3.0f);

		Pos_x_pid.pid.Flag = 1;
		Pos_y_pid.pid.Flag = 1;
		// }

		// rt_thread_mdelay(50);
	}

	Pos_x_pid.pid.Ki = 0;
  Pos_y_pid.pid.Ki = 0;

	LED();

	Pos_x_pid.pid.Flag = 0;
	Pos_y_pid.pid.Flag = 0;

	PID_Init(&(Pos_x_pid.pid), 0.65f, 0.2f, 0.0f, 0.2f, 25.0f, -25.0f);
	PID_Init(&(Pos_y_pid.pid), 0.5f,  0.1f, 0.0f, 0.2f, 20.0f, -20.0f);

	LED();
	/* */
	while(VIS_MES.List_Num < 3 || (VIS_MES.List_Num > 3 && VIS_MES.List_Num < 7))
	{
		

		while(rt_sem_trytake(VIS_Sem) == RT_EOK);

		STP_CAR.Slide_Pos = SD_VIS_ALL;
		STP_CAR.Push_Pos  = PH_VIS_ALL;

		rt_kprintf("VIS K230 Start \n");

		VIS_Send_cmd(RA_CMD_ALL_COLOR_DETECT);

		rt_thread_mdelay(100);

		rt_sem_take(VIS_Sem, RT_WAITING_FOREVER);
		
		VIS_Send_cmd(RA_CMD_STOP);		

		for(uint8_t i = 0; i < 3; i++)
		{
			Color_Get[VIS_MES.Color_Rank[i] - 1] = i;
		}

		rt_kprintf("Get:%d %d %d \r\n", Color_Get[0], Color_Get[1], Color_Get[2]);
		
		rt_kprintf("A : %d \r\n", Color_Get[VIS_MES.Color_List[VIS_MES.List_Num] - 1]);

		Servo_YT(Color_Angle_Get[Color_Get[VIS_MES.Color_List[VIS_MES.List_Num] - 1]]);

		STP_CAR.Push_Pos = Color_Len_Get[Color_Get[VIS_MES.Color_List[VIS_MES.List_Num] - 1]];
		
		rt_thread_mdelay(400);
		
		STP_CAR.Push_Pos = Color_Len_Get[Color_Get[VIS_MES.Color_List[VIS_MES.List_Num] - 1]];

		rt_thread_mdelay(400);

		/* */
		STP_CAR.Slide_Pos = (Color_Angle_Get[VIS_MES.Color_List[VIS_MES.List_Num] - 1] == YT_OUT) ? SD_WLP_C : SD_WLP_LR;

		rt_thread_mdelay(600);

		rt_kprintf("Slide_Start \n");			
		
		// if(VIS_MES.List_Num == 2 || VIS_MES.List_Num == 6) STP_Start_Thread_3_Create();

		/* */
		rt_kprintf("Slide_Finally \n");

		Servo_Claw(CLAW_ON);

		rt_thread_mdelay(300);

		STP_CAR.Slide_Pos = SD_UP; // + 500 * VIS_MES.List_Num;

		STP_CAR.Push_Pos  = 0;

		rt_thread_mdelay(500);

		Servo_Dish(Dish_Color[VIS_MES.Color_List[VIS_MES.List_Num] - 1]);

		Servo_YT(YT_OFF);

		rt_thread_mdelay(800);

		rt_kprintf("Slide_Finally \n");

		STP_CAR.Slide_Pos = SD_PUT;

		rt_thread_mdelay(800);

		Servo_Claw(CLAW_CON);

		rt_thread_mdelay(100);

		/* */
		if(VIS_MES.List_Num != 2 && VIS_MES.List_Num != 6)
		{			
			
			STP_CAR.Slide_Pos = SD_UP;

			// STP_CAR.Push_Pos  = 10;
			
			rt_thread_mdelay(700);

			STP_CAR.Push_Pos = PH_MIN;

			Servo_Claw(CLAW_OFF);

			rt_thread_mdelay(200);

			// Servo_YT(YT_Pos[VIS_MES.List_Num + 1]);

			Servo_YT(YT_OUT);

			rt_thread_mdelay(100);
		}	

		/* */
		VIS_MES.List_Num++;		
	}

	LED();
	
	STP_CAR.Slide_Pos = SD_UP;
	
	Servo_Claw(CLAW_CON);

	rt_thread_mdelay(300);
	
	// for(uint8_t i = Dish_Color[VIS_MES.Now_Color - 1]; i < Dish_Color[0]; i ) Servo_Dish(Dish_Color[0]);

	Servo_Dish(Dish_Color[0]);

	rt_thread_mdelay(500);

	Servo_Claw(CLAW_OFF);

	VIS_MES.List_Num = 0 + Stage_Flag * 4;

	/* */	
	rt_kprintf("Step_Start_Thread_2: Grab Material Finally\n");

	rt_kprintf("**********\n");

	STP_Start_Thread_3_Create();

	rt_thread_mdelay(20);

}
/* */
void STP_Start_Thread_2_Create(void)
{

	STP_Start_2_tid = rt_thread_create("STP_Start_Thread_2",
																			STP_Start_Thread_2, RT_NULL,
																			THREAD_STACK_SIZE,
																			THREAD_PRIORITY - 10, THREAD_TIMESLICE);

	if (STP_Start_2_tid != RT_NULL)
	{
		rt_thread_startup(STP_Start_2_tid);
	}
	else rt_kprintf("STP_Start_Thread_2 create fail\n");

	return ;

}
/* */
MSH_CMD_EXPORT(STP_Start_Thread_2_Create, STP_Start_Thread_2_Create);

/****************************************  ****************************************/
/* */
static void STP_Start_Thread_3(void *parameter)
{
	
	rt_kprintf("get in Step_Start_Thread_3: Go To Rough_Machining Area\n");
	
	rt_kprintf("Run Servo_Action_2: Finally\n");

	/* */
	STP_Move(103.85f - 3 - CAR_LENGTH / 2, 7.5f + CAR_WIDTH / 2, 70, 70, true);

	// rt_sem_release(STP_Start_Sem);

	rt_thread_mdelay(1200);	

	/* */
	// rt_sem_take(STP_Finally_Sem, RT_WAITING_FOREVER);
	
	STP_Move(103.85f - 3 - CAR_LENGTH / 2, 182.25f - 5 + CAR_WIDTH / 2, 70, 70, true);
	
	rt_sem_release(STP_Start_Sem);
	
	STP_Circle(270.0f);
	
	rt_sem_release(Circle_Start_Sem);

	STP_Move(103.85f - 3 - CAR_LENGTH / 2, 182.25f - 5 + CAR_WIDTH / 2, 70, 70, true);
	/* */
	rt_sem_take(Circle_Finally_Sem, RT_WAITING_FOREVER);
	
	rt_sem_take(STP_Finally_Sem, RT_WAITING_FOREVER);

	// STP_Move(120.0f - CAR_LENGTH / 2, 165.75f + CAR_WIDTH / 2, 70, 70, true);

	rt_sem_release(STP_Start_Sem);

	rt_sem_take(STP_Finally_Sem, RT_WAITING_FOREVER);

	/* */
	STP_Circle(180.0f);
		
	rt_sem_release(Circle_Start_Sem);

	rt_sem_take(Circle_Finally_Sem, RT_WAITING_FOREVER);

	/* */
	STP_Move(103.85f - 3 - CAR_LENGTH / 2, 182.25f + CAR_WIDTH / 2, 70, 70, true);

	rt_sem_release(STP_Start_Sem);	
	
	/* */
	rt_kprintf("Step_Start_Thread_3: Go To Rough_Machining Area Finally\n");
	
	rt_kprintf("**********\n");

	STP_Start_Thread_4_Create();
	// STP_Start_Thread_5_Create();
	
	rt_thread_mdelay(20);

}
/* */
void STP_Start_Thread_3_Create(void)
{

	STP_Start_3_tid = rt_thread_create("STP_Start_Thread_3",
																			STP_Start_Thread_3, RT_NULL,
																			THREAD_STACK_SIZE,
																			THREAD_PRIORITY - 20, THREAD_TIMESLICE);

	if (STP_Start_3_tid != RT_NULL)
	{
		rt_thread_startup(STP_Start_3_tid);
	}
	else rt_kprintf("STP_Start_Thread_3 create fail\n");

	return ;

}
/* */
MSH_CMD_EXPORT(STP_Start_Thread_3_Create, STP_Start_Thread_3_Create);

/****************************************  ****************************************/
/* */
static void STP_Start_Thread_4(void *parameter)
{

	rt_kprintf("get in Step_Start_Thread_4: Place Material And Grab Material\n");

	/* */
	Servo_YT(YT_OUT);

	rt_thread_mdelay(1500);

	STP_CAR.Push_Pos = 0;

	STP_CAR.Slide_Pos = SD_VIS_O;

	/* */
	VIS_MES.Pos_X_CR = 0;
	VIS_MES.Pos_Y_CR = 0;

	LED();

	VIS_Send_cmd(RA_CMD_CIRCLE_DETECT);

	while(ABS(VIS_MES.Pos_Y_CR - VIS_Color_Circle_X) > 4.0f || ABS(VIS_MES.Pos_X_CR - VIS_Color_Circle_Y) > 4.0f)
	{
		// while(rt_sem_trytake(VIS_Sem) == RT_EOK);

		rt_kprintf("k230 Start\n");

		rt_sem_take(VIS_Sem, RT_WAITING_FOREVER);

		rt_kprintf("k230 Finally\n");

		/* */
		STP_CAR.Now_Pos_X = 103.85f - CAR_LENGTH / 2 - (VIS_MES.Pos_X_CR - VIS_Color_Circle_Y) / 20.0f;
		STP_CAR.Now_Pos_Y = 182.25f + CAR_WIDTH / 2 - (VIS_MES.Pos_Y_CR - VIS_Color_Circle_X) / 20.0f;
		Pos_x_pid.Target = 103.85f - CAR_LENGTH / 2;
		Pos_y_pid.Target = 182.25f + CAR_WIDTH / 2;

		PID_Init(&(Pos_x_pid.pid), 1.5f, 0.3f, 0.0f, 1.0f, 10.0f, -10.0f);
		PID_Init(&(Pos_y_pid.pid), 1.5f, 0.3f, 0.0f, 1.0f, 10.0f, -10.0f);

		Pos_x_pid.pid.Flag = 1;
		Pos_y_pid.pid.Flag = 1;

		// rt_thread_mdelay(50);
	}
	
	rt_thread_mdelay(100);
	
	while(ABS(VIS_MES.Pos_Y_CR - VIS_Color_Circle_X) > 3.0f || ABS(VIS_MES.Pos_X_CR - VIS_Color_Circle_Y) > 4.0f)
	{
		// while(rt_sem_trytake(VIS_Sem) == RT_EOK);

		rt_kprintf("k230 Start\n");

		rt_sem_take(VIS_Sem, RT_WAITING_FOREVER);

		// VIS_Send_cmd(CMD_STOP);

		rt_kprintf("k230 Finally\n");

		/* */
		STP_CAR.Now_Pos_X = 103.85f - CAR_LENGTH / 2 - (VIS_MES.Pos_X_CR - VIS_Color_Circle_Y) / 20.0f;
		STP_CAR.Now_Pos_Y = 182.25f + CAR_WIDTH / 2 - (VIS_MES.Pos_Y_CR - VIS_Color_Circle_X) / 20.0f;
		Pos_x_pid.Target = 103.85f - CAR_LENGTH / 2;
		Pos_y_pid.Target = 182.25f + CAR_WIDTH / 2;

		PID_Init(&(Pos_x_pid.pid), 1.5f, 0.3f, 0.0f, 1.0f, 10.0f, -10.0f);
		PID_Init(&(Pos_y_pid.pid), 1.5f, 0.3f,0.0f, 1.0f, 10.0f, -10.0f);

		Pos_x_pid.pid.Flag = 1;
		Pos_y_pid.pid.Flag = 1;

		// rt_thread_mdelay(50);
	}

	LED();

	VIS_Send_cmd(RA_CMD_STOP);

	Pos_x_pid.pid.Flag = 0;
	Pos_y_pid.pid.Flag = 0;

	PID_Init(&(Pos_x_pid.pid), 0.65f, 0.2f,0.0f, 0.2f, 25.0f, -25.0f);
	PID_Init(&(Pos_y_pid.pid), 0.5f, 0.1f,0.0f, 0.2f, 20.0f, -20.0f);	

	/* */
	while(VIS_MES.List_Num < 3 || (VIS_MES.List_Num > 3 && VIS_MES.List_Num < 7))
	{
		Servo_Dish(Dish_Color[VIS_MES.Color_List[VIS_MES.List_Num] - 1]);

		STP_CAR.Slide_Pos = SD_UP;

		// STP_CAR.Push_Pos  = 10;

		rt_thread_mdelay(500);

		Servo_YT(YT_OFF + 1);

		STP_CAR.Push_Pos = 0;

		rt_thread_mdelay(1000);

		Servo_Claw(CLAW_CON);

		rt_thread_mdelay(300);

		// Servo_YT(YT_Pos[VIS_MES.List_Num + 1]);
		
		STP_CAR.Slide_Pos = SD_PUT;
		
		rt_thread_mdelay(500);

		Servo_Claw(CLAW_ON);

		rt_thread_mdelay(200);

		STP_CAR.Slide_Pos = SD_UP;
		
		rt_thread_mdelay(500);

		Servo_YT(Color_Angle[VIS_MES.Color_List[VIS_MES.List_Num] - 1]);

		STP_CAR.Push_Pos = Color_Len[VIS_MES.Color_List[VIS_MES.List_Num] - 1];

		rt_thread_mdelay(700);

		rt_kprintf("Run Servo_Action_%d: Finally\n", VIS_MES.Color_List[VIS_MES.List_Num] + 4);		

		/* */
		STP_CAR.Slide_Pos = VIS_MES.Color_List[VIS_MES.List_Num] == 3 ? SD_DOWM - 700 : SD_DOWM;

		rt_thread_mdelay(1000);

		Servo_Claw(CLAW_OFF);		

		rt_thread_mdelay(200);

		/* */
		VIS_MES.List_Num++;
	}

	/* */
	VIS_MES.List_Num = 0 + Stage_Flag * 4;

	/* */
	VIS_MES.Pos_X_CR = 0;
	VIS_MES.Pos_Y_CR = 0;
	
	STP_CAR.Slide_Pos = SD_VIS_O;// (-STP_Pos[4] * 3200 / 65536) + Slide_Pos_Botton;

	rt_thread_mdelay(500);

	rt_kprintf("Slide_Start \n");

	/* */
	while(VIS_MES.List_Num < 3 || (VIS_MES.List_Num > 3 && VIS_MES.List_Num < 7))
	{
		/* */
		Servo_Dish(Dish_Color[VIS_MES.Color_List[VIS_MES.List_Num] - 1]);
		
		Servo_YT(Color_Angle[VIS_MES.Color_List[VIS_MES.List_Num] - 1]);
		
		rt_thread_mdelay(1000);
		
		STP_CAR.Push_Pos = Color_Len[VIS_MES.Color_List[VIS_MES.List_Num] - 1];

		Servo_Claw(CLAW_OFF);

		/* */
		STP_CAR.Slide_Pos = VIS_MES.Color_List[VIS_MES.List_Num] == 3 ? SD_DOWM - 700 : SD_DOWM;

		rt_thread_mdelay(700);

		Servo_Claw(CLAW_ON);
		
		rt_thread_mdelay(200);

		STP_CAR.Slide_Pos = SD_UP;

		rt_thread_mdelay(700);

		STP_CAR.Push_Pos = 0;
		
		Servo_YT(YT_OFF + 1);
		
		rt_thread_mdelay(700);
		
		STP_CAR.Slide_Pos = SD_PUT;
		
		rt_thread_mdelay(700);

		Servo_Claw(CLAW_CON);

		rt_thread_mdelay(300);
		
		STP_CAR.Slide_Pos = SD_UP;
			
		rt_thread_mdelay(500);

//		if(VIS_MES.List_Num != 2 && VIS_MES.List_Num != 6)
//		{
//			/* */
//			STP_CAR.Slide_Pos = SD_UP;
//			
//			rt_thread_mdelay(500);
//		}

		VIS_MES.List_Num++;
	}

	Servo_Dish(Dish_Color[0]);

	STP_CAR.Slide_Pos = SD_UP;

	// STP_CAR.Push_Pos  = 10;

	rt_thread_mdelay(500);

	Servo_Claw(CLAW_OFF);

	/* */
	VIS_MES.List_Num = 0 + Stage_Flag * 4;

	/* */
	rt_kprintf("Step_Start_Thread_4: Place Material And Grab Material Finally\n");

	rt_kprintf("**********\n");

	STP_Start_Thread_5_Create();
	
	rt_thread_mdelay(20);

}
/* */
void STP_Start_Thread_4_Create(void)
{

	STP_Start_4_tid = rt_thread_create("STP_Start_Thread_4",
																			STP_Start_Thread_4, RT_NULL,
																			THREAD_STACK_SIZE,
																			THREAD_PRIORITY - 20, THREAD_TIMESLICE);

	if (STP_Start_4_tid != RT_NULL)
	{
		rt_thread_startup(STP_Start_4_tid);
	}
	else rt_kprintf("STP_Start_Thread_4 create fail\n");

	return ;

}
/* */
MSH_CMD_EXPORT(STP_Start_Thread_4_Create, STP_Start_Thread_4_Create);

/****************************************  ****************************************/
/* */
static void STP_Start_Thread_5(void *parameter)
{

	rt_kprintf("get in Step_Start_Thread_5: Go To Temp_Storage Area\n");

	/* */
	while(rt_sem_trytake(STP_Start_Sem) == RT_EOK);
	while(rt_sem_trytake(STP_Finally_Sem) == RT_EOK);

  STP_Move(182.25f - CAR_LENGTH / 2, -5 + 182.25f + CAR_WIDTH / 2, 70, 70, true);

	rt_thread_mdelay(1200);

	STP_Move(182.25f - CAR_LENGTH / 2, 12 + 76.15f + CAR_WIDTH / 2, 70, 70, true);

	rt_sem_release(STP_Start_Sem);

	STP_Circle(90.0f);
	
	/* */	
	rt_kprintf("Run Servo_Action_1: Finally\n");

	rt_sem_release(STP_Start_Sem);

	/* */
	rt_sem_take(STP_Finally_Sem, RT_WAITING_FOREVER);

	STP_Move(10 + 182.25f - CAR_LENGTH / 2, 12 + 76.15f + CAR_WIDTH / 2, 70, 70, true);

	/* */
	rt_kprintf("Step_Start_Thread_5: Go To Temp_Storage Area Finally\n");
	
	rt_kprintf("**********\n");
	
	STP_Start_Thread_6_Create();

	// STP_Start_Thread_7_Create();

	rt_thread_mdelay(20);

}
/* */
void STP_Start_Thread_5_Create(void)
{

	STP_Start_5_tid = rt_thread_create("STP_Start_Thread_5",
																			STP_Start_Thread_5, RT_NULL,
																			THREAD_STACK_SIZE,
																			THREAD_PRIORITY - 20, THREAD_TIMESLICE);

	if (STP_Start_5_tid != RT_NULL)
	{
		rt_thread_startup(STP_Start_5_tid);
	}
	else rt_kprintf("STP_Start_Thread_5 create fail\n");

	return ;

}
/* */
// MSH_CMD_EXPORT(STP_Start_Thread_5_Create, STP_Start_Thread_5_Create);

/****************************************  ****************************************/
/* */
static void STP_Start_Thread_6(void *parameter)
{

	uint8_t Count = 0;

	rt_kprintf("get in Step_Start_Thread_6: Place Material\n");

	/* */
	Servo_YT(YT_OUT);

	rt_thread_mdelay(1500);

	STP_CAR.Push_Pos = 0;

	STP_CAR.Slide_Pos = SD_VIS_O;

	/* */
	VIS_MES.Pos_X_CR = 0;
	VIS_MES.Pos_Y_CR = 0;

	LED();

	VIS_Send_cmd(RA_CMD_CIRCLE_DETECT);

	if(Stage_Flag == 0) VIS_Send_cmd(RA_CMD_CIRCLE_DETECT);
	else if(Stage_Flag == 1) VIS_Send_cmd(RA_CMD_DM_CIRCLE_DETECT);

	while(ABS(VIS_MES.Pos_Y_CR - VIS_Color_Circle_X) > 4.0f || ABS(VIS_MES.Pos_X_CR - VIS_Color_Circle_Y) > 4.0f)
	{
		while(rt_sem_trytake(VIS_Sem) == RT_EOK);

		rt_kprintf("k230 Start\n");

		rt_sem_take(VIS_Sem, RT_WAITING_FOREVER);

		rt_kprintf("ERR:%d \n", (int)(VIS_MES.Pos_X_CR - VIS_Color_Circle_Y));

		/* */
		STP_CAR.Now_Pos_X = 182.25f - CAR_LENGTH / 2  - (VIS_MES.Pos_Y_CR - VIS_Color_Circle_X) / 20.0f;
		STP_CAR.Now_Pos_Y = 76.15f  + CAR_WIDTH / 2   + (VIS_MES.Pos_X_CR - VIS_Color_Circle_Y) / 20.0f;
		Pos_x_pid.Target = 182.25f - CAR_LENGTH / 2;
		Pos_y_pid.Target = 76.15f + CAR_WIDTH / 2;

		PID_Init(&(Pos_x_pid.pid), 1.5f, 0.3f, 0.0f, 1.0f, 10.0f, -10.0f);
		PID_Init(&(Pos_y_pid.pid), 1.5f, 0.3f, 0.0f, 1.0f, 10.0f, -10.0f);

		Pos_x_pid.pid.Flag = 1;
		Pos_y_pid.pid.Flag = 1;		

		// rt_thread_mdelay(50);
	}

	rt_thread_mdelay(100);

	while(ABS(VIS_MES.Pos_Y_CR - VIS_Color_Circle_X) > 4.0f || ABS(VIS_MES.Pos_X_CR - VIS_Color_Circle_Y) > 4.0f)
	{
		while(rt_sem_trytake(VIS_Sem) == RT_EOK);

		rt_kprintf("k230 Start\n");

		rt_sem_take(VIS_Sem, RT_WAITING_FOREVER);

		rt_kprintf("ERR:%d \n", (int)(VIS_MES.Pos_X_CR - VIS_Color_Circle_Y));

		/* */
		STP_CAR.Now_Pos_X = 182.25f - CAR_LENGTH / 2  - (VIS_MES.Pos_Y_CR - VIS_Color_Circle_X) / 20.0f;
		STP_CAR.Now_Pos_Y = 76.15f  + CAR_WIDTH / 2   + (VIS_MES.Pos_X_CR - VIS_Color_Circle_Y) / 20.0f;
		Pos_x_pid.Target = 182.25f - CAR_LENGTH / 2;
		Pos_y_pid.Target = 76.15f + CAR_WIDTH / 2;

		PID_Init(&(Pos_x_pid.pid), 1.5f, 0.3f, 0.0f, 1.0f, 10.0f, -10.0f);
		PID_Init(&(Pos_y_pid.pid), 1.5f, 0.3f, 0.0f, 1.0f, 10.0f, -10.0f);

		Pos_x_pid.pid.Flag = 1;
		Pos_y_pid.pid.Flag = 1;		

		// rt_thread_mdelay(50);
	}
	
	LED();

	VIS_Send_cmd(RA_CMD_STOP);

	Pos_x_pid.pid.Flag = 0;
	Pos_y_pid.pid.Flag = 0;

	PID_Init(&(Pos_x_pid.pid), 0.65f, 0.2f,0.0f, 0.2f, 25.0f, -25.0f);
	PID_Init(&(Pos_y_pid.pid), 0.5f, 0.1f,0.0f, 0.2f, 20.0f, -20.0f);

	/* */
	while(VIS_MES.List_Num < 3 || (VIS_MES.List_Num > 3 && VIS_MES.List_Num < 7))
	{
		Servo_Dish(Dish_Color[VIS_MES.Color_List[VIS_MES.List_Num] - 1]);

		STP_CAR.Slide_Pos = SD_UP;

		// STP_CAR.Push_Pos  = 10;

		rt_thread_mdelay(500);

		Servo_YT(YT_OFF + 1);

		STP_CAR.Push_Pos = 0;

		rt_thread_mdelay(1000);

		Servo_Claw(CLAW_CON);

		rt_thread_mdelay(300);

		// Servo_YT(YT_Pos[VIS_MES.List_Num + 1]);

		STP_CAR.Slide_Pos = SD_PUT;

		rt_thread_mdelay(500);

		Servo_Claw(CLAW_ON);

		rt_thread_mdelay(200);

		STP_CAR.Slide_Pos = SD_UP;

		rt_thread_mdelay(700);		

		Servo_YT(Color_Angle[VIS_MES.Color_List[VIS_MES.List_Num] - 1]);
		
		rt_thread_mdelay(200);

		STP_CAR.Push_Pos = Color_Len[VIS_MES.Color_List[VIS_MES.List_Num] - 1];

		rt_thread_mdelay(500);

		rt_kprintf("Run Servo_Action_%d: Finally\n", VIS_MES.Color_List[VIS_MES.List_Num] + 4);		

		/* */
		if(Stage_Flag == 0) STP_CAR.Slide_Pos = VIS_MES.Color_List[VIS_MES.List_Num] == 3 ? SD_DOWM - 500 : SD_DOWM;
		else if(Stage_Flag == 1) STP_CAR.Slide_Pos = VIS_MES.Color_List[VIS_MES.List_Num] == 3 ? SD_DM - 500 : SD_DM;

		rt_thread_mdelay(Stage_Flag ? 600 : 900);

		Servo_Claw(CLAW_OFF);

		rt_thread_mdelay(200);

		/* */
		VIS_MES.List_Num++;
	}

	Servo_Dish(Dish_Color[0]);

	STP_CAR.Slide_Pos = SD_UP;

	// STP_CAR.Push_Pos  = 10;

	rt_thread_mdelay(500);	

	STP_CAR.Push_Pos = 0;

	Servo_YT(YT_OFF);

	rt_thread_mdelay(200);	

	/* */
	rt_kprintf("Step_Start_Thread_6: Place Material Finally\n");
	
	rt_kprintf("**********\n");
	
	STP_Start_Thread_7_Create();

	rt_thread_mdelay(20);

}
/* */
void STP_Start_Thread_6_Create(void)
{

	STP_Start_6_tid = rt_thread_create("STP_Start_Thread_6",
																			STP_Start_Thread_6, RT_NULL,
																			THREAD_STACK_SIZE,
																			THREAD_PRIORITY - 20, THREAD_TIMESLICE);

	if (STP_Start_6_tid != RT_NULL)
	{
		rt_thread_startup(STP_Start_6_tid);
	}
	else rt_kprintf("STP_Start_Thread_6 create fail\n");

	return ;

}
/* */
MSH_CMD_EXPORT(STP_Start_Thread_6_Create, STP_Start_Thread_6_Create);

/****************************************  ****************************************/
/* */
static void STP_Start_Thread_7(void *parameter)
{

	rt_kprintf("get in Step_Start_Thread_7: Go To Material Area\n");

	while(rt_sem_trytake(STP_Finally_Sem) == RT_EOK);

	/* */
	STP_Move(-10 + 182.25f - CAR_LENGTH / 2, -3 -6.5f + CAR_WIDTH / 2, 70, 70, true);

	rt_sem_release(STP_Start_Sem);

	rt_sem_take(STP_Finally_Sem, RT_WAITING_FOREVER);

	/* */
	STP_Circle(0.0f);

	rt_sem_release(Circle_Start_Sem);

	rt_sem_take(Circle_Finally_Sem, RT_WAITING_FOREVER);

	/* */
	Stage_Flag++;

	/* */
	rt_kprintf("Step_Start_Thread_7: Go To Material Area\n");

	rt_kprintf("**********\n");

	if(Stage_Flag == 1) STP_Start_Thread_1_Create();
	else if(Stage_Flag == 2) STP_Start_Thread_8_Create();
	
	rt_thread_mdelay(20);
	
}
/* */
void STP_Start_Thread_7_Create(void)
{

	STP_Start_7_tid = rt_thread_create("STP_Start_Thread_7",
																			STP_Start_Thread_7, RT_NULL,
																			THREAD_STACK_SIZE,
																			THREAD_PRIORITY - 20, THREAD_TIMESLICE);

	if (STP_Start_7_tid != RT_NULL)
	{
		rt_thread_startup(STP_Start_7_tid);
	}
	else rt_kprintf("STP_Start_Thread_7 create fail\n");

	return ;

}
/* */
// MSH_CMD_EXPORT(STP_Start_Thread_7_Create, STP_Start_Thread_7_Create);

/****************************************  ****************************************/
/* */
static void STP_Start_Thread_8(void *parameter)
{
	
	rt_kprintf("get in Step_Start_Thread_8: Go Back\n");

	/* */
	//runActionGroup(2, 1);
	
	// rt_sem_take(Servo_Finally_Sem, RT_WAITING_FOREVER);

	/* */
	STP_Move(5, 5, 70, 70, true);

	rt_sem_release(STP_Start_Sem);
	
	rt_sem_take(STP_Finally_Sem, RT_WAITING_FOREVER);

	/* */
	STP_Move(-18, -12, 70, 70, true);

	rt_sem_release(STP_Start_Sem);
	
	rt_sem_take(STP_Finally_Sem, RT_WAITING_FOREVER);
	/* */
	rt_kprintf("Step_Start_Thread_8: Go Back Finally\n");
	
	rt_kprintf("**********\n");
	
	rt_thread_mdelay(20);
	
}
/* */
void STP_Start_Thread_8_Create(void)
{

	STP_Start_8_tid = rt_thread_create("STP_Start_Thread_8",
																			STP_Start_Thread_8, RT_NULL,
																			THREAD_STACK_SIZE,
																			THREAD_PRIORITY - 20, THREAD_TIMESLICE);

	if (STP_Start_8_tid != RT_NULL)
	{
		rt_thread_startup(STP_Start_8_tid);
	}
	else rt_kprintf("STP_Start_Thread_8 create fail\n");

	return ;

}
/* */
// MSH_CMD_EXPORT(STP_Start_Thread_8_Create, STP_Start_Thread_8_Create);

/****************************************  ****************************************/
/* */
static void STP_Start_Thread_9(void *parameter)
{
	
	rt_kprintf("get in Step_Start_Thread_9: \n");
	
	/* */
	rt_kprintf("Step_Start_Thread_9: \n");
	
	rt_kprintf("**********\n");
	
	rt_thread_mdelay(20);
	
}
/* */
void STP_Start_Thread_9_Create(void)
{

	STP_Start_9_tid = rt_thread_create("STP_Start_Thread_9",
																			STP_Start_Thread_9, RT_NULL,
																			THREAD_STACK_SIZE,
																			THREAD_PRIORITY - 20, THREAD_TIMESLICE);

	if (STP_Start_9_tid != RT_NULL)
	{
		rt_thread_startup(STP_Start_9_tid);
	}
	else rt_kprintf("STP_Start_Thread_9 create fail\n");

	return ;

}
/* */
// MSH_CMD_EXPORT(STP_Start_Thread_9_Create, STP_Start_Thread_9_Create);
