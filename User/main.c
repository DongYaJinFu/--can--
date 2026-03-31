#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "key.h"
#include "OLED.h"
#include "MyCAN.h"

uint8_t Key_num = 0;

uint32_t Send_ID = 0x111;
uint8_t Send_Length = 2;
uint8_t Send_Data[8] = {0x12, 0x34};

uint32_t Receive_ID;
uint8_t Receive_Length;
uint8_t Receive_Data[8];
int main(void)
{
	Key_Init();
	OLED_Init();
	MyCAN_Init();


	OLED_ShowString(0, 0, "TxID:", OLED_6X8);
	OLED_ShowString(0, 10, "RxID:", OLED_6X8);
	OLED_ShowString(0, 20, "TxLength:", OLED_6X8);
	OLED_ShowString(0, 30, "RxLength:", OLED_6X8);
	OLED_ShowString(0, 40, "TxData:", OLED_6X8);
	OLED_ShowString(0, 50, "RxData:", OLED_6X8);
	while (1)
	{
		Key_num = Key_GetNum();
		if(Key_num == 1)
		{
			Send_Data[0]++;
			Send_Data[1]++;
			MyCAN_Transmit(Send_ID, Send_Length, Send_Data);
		}
		

		if(MyCAN_ReceiveFlag())
		{
			MyCAN_Receive(&Receive_ID, &Receive_Length, Receive_Data);
		}

		OLED_ShowHexNum(56, 0, Send_ID, 3, OLED_6X8);
		OLED_ShowHexNum(56, 10, Receive_ID, 3, OLED_6X8);
		OLED_ShowHexNum(56, 20, Send_Length, 1, OLED_6X8);
		OLED_ShowHexNum(56, 30, Receive_Length, 1, OLED_6X8);
		OLED_ShowHexNum(56, 40, Send_Data[0], 2, OLED_6X8);
		OLED_ShowHexNum(74, 40, Send_Data[1], 2, OLED_6X8);
		OLED_ShowHexNum(56, 50, Receive_Data[0], 2, OLED_6X8);
		OLED_ShowHexNum(74, 50, Receive_Data[1], 2, OLED_6X8);
		OLED_Update();
	}
}



