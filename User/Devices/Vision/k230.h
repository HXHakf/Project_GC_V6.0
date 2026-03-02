#ifndef __K230_H
#define __K230_H

#include "main.h"
#include "InterDef.h"

// 定义最大数据长度
#define MAX_DATA_LEN 255

// 解析器状态枚举
typedef enum {
    STATE_WAIT_HEADER1,
    STATE_WAIT_HEADER2,
    STATE_READ_LENGTH,
    STATE_READ_DATA,
	  STATE_WAIT_TAIL1,
    STATE_WAIT_TAIL2,
	
} ParserState;

// 解析器结构体
typedef struct {
    ParserState state;
    uint8_t data_length;
    uint8_t data_index;
    uint8_t data_buffer[MAX_DATA_LEN];
} UART_Parser;


typedef enum {
    CMD_COLOR_DETECT = 0xBB,
    CMD_CIRCLE_DETECT = 0xCC,
		CMD_COLOR_CIRCLE_DETECT = 0xDD,
    CMD_STOP = 0xEE
} K230_Command;

typedef enum {
    RA_CMD_COLOR_DETECT = 0xBB,
    RA_CMD_CIRCLE_DETECT = 0xCC,
		RA_CMD_COLOR_CIRCLE_DETECT = 0xEE,
		RA_CMD_DM_CIRCLE_DETECT = 0x44,
		RA_CMD_ALL_COLOR_DETECT = 0x55,
	  RA_CMD_STOP = 0xFF
} RA_Command;

typedef struct
{

	uint8_t List_Num;
	uint8_t Color_List[7];
	
	uint8_t Now_Color;
	
	float Pos_X_CR;
	float Pos_Y_CR;

	float YAW_CR;
	
	uint8_t Color_Rank[3];

}VIS_MES_t;

extern UART_Parser k230_parser;
extern uint8_t k230_byte;
extern VIS_MES_t VIS_MES;

void k230_Parser_Init(UART_Parser* k230_parser);
void ProcessFrame(uint8_t* data, uint8_t length);
void K230_RX(UART_HandleTypeDef *huart);
void VIS_Send_cmd(RA_Command cmd);
void LED(void);

#endif
