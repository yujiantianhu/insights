/*--------------------------------------------------------------------------*/
/* the includes */
#include "app.h"

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */
extern uint8_t idle_flag;
/*--------------------------------------------------------------------------*/
/* the functions */

// the API functions
//! \brief     Delay
//! \param[in] None
//! \param[out] None
void Float_LED(void)
{

}

//! \brief     Redraw_Mainmenu
//! \param[in] None
//! \param[out] None
void Redraw_Mainmenu(void)
{
	uint16_t Word_Color;
	Word_Color = RED;
	LCD_Multiwordsprintf(10,50,90,70,font_size16,Word_Color,end_mode,"智能che控制仪");
	LCD_Multiwordsprintf(10,100,90,130,font_size24,Word_Color,end_mode,"智能车控制仪");
	LCD_Oneimageprintf(20,20,pic_width40,pic_height40,gImage_qq);
	delay_ms(1500);
}

//! \brief     Num_Test
//! \param[in] None
//! \param[out] None
void Num_Test(void)
{
	
}

//! \brief     Font_Test
//! \param[in] None
//! \param[out] None
void Font_Test(void)
{

}

//! \brief     Color_Test
//! \param[in] None
//! \param[out] None
void Color_Test(void)
{
	LCD_Clear(BLUE);
	delay_ms(1800);	
	
	LCD_Clear(WHITE);
	delay_ms(1800);	
	
	LCD_Clear(BLACK);
	delay_ms(1800);	
	
	LCD_Clear(RED);
	delay_ms(1800);	
	
	LCD_Clear(GREEN);
	delay_ms(1800);			
}

//! \brief     QDTFT_Test_Demo
//! \param[in] None
//! \param[out] None
void QDTFT_Test_Demo(void)
{
	LCD_LED_SET;
	//Color_Test();	
	Redraw_Mainmenu();
}

//! \brief     Touch_test
//! \param[in] None
//! \param[out] None
void Touch_test(void)
{
	static uint8_t temp = 0;
	static uint32_t x = 0, y = 0; 
	static uint8_t xarray[10] = {0}, yarray[10] = {0}, t = 0, j, k = 0;
	TP_LCD_Coordinate_Typedef tp_v = TPLCD_Value_Initial;
	
	if(!temp)
	{
//		TP_LCD_Ajust(&tp_v);				/* 触摸屏校正函数 */
		LCD_Clear(GRAY0);
		LCD_DrawButtonUp(20, 100, 60, 125);
		temp = 1;
	}
	
	Read_TP_LCD_KeyStatus(&tp_v);
		
	if(tp_v.keystatus)
	{
		x = tp_v.new_xplox;
		y = tp_v.new_yplox;
		
		if((tp_v.new_xplox >= 20) && (tp_v.new_xplox <= 60) && (tp_v.new_yplox >= 100) && (tp_v.new_yplox <= 125))
		{
			LCD_DrawButtonDown(20, 100, 60, 125);
		}
		
		while(t < 2)
		{
			t ++;
			if(t == 1)
			{
				x = x;
			}	
			else if(t == 2)
			{
				x = y;
			}
			
			if(x >= 1000000)
			{
				j = x / 1000000;
				x = x - j * 1000000;
				*(xarray + k) = j + '0';
				k ++;
			}
			if(x >= 100000)
			{
				j = x / 100000;
				x = x - j * 100000;
				*(xarray + k) = j + '0';
				k ++;
			}				
			if(x >= 10000)
			{
				j = x / 10000;
				x = x - j * 10000;
				*(xarray + k) = j + '0';
				k ++;
			}
			if(x >= 1000)
			{
				j = x / 1000;
				x = x - j * 1000;
				*(xarray + k) = j + '0';
				k ++;
			}
			if(x >= 100)
			{
				j = x / 100;
				x = x - j * 100;
				*(xarray + k) = j + '0';
				k ++;
			}
			if(x >= 10)
			{
				j = x / 10;
				x = x - j * 10;
				*(xarray + k) = j + '0';
				k ++;				
			}
			j = x;
			*(xarray + k) = j + '0';
			*(xarray + k + 1) = 0;
			k = 0;		
			if(t == 1)
			{
				LCD_ClearWindows(100,140,240,156,GRAY0);
				LCD_Multiwordsprintf(100,140,235,156,font_size16,RED,end_mode,xarray);	
			}	
			else if(t == 2)
			{
				LCD_ClearWindows(100,160,240,176,GRAY0);
				LCD_Multiwordsprintf(100,160,235,176,font_size16,RED,end_mode,xarray);	
			}						
		}
				
		PDout(2) = 0;		
	}
	else
	{
		for(t = 0; t < 10; t ++)
		{
			*(xarray + t) = 0;
		}
		t = 0;
		LCD_DrawButtonUp(20, 100, 60, 125);
		PAout(8) = 1;
		PDout(2) = 1;
	}
}

//! \brief     Get_TouchKey_Status
//! \param[in] None
//! \param[out] None
void Get_TouchKey_Status(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, TP_LCD_Coordinate_Typedef *tp_value, ShowParameterTypedef* KeyStatusSave, uint8_t Key_Mode)
{
	if((tp_value->new_xplox > x1) && (tp_value->new_xplox < x2) && (tp_value->new_yplox > y1) && (tp_value->new_yplox < y2))
	{
		if(tp_value->keystatus)
		{
			LCD_DrawButtonDown(x1,y1,x2,y2);
			KeyStatusSave->Control_Mode = Key_Mode;
		}
		else
		{
			LCD_DrawButtonUp(x1,y1,x2,y2);
			tp_value->new_xplox = 0;
			tp_value->new_yplox = 0;
		}
	}
}

//! \brief     Get_LightKey_Status
//! \param[in] None
//! \param[out] None
void Get_LightKey_Status(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, TP_LCD_Coordinate_Typedef *tp_value, ShowParameterTypedef* KeyStatusSave, uint8_t Key_Mode)
{
	static uint8_t TP_KeyMode = 0;
	if((tp_value->new_xplox > x1) && (tp_value->new_xplox < x2) && (tp_value->new_yplox > y1) && (tp_value->new_yplox < y2))
	{
		if((tp_value->keystatus) && (!TP_KeyMode))
		{
			TP_KeyMode = 1;
			if(KeyStatusSave->Light_Switch == 0)
			{
				LCD_DrawButtonDown(x1,y1,x2,y2);
				KeyStatusSave->Light_Switch = Key_Mode;
			}
			else
			{
				LCD_DrawButtonUp(x1,y1,x2,y2);
				KeyStatusSave->Light_Switch = 0;
			}
		}
	}
	if((!tp_value->keystatus) && (TP_KeyMode))
	{
		TP_KeyMode = 0;
	}
}

//! \brief     ZigBee_Test
//! \param[in] None
//! \param[out] None
void ZigBee_Test(void)
{
	uint8_t ch = 0x00;
	Usart_SendByte(ZigBee_USARTx, '1');
	
	while(1)
	{
//		ch = Usart_ReceiveByte(ZigBee_USARTx);
		delay_ms(500);
//		
//		if(ch == '1')
//		{
//			BLUE_LED_SET;
//			RED_LED_CLR;
//			Usart_SendByte(ZigBee_USARTx, '2');
//		}
//		else if(ch == '2')
//		{
//			BLUE_LED_CLR;
//			RED_LED_SET;
//			Usart_SendByte(ZigBee_USARTx, '1');
//		}
		
		Usart_SendByte(ZigBee_USARTx, '1');
		printf("\r\n hello \r\n");
	}
}

//! \brief     ZigBee_Test
//! \param[in] None
//! \param[out] None
void ZigBee_ReTest(void)
{
	uint16_t word_color = BLACK;
	uint16_t clear_color = WHITE;
	static uint8_t Recieve_fVehicleInfor = 0x00;
	static uint8_t ReceiveNSBuf[20] = {0}, ReceiveEWBuf[20] = {0};
	static uint8_t ReceiveTempBuf[8] = {0}, Vehicle_Mode = 0x00;
	static uint8_t ReceiveSpeedBuf[10] = {0};
	
	LCD_Clear(clear_color);
	while(True)
	{
		/* 
			建议设置，只有在执行了本程序后，才允许打开DMA接收。同时，发送方也要设置好各数据流的间隔时间。
			希望在接收到数据后，第一个接收的字符符合开头协议。
			对于空闲接收中断，一定是接收完一组字符串才停止，这样一来不会丢失数据帧，从而导致误判；
			使用DMA，CPU主程序与接收数据互不矛盾，两者同时进行，保证实时性。
			但若发送方数据传送的间隔时间设置不好，很容易导致两种情况：
				数据前后覆盖。如：前一段数据发送过来，而本程序未能及时处理，后一段数据便发送过来。常见于后一段数据长度较短的情况，
				此时数组前几位数据被新数据覆盖。但是这并不会导致数据输出错误，因为空闲中断的原因，接收到的数据一定完整，故结束符
				'\0'必定存在，使数据输出时有界可断。但前一段数据极易失去，可能几乎都无法正常转存，也不能输出显示。
			End---
 		 */
		if(idle_flag)
		{
			idle_flag = 0;
			Recieve_fVehicleInfor = *ZigBee_Rx_Buf;
			switch(Recieve_fVehicleInfor)
			{
				case GPS_BDS_NSPriority:
					arraydata_Move(ReceiveNSBuf, ZigBee_Rx_Buf + 1, 0);
					LCD_ClearWindows(50,200,205,220,clear_color); 
					LCD_Multiwordsprintf(50,200,200,216,font_size16,word_color,end_mode,ReceiveNSBuf);
					//Usart_SendString(Debug_USARTx, ReceiveNSBuf);
					break;
				case GPS_BDS_EWPriority:
					arraydata_Move(ReceiveEWBuf, ZigBee_Rx_Buf + 1, 0);
					LCD_ClearWindows(50,180,205,200,clear_color); 
					LCD_Multiwordsprintf(50,180,200,196,font_size16,word_color,end_mode,ReceiveEWBuf);
					//Usart_SendString(Debug_USARTx, ReceiveEWBuf);
					break;
				case Temp_Priority:
					arraydata_Move(ReceiveTempBuf, ZigBee_Rx_Buf + 1, 0);
					LCD_ClearWindows(50,160,165,180,clear_color); 
					LCD_Multiwordsprintf(50,160,160,180,font_size16,word_color,end_mode,ReceiveTempBuf);
					break;		
				case Vehicle_Speed_Priority:
					arraydata_Move(ReceiveSpeedBuf, ZigBee_Rx_Buf + 1, 9);
					LCD_ClearWindows(50,140,165,160,clear_color); 
					LCD_Multiwordsprintf(50,140,160,160,font_size16,word_color,end_mode,ReceiveSpeedBuf);
					break;	
				default:break;
			}
			
			DMA_ZigBee_ReceiveEnable();
		}
	}
}


//end of file
