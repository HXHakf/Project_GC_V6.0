#include "Y_Plot.h"
#include "STEPER.h"

char usart_readbuff[30] = {0};

void Y_Plot_RxHandler(uint8_t temp)
{

  static uint8_t count = 0;
	
	if(temp == '#') 
	{
		usart_readbuff[count] = '#';

		// sscanf("P = %f, I = %f, D = %f #", &());
		rt_kprintf(usart_readbuff);
		
		count = 0;
	}
	else
	{
		usart_readbuff[count] = temp;
		count++;
		if(count >= 30) count = 0;
	}
	
}

// void Y_Plot_Channel_Set(uint8_t Channel_ID, uint8_t *Channel_Name, )

void send_wave(void)
{

  uint8_t frameNameHead[] = "AABBCC";
  uint8_t frameNameEnd[] = "CCBBAA";
  
  uint8_t frameDataHead[] = "DDEEFF";
  uint8_t frameDataEnd[] = "FFEEDD";
  
  uint8_t name[] = {"Px,Py,Alt_c"};
  
  float channels[3];
	
  channels[0] = STP_CAR.Px;
  channels[1] = STP_CAR.Py;
  channels[2] = STP_CAR.Alt_c;

  HAL_UART_Transmit(VIS_USART, frameNameHead, sizeof(frameNameHead)-1, 0xFFFFF);
  HAL_UART_Transmit(VIS_USART, name, sizeof(name)-1, 0xFFFFF);
  HAL_UART_Transmit(VIS_USART, frameNameEnd, sizeof(frameNameEnd)-1, 0xFFFFF);
														 
  HAL_UART_Transmit(VIS_USART, frameDataHead, sizeof(frameDataHead)-1, 0xFFFFF);
  HAL_UART_Transmit(VIS_USART, (uint8_t*)channels, sizeof(channels), 0xFFFFF);
  HAL_UART_Transmit(VIS_USART, frameDataEnd, sizeof(frameDataEnd)-1, 0xFFFFF);
  
}

