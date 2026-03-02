#ifndef __INTERDEF_H
#define __INTERDEF_H

#include "main.h"
#include "gpio.h"
#include "usart.h"
#include "rtthread.h"

/* SPT_DEV_DEF_T */
#define SPT_USART												&huart2

#define STP_DIR1_GPIOx									GPIOE
#define STP_DIR1_PIN										GPIO_PIN_1

#define STP_DIR2_GPIOx									GPIOC
#define STP_DIR2_PIN										GPIO_PIN_2

#define STP_DIR3_GPIOx									GPIOC
#define STP_DIR3_PIN										GPIO_PIN_0

#define STP_DIR4_GPIOx									GPIOE
#define STP_DIR4_PIN										GPIO_PIN_3

#define STP_DIR5_GPIOx									GPIOE
#define STP_DIR5_PIN										GPIO_PIN_5

/* VIS_DEV_DEF_T */
#define VIS_USART												&huart3

/* SEV_DEV_DEF_T */
#define SEV_UART												&huart4

#define SEV_1_TIM												&htim2
#define SEV_1_PWM_CHx							 			TIM_CHANNEL_1
 
#define SEV_2_TIM												&htim2
#define SEV_2_PWM_CHx										TIM_CHANNEL_2

#define SEV_3_TIM												&htim2
#define SEV_3_PWM_CHx										TIM_CHANNEL_3

#define SEV_4_TIM												&htim2
#define SEV_4_PWM_CHx										TIM_CHANNEL_4

/* UART_Ex_DEV_DEF_T */
#define MTF_01_UART											&huart5

/* JY901B_DEV_DEF_T */
#define JY901B_USART										&huart6

/* OLED_DEV_DEF_T */
#define OLED_SCL_GPIOx									GPIOB
#define OLED_SCL_PIN										GPIO_PIN_6

#define OLED_SDA_GPIOx									GPIOB
#define OLED_SDA_PIN										GPIO_PIN_7

// #define PI															3.1415926f

//#define WHEEL_DIAMETER          				9.70f
//#define WHELL_TRACK_CALI								15.2f
//#define CAR_W_RX												9.65f
//#define CAR_W_RY												11.25f
//#define CAR_WIDTH												27.0f
//#define CAR_LENGTH											29.0f
//#define CAR_Circle_Center								36.75f

#define WHEEL_DIAMETER          				8.0f						
#define WHELL_TRACK_CALI								15.2f						//my
#define CAR_W_RX												9.65f						//my
#define CAR_W_RY												11.25f					//my
#define CAR_WIDTH												25.5f						//有垫片是26.3
#define CAR_LENGTH											27.7f
#define CAR_Circle_Center								36.75f					//my

#define Color_DIS												15.0f

#define VIS_WLP_Circle_X								289.0f
#define VIS_WLP_Circle_Y								258.0f

#define VIS_Color_Circle_X							310.0f
#define VIS_Color_Circle_Y							259.0f

#define Slide_Pos_Orgin									0
#define Slide_Pos_YP										-6600
#define Slide_Pos_DM
#define Slide_Pos_Botton								-12700

#define Error_X													0.0f
#define Error_Y													6.0f

#define THREAD_PRIORITY         				25		//越小越高
#define THREAD_STACK_SIZE       				512
#define THREAD_TIMESLICE        				5

#endif
