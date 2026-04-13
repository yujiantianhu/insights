/*--------------------------------------------------------------------------*/
/* the includes */
#include "app.h"
#include "rtthread.h"
/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */
/* 定义消息队列控制块 */
rt_mq_t test_mq = RT_NULL;
/* 定义信号量控制块 */
rt_sem_t test_sem = RT_NULL;

uint8_t idle_flag = 0;
ShowParameterTypedef vehicle_value =
{
	NoLight,0,0,0,
	{},{},{},{},{},{},
};
TP_LCD_Coordinate_Typedef tp_value = TPLCD_Value_Initial;

static rt_thread_t Main_Menu_Control_thread = RT_NULL;
static rt_thread_t Vehicle_Control_thread = RT_NULL;
static rt_thread_t ZigBee_thread = RT_NULL;

/*--------------------------------------------------------------------------*/
/* the functions */

// **************************************************************************
/*
任务1：主菜单控制电机启停与转向、测速与控速，采用触摸屏按钮点动，无线发送
任务2：循环等待信号传送
*/
// the API
//! \brief     RTOSTaskStart
//! \param[in] None
//! \param[out] None
void OS_ThreadStart(void)
{
	static int8_t thread_prg;
	thread_prg ++;
	thread_prg = AppTaskStart();	
}

//! \brief     AppTaskStart
//! \param[in] None
//! \param[out] None
static int16_t AppTaskStart(void)
{	
//	/* 创建一个消息队列 */
//	test_mq = rt_mq_create("test_mq",	/* 消息队列名字 */
//					4,     				/* 消息的最大长度 */
//					2,					/* 消息队列的最大容量 */
//					RT_IPC_FLAG_FIFO);	/* 队列模式 FIFO(0x00)*/
//	if (test_mq != RT_NULL)

//	/* 创建一个信号量 */
//	test_sem = rt_sem_create("test_sem",/* 消息队列名字 */
//					0,    				/* 信号量初始值，默认有一个信号量 */
//					RT_IPC_FLAG_FIFO); 	/* 信号量模式 FIFO(0x00)*/
//	if (test_sem != RT_NULL)

	Main_Menu_Control_thread =
	rt_thread_create( "Main_Menu_Control",
			Main_Menu_Control_thread_entry,
			RT_NULL,
			Main_menu_Start_Sik_Size,
			Main_menu_thread_priority,
			Main_menu_thread_schedule);
	if(Main_Menu_Control_thread != RT_NULL)
		rt_thread_startup(Main_Menu_Control_thread);
	else
		return -1;
	
	Vehicle_Control_thread =
	rt_thread_create( "Vehicle_Control",
			Vehicle_Control_thread_entry,
			RT_NULL,
			Vehicle_Control_Start_Sik_Size,
			Vehicle_Control_thread_priority,
			Vehicle_Control_thread_schedule);
	if(Vehicle_Control_thread != RT_NULL)
		rt_thread_startup(Vehicle_Control_thread);
	else
		return -1;
	
	ZigBee_thread =
	rt_thread_create( "ZigBee",
			ZigBee_thread_entry,
			RT_NULL,
			ZigBee_Start_Sik_Size,
			ZigBee_thread_priority,
			ZigBee_thread_schedule);
	if(ZigBee_thread != RT_NULL)
		rt_thread_startup(ZigBee_thread);
	else
		return -1;
	
	return 0;
}

/*-----------------------------------------------------------------------------------------------------------------------------------
													一、线程简述
 *线程1 ：主菜单显示界面。此线程执行一次后挂起自身。
 *线程2 ：智能车方位与速度控制。数据在本线程中直接发送给控制端。
 *线程3 ：热释电传感器感应人体。所得情况在本线程中直接发送给控制端。最好能计算人车距离，相距多少时减速，距多少时停车。
 *线程4 ：温度传感器DS18B20。如果可以的话，与线程3合二为一。
 *线程5 ：全球定位导航系统GPS。此线程需读取GPS的数据，同时无线发送给另一款芯片。因所接收数据长度皆固定，故不必死循环，定期查询即可。
 *线程6 ：ZigBee无线通信数据接收等待。因所接收数据未知大小，故该线程需全部占用时间片，不建议在该线程下放置经常需要刷新的任务。

													二、思路笔记
 *1、因为线程较多，而且每个线程都需要使用ZigBee无线通信，为此，给每个线程通信设置不同的开头协议是必不可缺的。
 *2、小车运动的快慢，由PWM输出的电压来控制电机的转速，此即直流电机调压调速的方法；前进与后退，则利用电机的正反转，或者说，使用四个电
机同时反转的方法，让小车整体后退。让电机反转，对直流电机来说有两种方法，一种是励磁反接，该方法几乎不可能实现；另一种是电枢反接，即加
给电机两端的电压反向，为此我们可以考虑引入桥式电路，控制开关的导通关断，切换不同的电路。
 *3、ZigBee线程中有两个问题。其一，全部时间片用于数据接收等待，没有接收完数据或没有数据收发时卡在此处；其二，去掉循环接收，每次本任务
仅执行一次，相当于失能信号等待，若无数据接收，直接跳过；若有数据接收，接受完一个字符后挂起任务，剩余的字符下次再收（此举不利于接收之
及时，且易丢失数据）；还有一个办法，每次执行到此任务时，不管有没有数据到来，都执行一次有限制的循环，直到收到结束符或循环走完后退出。
但这同样衍生出几个问题，没有数据进来时，数组得到的是什么字符，是空格，还是十进制0，不管是什么，只要数组里面有数据，当循环结束后，其数
组中的数据都会使后面的任务得到错误数据，从而误操作。如，数组未接收到数据，假设其值为空格，即十进制31，这时我们要显示温度，那么就出错了。
所以，当没有数据接收时，这个任务便不能，也不该执行；当数据没有接收完全时，该任务更不可以结束
 *4、强调一点，该线程在创建的时候必须放在最后，因为此线程中包含一个死循环，如果不走完它，按照创建顺序，在它后面的线程将无法创建，系统
永远只在前几个线程之间切换。这也告诉我们一件事，别没事在线程中死循环再套死循环。
-*---------------------------------------------------------------------------------------------------------------------------------*/

//! \brief     Main_menu_thread_thread_entry
//! \function  主菜单显示界面
//! \param[in] None
//! \param[out] None
static void Main_Menu_Control_thread_entry(void *parameter)
{
	rt_err_t  uwRet = RT_EOK;
	uint16_t word_color = BLACK, clear_color = GRAY0, line_color = BLACK;
	
	while(True)
	{
		clear_color = BLUE;
		word_color = RED;
		LCD_Clear(clear_color);
		LCD_Multiwordsprintf(70,100,130,120,font_size24,word_color,end_mode,"您好");
		LCD_Multiwordsprintf(150,100,250,120,font_size24,word_color,end_mode,"欢迎使用");
		delay_ms(3000);

		clear_color = GRAY0;
		word_color = BLACK;
		LCD_Clear(clear_color);
		LCD_DrawRectangle(5,10,170,68,line_color);
		LCD_DrawRectangle(5,70,170,235,line_color);
		LCD_DrawRectangle(172,10,318,235,line_color);
		LCD_Multiwordsprintf(40,20,168,45,font_size24,word_color,end_mode,"行车记录");
		LCD_Multiwordsprintf(16,50,168,66,font_size16,word_color,end_mode,"author: yang yujun");
		LCD_Multiwordsprintf(175,20,315,45,font_size24,word_color,end_mode,"智能车控制仪");
		
		word_color = BLUE;
		LCD_DrawButtonUp(194,58,227,78);
		LCD_Multiwordsprintf(195,60,226,76,font_size16,word_color,end_mode,"启动");
		LCD_DrawButtonUp(264,58,297,78);
		LCD_Multiwordsprintf(265,60,296,76,font_size16,word_color,end_mode,"停车");
		LCD_DrawButtonUp(229,88,262,108);
		LCD_Multiwordsprintf(230,90,261,106,font_size16,word_color,end_mode,"前进");
		LCD_DrawButtonUp(194,118,227,138);
		LCD_Multiwordsprintf(195,120,226,136,font_size16,word_color,end_mode,"左转");
		LCD_DrawButtonUp(264,118,297,138);
		LCD_Multiwordsprintf(265,120,296,136,font_size16,word_color,end_mode,"右转");
		LCD_DrawButtonUp(229,148,262,168);
		LCD_Multiwordsprintf(230,150,261,166,font_size16,word_color,end_mode,"后退");
		LCD_DrawButtonUp(194,178,227,198);
		LCD_Multiwordsprintf(195,180,226,196,font_size16,word_color,end_mode,"加速");		
		LCD_DrawButtonUp(264,178,297,198);
		LCD_Multiwordsprintf(265,180,296,196,font_size16,word_color,end_mode,"减速");
		LCD_DrawButtonUp(194,208,227,228);
		LCD_Multiwordsprintf(195,210,226,226,font_size16,word_color,end_mode,"暂停");
		LCD_DrawButtonUp(264,208,297,228);
		LCD_Multiwordsprintf(265,210,296,226,font_size16,word_color,end_mode,"喇叭");
		
		word_color = YELLOW;
		LCD_Multiwordsprintf(10,75,82,91,font_size16,word_color,end_mode,"运行状态:");
		LCD_Multiwordsprintf(10,95,82,111,font_size16,word_color,end_mode,"前后状态:");
		LCD_Multiwordsprintf(10,115,82,131,font_size16,word_color,end_mode,"转向状态:");
		word_color = RED;
		LCD_Multiwordsprintf(10,135,50,151,font_size16,word_color,end_mode,"车速:");
		LCD_Multiwordsprintf(10,155,50,171,font_size16,word_color,end_mode,"温度:");
		LCD_Multiwordsprintf(10,175,50,191,font_size16,word_color,end_mode,"经度:");
		LCD_Multiwordsprintf(10,195,50,211,font_size16,word_color,end_mode,"纬度:");
		LCD_Multiwordsprintf(10,215,115,231,font_size16,word_color,end_mode,"是否有人靠近:");			
		
		/* 挂起自身 */
		uwRet = rt_thread_suspend(Main_Menu_Control_thread);
		rt_schedule();
	}
}

//! \brief     Vehicle_Control_thread_entry
//! \param[in] None
//! \param[out] None
static void Vehicle_Control_thread_entry(void *parameter)
{
	while(True)
	{
		Read_TP_LCD_KeyStatus(&tp_value);
		
		/* 启动 */
		Get_TouchKey_Status(194,58,227,78,&tp_value,&vehicle_value,Motor_Start);
		/* 停车 */
		Get_TouchKey_Status(264,58,297,78,&tp_value,&vehicle_value,Motor_Quit);
		/* 前进 */
		Get_TouchKey_Status(229,88,262,108,&tp_value,&vehicle_value,Forward);
		/* 左转 */
		Get_TouchKey_Status(194,118,227,138,&tp_value,&vehicle_value,Left_turn);
		/* 右转 */
		Get_TouchKey_Status(264,118,297,138,&tp_value,&vehicle_value,Right_turn);
		/* 后退 */
		Get_TouchKey_Status(229,148,262,168,&tp_value,&vehicle_value,Backward);
		/* 加速 */
		Get_TouchKey_Status(194,178,227,198,&tp_value,&vehicle_value,Speed_Up);
		/* 减速 */
		Get_TouchKey_Status(264,178,297,198,&tp_value,&vehicle_value,Speed_Down);
		/* 暂停 */
		Get_TouchKey_Status(194,208,227,228,&tp_value,&vehicle_value,Motor_Pause);
		/* 喇叭 */
		Get_TouchKey_Status(264,208,297,228,&tp_value,&vehicle_value,Trumpet);		
		
		if(vehicle_value.Control_Mode != NoLight)
		{
			Usart_SendByte(ZigBee_USARTx, vehicle_value.Control_Mode);
			vehicle_value.Control_Mode = NoLight;
		}

		rt_thread_delay(200);
	}
}

//! \brief     ZigBee_thread_entry
//! \param[in] None
//! \param[out] None
static void ZigBee_thread_entry(void *parameter)
{	
	uint16_t word_color = BLACK;
	uint16_t clear_color = GRAY0;
	static uint8_t Recieve_fVehicleInfor = 0x00;
	static uint8_t ReceiveNSBuf[20] = {0}, ReceiveEWBuf[20] = {0};
	static uint8_t ReceiveTempBuf[8] = {0}, Vehicle_Mode = 0x00;
	static uint8_t ReceiveSpeedBuf[10] = {0};
	static uint8_t TemporaryBuf[20] = {0}, lastdat = 0, data_lenth = 0;
	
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
			---End---
 		 */
		if(idle_flag)
		{
			idle_flag = 0;
			Recieve_fVehicleInfor = *ZigBee_Rx_Buf;
			if(Recieve_fVehicleInfor != Singel_Char_Priority)
			{
				data_lenth = arraydata_Move(TemporaryBuf, ZigBee_Rx_Buf + 1, 0);
				lastdat = *(ZigBee_Rx_Buf + data_lenth + 1);
				
				if(lastdat == data_lenth)
				{
					switch(Recieve_fVehicleInfor)
					{
						case GPS_BDS_NSPriority:
							arraydata_Move(ReceiveNSBuf, TemporaryBuf, 20);
							LCD_ClearWindows(53,195,168,215,clear_color); 
							LCD_Multiwordsprintf(53,195,165,211,font_size16,word_color,end_mode,ReceiveNSBuf);
							break;
						case GPS_BDS_EWPriority:
							arraydata_Move(ReceiveEWBuf, TemporaryBuf, 20);
							LCD_ClearWindows(53,175,168,195,clear_color); 
							LCD_Multiwordsprintf(53,175,165,191,font_size16,word_color,end_mode,ReceiveEWBuf);
							break;
						case Temp_Priority:
							arraydata_Move(ReceiveTempBuf, TemporaryBuf, 10);
							LCD_ClearWindows(53,155,168,175,clear_color); 
							LCD_Multiwordsprintf(53,155,165,175,font_size16,word_color,end_mode,ReceiveTempBuf);
							break;		
						case Vehicle_Speed_Priority:
							arraydata_Move(ReceiveSpeedBuf, TemporaryBuf, 10);
							LCD_ClearWindows(53,135,168,155,clear_color); 
							LCD_Multiwordsprintf(53,135,165,155,font_size16,word_color,end_mode,ReceiveSpeedBuf);
							break;	
						default:break;
					}
				}
			}
			else
			{
				Vehicle_Mode = *(ZigBee_Rx_Buf + 1);
				
				switch(Vehicle_Mode)
				{
					case Motor_Start:
						LCD_ClearWindows(85,75,168,95,clear_color); 
						LCD_Multiwordsprintf(85,75,165,95,font_size16,RED,end_mode,"启动");
						break;
					case Motor_Quit:
						LCD_ClearWindows(85,75,168,95,clear_color); 
						LCD_ClearWindows(85,95,168,115,clear_color); 
						LCD_ClearWindows(85,115,168,135,clear_color); 
						LCD_Multiwordsprintf(85,75,165,95,font_size16,BLACK,end_mode,"停车");						
						break;
					case Motor_Pause:
						LCD_ClearWindows(85,75,168,95,clear_color); 
						LCD_Multiwordsprintf(85,75,165,95,font_size16,BLACK,end_mode,"暂停");							
						break;
					case Forward:
						LCD_ClearWindows(85,75,168,95,clear_color);
						LCD_ClearWindows(85,95,168,115,clear_color); 
						LCD_ClearWindows(85,115,168,135,clear_color); 
						LCD_Multiwordsprintf(85,75,165,95,font_size16,RED,end_mode,"启动");
						LCD_Multiwordsprintf(85,95,165,115,font_size16,word_color,end_mode,"前进");	
						break;
					case Backward:
						LCD_ClearWindows(85,75,168,95,clear_color);
						LCD_ClearWindows(85,95,168,115,clear_color); 
						LCD_ClearWindows(85,115,168,135,clear_color);
						LCD_Multiwordsprintf(85,75,165,95,font_size16,RED,end_mode,"启动");
						LCD_Multiwordsprintf(85,95,165,115,font_size16,word_color,end_mode,"后退");	
						break;
					case Left_turn:
						LCD_ClearWindows(85,75,168,95,clear_color);
						LCD_ClearWindows(85,115,168,135,clear_color); 
						LCD_Multiwordsprintf(85,75,165,95,font_size16,RED,end_mode,"启动");
						LCD_Multiwordsprintf(85,115,165,135,font_size16,word_color,end_mode,"左转");	
						break;
					case Right_turn:
						LCD_ClearWindows(85,75,168,95,clear_color);
						LCD_ClearWindows(85,115,165,135,clear_color); 
						LCD_Multiwordsprintf(85,75,165,95,font_size16,RED,end_mode,"启动");
						LCD_Multiwordsprintf(85,115,165,135,font_size16,word_color,end_mode,"右转");
						break;
					case Trumpet:
						LCD_ClearWindows(115,215,168,232,clear_color); 
						LCD_Multiwordsprintf(115,215,165,232,font_size16,word_color,end_mode,"是");	
						break;
					case NoLight:
						LCD_ClearWindows(115,215,168,232,clear_color); 
						LCD_Multiwordsprintf(115,215,165,232,font_size16,word_color,end_mode,"否");	
						break;
					default:break;
				}
			}
			
			arraydata_Assign(TemporaryBuf, 0, 20);
			DMA_ZigBee_ReceiveEnable();
		}
		rt_thread_delay(100);
	}

//	while(True)
//	{
//		Recieve_fVehicleInfor = Usart_ReceiveByte(ZigBee_USARTx);
//		Recieve_sVehicleInfor = Usart_ReceiveByte(ZigBee_USARTx);

//		if(Recieve_fVehicleInfor == Recieve_sVehicleInfor)
//		{
//			switch(Recieve_sVehicleInfor)
//			{
//				case GPS_BDS_Priority:
//					Usart_ReceiveNonBlocking(ZigBee_USARTx, ReceiveNSBuf);
//					Usart_ReceiveNonBlocking(ZigBee_USARTx, ReceiveEWBuf);
//					
//					LCD_ClearWindows(50,180,165,200,clear_color); 
//					LCD_ClearWindows(50,200,165,220,clear_color); 
//					LCD_Multiwordsprintf(50,180,160,196,font_size16,word_color,end_mode,ReceiveEWBuf);
//					LCD_Multiwordsprintf(50,200,160,216,font_size16,word_color,end_mode,ReceiveNSBuf);
//					break;
//				case Vehicle_Speed_Priority:
//					Usart_ReceiveNonBlocking(ZigBee_USARTx, ReceiveSpeedBuf);
//					Usart_ReceiveNonBlocking(ZigBee_USARTx, ReceiveLenBuf);
//				
//					LCD_ClearWindows(50,140,165,160,clear_color); 
//					LCD_ClearWindows(50,160,165,180,clear_color); 
//					LCD_Multiwordsprintf(50,140,160,156,font_size16,word_color,end_mode,ReceiveSpeedBuf);
//					LCD_Multiwordsprintf(50,160,160,176,font_size16,word_color,end_mode,ReceiveLenBuf);
//					break;
//				case Temp_Priority:
//					Usart_ReceiveNonBlocking(ZigBee_USARTx, ReceiveTempBuf);
//				
//					LCD_ClearWindows(10,110,130,130,clear_color); 
//					LCD_Multiwordsprintf(10,110,125,130,font_size16,word_color,end_mode,ReceiveTempBuf);
//					break;
//				case Singel_Char_Priority:
//					Vehicle_Mode = Usart_ReceiveByte(ZigBee_USARTx);
//					break;
//				default:break;
//			}
//		}
//		
//		//rt_thread_delay(100);	/* 尝试仅使用时间片来挂起任务，这样在没有触屏时，该线程可以占用大部分CPU资源 */
//	}
}


// end of file
