#ifndef __USAR_SEMAPHORE_H
#define __USAR_SEMAPHORE_H

#include "main.h"

void User_Semaphore_Create(void);
void User_Mutex_Create(void);

extern rt_sem_t Uart_Handle_Sem;

extern rt_sem_t STP_Start_Sem;
extern rt_sem_t STP_Finally_Sem;
extern rt_sem_t STP_Pos_Read_Addr_Sem;
extern rt_sem_t Servo_Finally_Sem;
extern rt_sem_t Circle_Start_Sem;
extern rt_sem_t Circle_Finally_Sem;
extern rt_sem_t VIS_Sem;

extern rt_mutex_t STP_Pos_Read_Mutex;

#endif
