#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "IC.h"
#include "key.h"
#include "OLED.h"
#include "NRF24L01.h"
#include "TIMER.h"

uint32_t Last_liquid_freq;
uint32_t Liquid_freq;
uint8_t  Drops_per_minute;

int main(void)
{
	Key_Init();
	LED_Init();
	NRF24L01_Init();
	OLED_Init();
	IC_Init();
	Timer_Init();
	
	while (1)
	{
		NRF24L01_TxPacket[0] = Drops_per_minute;
		if(Key_GetNum() == 1)
		{
			NRF24L01_TxPacket[1] = 1;
		}
		else
		{
			NRF24L01_TxPacket[1] = 0;	
		}
		
		Delay_ms(30);
		NRF24L01_Send();
	}
}

//使用TIM2作为1秒的定时器
void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		if(IC_IsSignalPresent() == 0)			//没有信号, 就将当前频率赋值为0
        {
            Liquid_freq = 0;  
        }
        else									//有信号, 才获取频率
        {
            Last_liquid_freq = Liquid_freq;
            Liquid_freq = IC_GetFreq();
        }
        Drops_per_minute = Liquid_freq * 60;	//滴速(每分钟多少滴)
		
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}

