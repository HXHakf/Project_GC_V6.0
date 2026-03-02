#include "InterDef.h"
#include "Wit_Handle.h"
#include "fifo.h"
#include "LobotServoController.h"
#include "MTF-01.h"
#include "k230.h"

void ON(void);
	
static uint8_t STP_Data_N = 0;
static uint8_t STP_Data_Num = 0;

uint8_t UART_MTF_01_Byte;

extern uint8_t STP_ReByte;
extern uint8_t STP_ReData[8];

uint8_t pid_Res;

uint8_t Res;

uint8_t Start_Byte;

uint8_t Recv_Buf[30];

extern uint8_t UART_RX_BUF[16];

u8 recv_ok = 0;       //接收完成标志
u8 uart_buf[32]={0};  //用于保存串口数据
u8 uart_cnt=0;        //用于定位串口数据的位置

static rt_thread_t Uart_Handle_tid = RT_NULL;
/* */
static void Uart_Handle_Thread(void *parameter)
{

	// rt_err_t result;

	rt_kprintf("get in Uart_Handle thread\n");

	while (1)
	{
		rt_sem_take(Uart_Handle_Sem, RT_WAITING_FOREVER);

		// rt_kprintf("%d ", STP_ReData[STP_Data_Num]);
		
		if(STP_ReData[1] != 0x36)
		{
			rt_kprintf("Read Byte fail :STP_Data_Num = 1, continuing\n");
		}
		else if(STP_ReData[1] == 0x00 && STP_ReData[2] == 0xEE && STP_ReData[3] == 0x6B)
		{
			rt_kprintf("STP_Pos_Read fail\n");

			STP_Data_Num = 0;

			rt_sem_release(STP_Pos_Read_Addr_Sem);
		}
		else
		{
			if(STP_ReData[7] == 0x6B)
			{
				STP_Pos[STP_ReData[0] - 1] = (int32_t)(STP_ReData[3] << 24) |
																		 (int32_t)(STP_ReData[4] << 16) |
																		 (int32_t)(STP_ReData[5] << 8)  |
																		 (int32_t)(STP_ReData[6] << 0);
				
				STP_Pos[STP_ReData[0] - 1] *= (-2 * STP_ReData[2] + 1);
				
				if(STP_ReData[0] == 2 || STP_ReData[0] == 3) STP_Pos[STP_ReData[0] - 1] *= -1;

				// for(uint8_t i = 0; i < 8; i++) rt_kprintf("%d ", STP_ReData[i]);

				// rt_kprintf("\n");

				// rt_kprintf("STP%d_Pos_Read : %d\n", STP_ReData[0], STP_Pos[STP_ReData[0] - 1]);
			}
			else
			{
				rt_kprintf("STP%d_Pos_Read fail\n", STP_ReData[0]);
				
				for(uint8_t i = 0; i < 8; i++) rt_kprintf("%d ", STP_ReData[i]);
				
				rt_kprintf("\n");
			}
		}

		STP_Data_Num = 0;
			
		STP_Data_N = 0;
		
		rt_sem_release(STP_Pos_Read_Addr_Sem);
	}

}
/* */
void Uart_Handle_Thread_Create(void)
{

	Uart_Handle_tid = rt_thread_create("Uart_Handle_Thread",
																		Uart_Handle_Thread, RT_NULL,
																		THREAD_STACK_SIZE,
																		THREAD_PRIORITY - 6, THREAD_TIMESLICE);

	if (Uart_Handle_tid != RT_NULL) rt_thread_startup(Uart_Handle_tid);
	else rt_kprintf("Uart_Handle_Thread create fail\n");

	return ;

}
/* */
// MSH_CMD_EXPORT(Uart_Handle_Thread_Create, Uart_Handle_Thread_Create thread);

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

	if(huart == SPT_USART)
	{
		// fifo_enQueue(received_byte);

		// STP_ReData[STP_Data_N] = STP_ReByte;

		// STP_Data_N++;

		// HAL_UART_Receive_IT(SPT_USART, &STP_ReByte, 1);
		
		// rt_sem_release(Uart_Handle_Sem);

		/*
		STP_Pos_Read_Handle(STP_ReByte);
		
		rt_kprintf("%d\n", STP_ReByte);

		HAL_UART_Receive_IT(SPT_USART, &STP_ReByte, 1);
		*/
		
		if(STP_ReData[1] == 0x36) rt_sem_release(Uart_Handle_Sem);
	}

//	if(huart == MTF_01_UART)
//	{
////		MTF_01_Handle(UART_MTF_01_Byte);

////		HAL_UART_Receive_IT(MTF_01_UART, &UART_MTF_01_Byte, 1);
//	
//	}

	if(huart==MTF_01_UART)
	{
		if(Start_Byte == 0x01) ON();
	}
	
	if(huart == SEV_UART)
	{
    //接收数据
		HAL_UART_Receive_IT(SEV_UART, &UART_MTF_01_Byte, 1);
	    //将接收到的数据依次保存到数组里
		uart_buf[uart_cnt++] = UART_MTF_01_Byte;
		//GM65模块发完一组数据后会自动发送一个回车符，所以通过检测是否接受到回车来判断数据是否接收完成
		if(uart_cnt==7) 
		{
			for(uint8_t i = 0; i < 8; i++) {
				VIS_MES.Color_List[i] = uart_buf[i] - 48;				
			}
		}	
		
		// __HAL_UART_CLEAR_FLAG(&huart4, UART_FLAG_RXNE);
	}
	
	if(huart == VIS_USART)
	{
		
//		Y_Plot_RxHandler(pid_Res);
//		
//		HAL_UART_Receive_IT(VIS_USART,&pid_Res,1);

			K230_RX(VIS_USART);
	}
	
	if(huart == JY901B_USART)
	{
		
		// rt_kprintf("JY901B_USART\n");
		
		WitSerialDataIn(JY901_RxBuffer);
		
		HAL_UART_Receive_IT(JY901B_USART, &JY901_RxBuffer, 1);
	}

}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{

	if(huart == &huart3)
	{		
//		rt_kprintf("%d \r\n", Size);
//		
//		for(uint8_t i = 0; i < 9; i++) rt_kprintf("%d ", Recv_Buf[i]);
//		
//		rt_kprintf("\r\n");
		
		ProcessFrame(Recv_Buf + 3, Size - 5);

		HAL_UARTEx_ReceiveToIdle_IT(&huart3, Recv_Buf, 30);
	}

}
