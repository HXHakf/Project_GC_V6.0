#include "stm32f4xx_hal.h"    // 根据你的MCU型号选择对应的HAL头文件
#include "rtthread.h"
#include "finsh.h"
#include <string.h>

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;

/**
 * @brief  通过 HAL 直接发送数据到指定串口
 * @param  uart_name: 串口名称，例如 "uart1" 或 "uart2"
 * @param  data: 要发送的数据字符串
 * @retval None
 */
static void uart_send(const char *uart_name, const char *data)
{
    if (strcmp(uart_name, "uart1") == 0)
    {
        // 通过HAL库发送数据，超时时间可以根据需要调整
        HAL_UART_Transmit(&huart1, (uint8_t *)data, strlen(data), HAL_MAX_DELAY);
        rt_kprintf("Sent to UART1: %s\n", data);
    }
    else if (strcmp(uart_name, "uart2") == 0)
    {
        HAL_UART_Transmit(&huart2, (uint8_t *)data, strlen(data), HAL_MAX_DELAY);
        rt_kprintf("Sent to UART2: %s\n", data);
    }
    else
    {
        rt_kprintf("Invalid UART port! Use \"uart1\" or \"uart2\".\n");
    }
}

/**
 * @brief FinSH 命令，格式：send_uart <uart_name> <data>
 *
 * 示例：
 *      send_uart uart1 "hello"
 */
static void send_uart(int argc, char **argv)
{
    if (argc != 3)
    {
        rt_kprintf("Usage: send_uart <uart_name> <data>\n");
        return;
    }
    
    uart_send(argv[1], argv[2]);
}
MSH_CMD_EXPORT(send_uart, Send data via UART using HAL);

/* 可选：创建一个线程，仅用于其它系统任务或保持系统运行 */
static void uart_thread_entry(void *parameter)
{
    rt_kprintf("UART thread started.\n");
    while (1)
    {
        rt_thread_mdelay(1000);
    }
}

/* 线程示例 */
int uart_thread(void)
{
     rt_thread_t thread = rt_thread_create("uart_thread",
                                            uart_thread_entry,
                                            RT_NULL,
                                            1024,
                                            10,
                                            5);
    return 0;
}
/* 导出到 msh 命令列表中 */
MSH_CMD_EXPORT(uart_thread, uart thread);
