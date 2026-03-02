#include "k230.h"
#include <string.h>

UART_Parser k230_parser;
uint8_t k230_byte;
VIS_MES_t VIS_MES;

// 初始化解析器
void k230_Parser_Init(UART_Parser* k230_parser) {
    k230_parser->state = STATE_WAIT_HEADER1;
    k230_parser->data_length = 0;
    k230_parser->data_index = 0;
    memset(k230_parser->data_buffer, 0, MAX_DATA_LEN);
}



// UART接收回调函数
void K230_RX(UART_HandleTypeDef *huart) {

	 // rt_kprintf("%x\n", k230_byte);
	switch (k230_parser.state) {
			case STATE_WAIT_HEADER1:
					if (k230_byte == 0xAA) {
							k230_parser.state = STATE_WAIT_HEADER2;
					}
					break;

			case STATE_WAIT_HEADER2:
					if (k230_byte == 0x55) {
							k230_parser.state = STATE_READ_LENGTH;
					} else {
							k230_parser.state = STATE_WAIT_HEADER1;
					}

					break;

			case STATE_READ_LENGTH:

					k230_parser.data_length = k230_byte;
					if (k230_parser.data_length > MAX_DATA_LEN) {
							// 数据过长，重置解析器
							k230_Parser_Init(&k230_parser);

					} else {
							k230_parser.data_index = 0;
							k230_parser.state = STATE_READ_DATA;
					}
					break;

			case STATE_READ_DATA:

					k230_parser.data_buffer[k230_parser.data_index++] = k230_byte;
					if (k230_parser.data_index >= k230_parser.data_length) {
							k230_parser.state = STATE_WAIT_TAIL1;
					}
					break;
			 case STATE_WAIT_TAIL1:
					 if (k230_byte == 0x55) {
							k230_parser.state = STATE_WAIT_TAIL2;
					}
					break;
			case STATE_WAIT_TAIL2:
					if (k230_byte == 0xAA) {
							// 完整帧接收完成，处理数据

							ProcessFrame(k230_parser.data_buffer, k230_parser.data_length);
							k230_Parser_Init(&k230_parser); // 重置解析器
					}
					break;
			default:
					k230_Parser_Init(&k230_parser);
					break;
	}

	HAL_UART_Receive_IT(huart, &k230_byte, 1); // 重新启用中断
}

// 处理完整帧数据
void ProcessFrame(uint8_t* data, uint8_t length) {
    if (length < 1) {return;}
// rt_kprintf("1\r\n");
    // 颜色识别结果
    if (data[0] == 0x00 && length == 2) {
        switch (data[1]) {
            case 0x01:
								rt_kprintf("R");
								VIS_MES.Now_Color = 0x01;
                break;
            case 0x02:
								rt_kprintf("G");
								VIS_MES.Now_Color = 0x02;
                break;
            case 0x04:
								rt_kprintf("B");
								VIS_MES.Now_Color = 0x03;
                break;
            default:

                break;
        }

				rt_sem_release(VIS_Sem);
    }
		//物料顺时针旋转顺序
		 else if (length == 6) {

			 VIS_MES.Color_Rank[0] = data[1];
			 VIS_MES.Color_Rank[1] = data[3];
			 VIS_MES.Color_Rank[2] = data[5];

			 if(data[1] + data[3] + data[5] == 6 && data[1] != data[5] && data[1] != data[3] && data[5] != data[3])
			 {
				 rt_sem_release(VIS_Sem);
			 }
			 
			 rt_kprintf("Rank: %d %d %d \r\n", VIS_MES.Color_Rank[0], VIS_MES.Color_Rank[1], VIS_MES.Color_Rank[2]);
			
		 }
		
    // 新格式坐标数据：AA 55 [x_num][x_rem][y_num][y_rem] 55 AA
    else if (length == 4) { // 数据部分固定4字节
        uint8_t x_num = data[0];
        uint8_t x_remainder = data[1];
        uint8_t y_num = data[2];
        uint8_t y_remainder = data[3];

        int16_t actual_y = x_num * 255 + x_remainder;
        int16_t actual_x = y_num * 255 + y_remainder;

				if(actual_x != 0 && actual_y != 0)
				{
					VIS_MES.Pos_X_CR = actual_x;
					VIS_MES.Pos_Y_CR = actual_y;

					rt_kprintf("%d %d %d %d \r\n", x_num, x_remainder, y_num, y_remainder);
					rt_kprintf("VIS K230 CR: x = %d, y = %d\n", (int)VIS_MES.Pos_X_CR, (int)VIS_MES.Pos_Y_CR);

					rt_sem_release(VIS_Sem);
				}
				else rt_kprintf("x:%d, y:%d\n", actual_x, actual_y);
    }
    // 终止指令
    else if (data[0] == 0xEE && length == 1) {
        rt_kprintf("stopped\n");
    }
}

/* */
void VIS_Send_cmd(RA_Command cmd)
{

	uint8_t Data_Pack[6];

	Data_Pack[0] = 0xAA;
	Data_Pack[1] = 0x55;
	Data_Pack[2] = 0x01;
	Data_Pack[3] = cmd;
	Data_Pack[4] = 0x55;
	Data_Pack[5] = 0xAA;

	HAL_UART_Transmit(VIS_USART, Data_Pack, 6, 0xFF);

}

void LED(void)
{

	HAL_GPIO_TogglePin(GPIOE, GPIO_PIN_9);

}
MSH_CMD_EXPORT(LED, LED);
