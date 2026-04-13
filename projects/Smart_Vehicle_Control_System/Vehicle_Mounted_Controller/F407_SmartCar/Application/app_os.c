/*--------------------------------------------------------------------------*/
/* the includes */
#include "app.h"
#include "rtthread.h"
/*--------------------------------------------------------------------------*/
/* the defines */
GPS_BDS_Infortypedef OSPosition_Infor;
MOTOR_Typedef motor_value;
PID_MINE pid1 = PIDMINE_DEFAULTS;
PID_MINE pid2 = PIDMINE_DEFAULTS;

/*--------------------------------------------------------------------------*/
/* the globals */	
uint8_t  vehicle_dir = 0;
uint8_t  avoid_dir = 0;
uint8_t  transfer_dir = 0;
uint8_t  Light_Switch = 0;
uint8_t  Trumprt_Switch = 0;
uint16_t induction = 0;
uint8_t  DMA_RX_FLAG = 0;
float average_speed = 0.0f;

///* 定义消息队列控制块 */
//rt_mq_t test_mq = RT_NULL;
///* 定义信号量控制块 */
//rt_sem_t test_sem = RT_NULL;

static rt_thread_t Main_menu_thread = RT_NULL;
static rt_thread_t Direction_thread = RT_NULL;		
static rt_thread_t Pyroelectric_thread = RT_NULL;	
static rt_thread_t Temperature_thread = RT_NULL;	
static rt_thread_t Positioning_thread = RT_NULL;	
static rt_thread_t Digital_PID_thread = RT_NULL;			

/*--------------------------------------------------------------------------*/
/* the functions */

// **************************************************************************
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
  
	/* 创建任务 */
	/* 主菜单显示界面 */
	Main_menu_thread =
	rt_thread_create( "Main_menu",
			Main_menu_thread_entry,
			RT_NULL,
			Main_menu_Start_Sik_Size,
			Main_menu_thread_priority,
			Main_menu_thread_schedule);
	if(Main_menu_thread != RT_NULL)
		rt_thread_startup(Main_menu_thread);
	else
		return -1;
	
	/* 车体方向控制 */
	Direction_thread =
	rt_thread_create( "Direction",
			Direction_thread_entry,
			RT_NULL,
			Direction_Start_Sik_Size,
			Direction_thread_priority,
			Direction_thread_schedule);
	if(Direction_thread != RT_NULL)
		rt_thread_startup(Direction_thread);
	else
		return -1;
	
	/* 数字PID调速控制 */
	Digital_PID_thread =
	rt_thread_create( "Digital_PID",
			Digital_PID_thread_entry,
			RT_NULL,
			Digital_PID_Start_Sik_Size,
			Digital_PID_thread_priority,
			Digital_PID_thread_schedule);
	if(Digital_PID_thread != RT_NULL)
		rt_thread_startup(Digital_PID_thread);
	else
		return -1;
	
	/* 车体避障响应 */
	Pyroelectric_thread =
	rt_thread_create( "Pyroelectric",
			Pyroelectric_thread_entry,
			RT_NULL,
			Pyroelectric_Start_Sik_Size,
			Pyroelectric_thread_priority,
			Pyroelectric_thread_schedule);
	if(Pyroelectric_thread != RT_NULL)
		rt_thread_startup(Pyroelectric_thread);
	else
		return -1;
	
	/* 温度传感器检测温度 */
	Temperature_thread =
	rt_thread_create( "Temperature",
			Temperature_thread_entry,
			RT_NULL,
			Temperature_Start_Sik_Size,
			Temperature_thread_priority,
			Temperature_thread_schedule);
	if(Temperature_thread != RT_NULL)
		rt_thread_startup(Temperature_thread);
	else
		return -1;
	
	/* 全球定位导航系统 */
	Positioning_thread =
	rt_thread_create( "Positioning",
			Positioning_thread_entry,
			RT_NULL,
			Positioning_Start_Sik_Size,
			Positioning_thread_priority,
			Positioning_thread_schedule); 			/* 时间片设为0，否则该线程接收数据时可能中途会被挂起而导致错过数据 */
	if(Positioning_thread != RT_NULL)
		rt_thread_startup(Positioning_thread);
	else
		return -1;
	
	return RT_EOK;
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
static void Main_menu_thread_entry(void *parameter)
{
	rt_err_t  uwRet = RT_EOK;
	uint16_t  Word_Color;
	
	while(True)
	{
		LCD_DrawRectangle(5,10,235,90,BLACK);
		LCD_DrawRectangle(5,94,235,290,BLACK);
		
		Word_Color = RED;
		/* 主菜单显示界面 */		
		LCD_Multiwordsprintf(60,16,220,40,font_size24,Word_Color,end_mode,"行车记录仪");	
		LCD_Multiwordsprintf(60,46,220,66,font_size16,Word_Color,end_mode,"Driving Recorder");	
		LCD_Multiwordsprintf(96,66,230,86,font_size16,BLACK,end_mode,"author:yang yujun");	
		
		/* 画笔黑色 */
		Word_Color = BLACK;
		/* 小车方向及速度显示，包括小车前进、后退、左右转，及PWM电机驱动 */
		LCD_Multiwordsprintf(10,100,75,120,font_size16,Word_Color,end_mode,"运动状态:");	
		LCD_Multiwordsprintf(10,120,75,140,font_size16,Word_Color,end_mode,"前后状态:");	
		/* 热释电传感器感应人体存在 */
		LCD_Multiwordsprintf(10,140,75,160,font_size16,Word_Color,end_mode,"转向状态:");	
		/* 温度传感器检测温度 */
		LCD_Multiwordsprintf(10,160,55,180,font_size16,Word_Color,end_mode,"速度:");
		/* 全球定位导航系统 */
		LCD_Multiwordsprintf(10,180,55,200,font_size16,Word_Color,end_mode,"温度:");
		LCD_Multiwordsprintf(10,200,85,220,font_size16,Word_Color,end_mode,"位置/经度:");
		LCD_Multiwordsprintf(10,220,85,240,font_size16,Word_Color,end_mode,"位置/纬度:");
		LCD_Multiwordsprintf(10,240,55,260,font_size16,Word_Color,end_mode,"喇叭:");
		LCD_Multiwordsprintf(10,260,112,280,font_size16,Word_Color,end_mode,"是否有人靠近:");
		LCD_Multiwordsprintf(45,296,230,316,font_size16,BRED,end_mode,"Made on March 6,2020");
		
		/* 挂起自身 */
		uwRet = rt_thread_suspend(Main_menu_thread);
		rt_schedule();
	}
}

//! \brief     Direction_thread_entry
//! \function  小车方向及速度显示，包括小车前进、后退、左右转，及PWM电机驱动
//! \param[in] None
//! \param[out] None
static void Direction_thread_entry(void *parameter)
{	
	uint16_t Word_Color = BLUE;
	uint8_t velocity_array[8] = {0}, v_lastdat, trans_t = 0, tempory_dir;
	
	while(True)
	{
		if(transfer_dir != 0)
			vehicle_dir = transfer_dir;
		else if(avoid_dir != 0)
			vehicle_dir = avoid_dir;
		
		if(vehicle_dir != 0)
			tempory_dir = vehicle_dir;
		
		switch(vehicle_dir)
		{
			case Motor_Start:	
				Motor_Work(&motor_value, &pid1, &pid2);
				if((motor_value.m_status & 0xE0) == 0x80)
				{
					trans_t = 2;		
					LCD_ClearWindows(86,100,230,120,WHITE);
					LCD_Multiwordsprintf(86,100,225,120,font_size16,Word_Color,end_mode,"Motor Start");	
				}
				break;
			case Motor_Quit:
				Motor_Stop(&motor_value, &pid1, &pid2);
				trans_t = 2;
				LCD_ClearWindows(86,100,230,120,WHITE);
				LCD_ClearWindows(86,120,230,140,WHITE);
				LCD_ClearWindows(86,140,230,160,WHITE);
				LCD_Multiwordsprintf(86,100,225,120,font_size16,Word_Color,end_mode,"Motor Quit");	
				break;
			case Motor_Pause:
				Motor_Halt(&motor_value, &pid1, &pid2);
				if(motor_value.m_status & 0x60)
				{
					trans_t = 2;
					LCD_ClearWindows(86,100,230,120,WHITE);					
					LCD_Multiwordsprintf(86,100,225,120,font_size16,Word_Color,end_mode,"Motor Pause");
				}					
				break;
			case Forward:
				ForwardConfigure(&motor_value, &pid1, &pid2);
				if((motor_value.m_status & 0xE0) == 0xC0)
				{
					trans_t = 2;
					LCD_ClearWindows(86,100,230,120,WHITE);
					LCD_ClearWindows(86,120,230,140,WHITE);
					LCD_ClearWindows(86,140,230,160,WHITE);
					LCD_Multiwordsprintf(86,100,225,120,font_size16,Word_Color,end_mode,"Motor Start");	
					LCD_Multiwordsprintf(86,120,225,140,font_size16,Word_Color,end_mode,"Forward");	
				}
				break;
			case Backward:
				BackwardConfigure(&motor_value, &pid1, &pid2);
				if((motor_value.m_status & 0xE0) == 0xA0)
				{
					trans_t = 2;
					LCD_ClearWindows(86,100,230,120,WHITE);
					LCD_ClearWindows(86,120,230,140,WHITE);
					LCD_ClearWindows(86,140,230,160,WHITE);
					LCD_Multiwordsprintf(86,100,225,120,font_size16,Word_Color,end_mode,"Motor Start");	
					LCD_Multiwordsprintf(86,120,225,140,font_size16,Word_Color,end_mode,"Backward");	
				}
				break;
			case Left_turn:
				LeftTurnConfigure(&motor_value, &pid1, &pid2, 90);
				if(motor_value.turn_angle > 0)
				{
					trans_t = 2;
					LCD_ClearWindows(86,100,230,120,WHITE);
					LCD_ClearWindows(86,140,230,160,WHITE);
					LCD_Multiwordsprintf(86,100,225,120,font_size16,Word_Color,end_mode,"Motor Start");	
					LCD_Multiwordsprintf(86,140,225,160,font_size16,Word_Color,end_mode,"Left turn");	
				}
				break;
			case Right_turn:
				RightTurnConfigure(&motor_value, &pid1, &pid2, 90);
				if(motor_value.turn_angle < 0)
				{
					trans_t = 2;
					LCD_ClearWindows(86,100,230,120,WHITE);
					LCD_ClearWindows(86,140,230,160,WHITE);
					LCD_Multiwordsprintf(86,100,225,120,font_size16,Word_Color,end_mode,"Motor Start");	
					LCD_Multiwordsprintf(86,140,225,160,font_size16,Word_Color,end_mode,"Right turn");	
				}
				break;
			case Speed_Down:
				Motor_SpeedDown(&motor_value, &pid1, &pid2, 0.2f);
				break;
			case Speed_Up:
				Motor_SpeedUp(&motor_value, &pid1, &pid2, 0.2f);
				break;			
			default:break;
		}	
		
		if(trans_t >= 2)
		{
			Usart_SendByte(USARTx_ZigBee, Singel_Char_Priority);
			Usart_SendByte(USARTx_ZigBee, tempory_dir);
			trans_t --;
			if(trans_t < 1)
				tempory_dir = 0;
		}
		
		Current_Speed_Calc(velocity_array, average_speed, &v_lastdat);
		
		/* 发送帧头 */
		Usart_SendByte(USARTx_ZigBee, Vehicle_Speed_Priority);
		/* 发送数据帧 */
		Usart_SendString(USARTx_ZigBee, velocity_array);
		/* 发送校验长度 */
		Usart_SendByte(USARTx_ZigBee, v_lastdat);
		
		LCD_ClearWindows(55,160,230,180,WHITE);
		LCD_Multiwordsprintf(55,160,225,180,font_size16,Word_Color,end_mode,velocity_array);	
		
		vehicle_dir = 0;
		avoid_dir = 0;
		transfer_dir = 0;

		rt_thread_delay(200);
	}
}

//! \brief     Digital_PID_thread_entry
//! \function  车速PID调节
//! \param[in] None
//! \param[out] None
static void Digital_PID_thread_entry(void *parameter)
{	
	uint16_t  Word_Color = BLUE;
	float rad_circle1 = 0.0f, rad_circle2 = 0.0f;
	float journey1 = 0.0f, journey2 = 0.0f;
	uint16_t rand_pulse1, rand_pulse2;
	uint8_t time_t1 = 0, time_t2 = 0;
	
	pid1.Kp = 18.0f;	pid1.Ki = 32.0f;										/* 左轮比例增益、积分增益 */
	pid2.Kp = 19.0f;	pid2.Ki = 28.0f;										/* 右轮比例增益、积分增益 */
	
	while(True)
	{		
		if(Measure_Time.timer_sum1 != 0)
		{
			get_motorspeed_Measure(Measure_Time.timer_sum1, &rad_circle1);
			get_velocity_Measure(Measure_Time.timer_sum1, &journey1);
			Measure_Time.timer_sum1 = 0;
		}
		else
		{
			if(Measure_Time.timeout1 > 2)
			{
				rad_circle1 = 0;
				journey1 = 0;
			}
		}
		
		if(Measure_Time.timer_sum2 != 0)
		{
			get_motorspeed_Measure(Measure_Time.timer_sum2, &rad_circle2);
			get_velocity_Measure(Measure_Time.timer_sum2, &journey2);
			Measure_Time.timer_sum2 = 0;
		}
		else
		{
			if(Measure_Time.timeout2 > 2)
			{
				rad_circle2 = 0;
				journey2 = 0;				
			}
		}
		
		//rand_pulse1 = 100 * rad_circle1;		/* r/s ----> r/min */
		//Usart_SendByte(USARTx_ZigBee, rand_pulse1);
		if(rad_circle1 != 0.0f)													/* 判断转速是否为0 */
		{
			time_t1 ++;															/* 延时，滤波 */
			if(time_t1 >= 3)													/* 大约300ms */
			{
				time_t1 = 2;													/* 取消延时 */
				pid1.Fdb = rad_circle1;											/* 获取测速结果，作为反馈输入 */
				pid_inc_calc(&pid1, &motor_value.lf_high_t);					/* 增量式PI运算，输出新的lf_high_t */
				Velocity_LeftPWMConfigure(&motor_value, motor_value.lf_high_t);	/* 将新的lf_high_t作为左轮的高电平时间 */
			}
		}
		else																	/* 若转速为0 */
		{
			time_t1 = 0;														
			pid1.Err1 = 0;														/* 清除上一个偏差值，重新开始 */
			if((motor_value.m_status & 0x60) && ((motor_value.m_status & 0x81) == 0x80))/* 判断是否处于应运动的状态，如果是，执行 */
			{
				if(motor_value.turn_angle <= 0)									/* 判断是否处于非右转状态 */
				{					
					motor_value.lf_high_t = Initial_Duty;						/* 以一定占空比起动 */
					Velocity_LeftPWMConfigure(&motor_value, motor_value.lf_high_t);
				}
			}			
		}
	
		//rand_pulse2 = 100 * rad_circle2;	
		//Usart_SendByte(USARTx_ZigBee, rand_pulse2);	
		if(rad_circle2 != 0.0f)
		{
			time_t2 ++;
			if(time_t2 >= 3)
			{
				time_t2 = 2;
				pid2.Fdb = rad_circle2;
				pid_inc_calc(&pid2, &motor_value.rf_high_t);
				Velocity_RightPWMConfigure(&motor_value, motor_value.rf_high_t);	
			}
		}
		else
		{
			time_t2 = 0;
			pid2.Err1 = 0;
			if((motor_value.m_status & 0x60) && ((motor_value.m_status & 0x81) == 0x80))
			{
				if(motor_value.turn_angle >= 0)		
				{					
					motor_value.rf_high_t = Initial_Duty;
					Velocity_RightPWMConfigure(&motor_value, motor_value.rf_high_t);	
				}
			}	
		}

		average_speed = (journey1 + journey2) / 2;
		/* 采样周期T设为100ms */
		rt_thread_delay(100);
	}
}

//! \brief     Pyroelectric_thread_entry
//! \function  传感避障--热释电、红外、超声波
//! \param[in] None
//! \param[out] None
static void Pyroelectric_thread_entry(void *parameter)
{
	uint16_t  Word_Color = BLUE;
	uint8_t obstacle_flag = 0, PYRO_Trumpet = 0, obstacle_Trumpet = 0, PYRO_t = 0;
	uint16_t cap_temp_1 = 0, cap_temp_2 = 0;
	uint16_t cap_temp_3 = 0, cap_temp_4 = 0;
	uint16_t cap_temp = 0;

	while(True)
	{
		LCD_ClearWindows(115,260,230,280,WHITE);
		if(Read_PYRO_GPIO_H)
		{
			PYRO_t ++;
			if(PYRO_t >= 2)
			{
				PYRO_Trumpet = 1;
				Usart_SendByte(USARTx_ZigBee, Singel_Char_Priority);
				Usart_SendByte(USARTx_ZigBee, Trumpet);
				LCD_Multiwordsprintf(115,260,225,280,font_size16,Word_Color,end_mode,"yes");	
			}				
		}
		else
		{
			if(PYRO_t >= 1)
			{
				PYRO_t --;
				Usart_SendByte(USARTx_ZigBee, Singel_Char_Priority);
				Usart_SendByte(USARTx_ZigBee, NoLight);
			}
			PYRO_Trumpet = 0;
			LCD_Multiwordsprintf(115,260,225,280,font_size16,Word_Color,end_mode,"no");		/* 有人靠近，喇叭发声提醒行人 */
		}			
		
		//若采用超声波+红外避障，可参考如下程序
		if((motor_value.m_status & 0xE0) == 0xC0) 
		{
			ForWard_Wave_Enable_Bits();							// 1. 前方勘测 
			rt_thread_delay(50);								// 延时置于此处，既可等待回声响应，亦能方便后续统一判距 
			Get_WaveDistance(cap_temp1, &cap_temp_1);
			
			ForWard_Wave_Enable_Bits();							// 1. 前方勘测 
			rt_thread_delay(50);								// 延时置于此处，既可等待回声响应，亦能方便后续统一判距 
			Get_WaveDistance(cap_temp1, &cap_temp_2);
			
			if(1 == Check_WaveDistance(cap_temp_1, cap_temp_2, &cap_temp))
			{
				if((motor_value.m_status & 0x81) == 0x80)
				{
					avoid_dir = Motor_Pause;
					obstacle_Trumpet = 1;
					obstacle_flag = 1;
				}
			}
			else if(Read_Left_InfraRed_L)
			{
				if((motor_value.m_status & 0x81) == 0x80)
				{
					if(Read_Right_InfraRed_H)
					{
						avoid_dir = Right_turn;
					}
					else
					{
						obstacle_Trumpet = 1;
						avoid_dir = Motor_Pause;
					}
					
					obstacle_flag = 2;
				}
			}
			else if(Read_Right_InfraRed_L)
			{
				if((motor_value.m_status & 0x81) == 0x80)
				{
					if(Read_Left_InfraRed_H)
					{
						avoid_dir = Left_turn;	
					}
					else
					{
						obstacle_Trumpet = 1;
						avoid_dir = Motor_Pause;
					}
					
					obstacle_flag = 3;
				}
			}			
			else if(obstacle_flag)
			{
				obstacle_Trumpet = 0;
				obstacle_flag = 0;
				avoid_dir = Forward;
			}
		}
		else if((motor_value.m_status & 0xE0) == 0xA0) 
		{
			BackWard_Wave_Enable_Bits();						// 2. 后方勘测 
			rt_thread_delay(50);								// 延时置于此处，既可等待回声响应，亦能方便后续统一判距 		
			Get_WaveDistance(cap_temp2, &cap_temp_3);
					
			BackWard_Wave_Enable_Bits();						// 2. 后方勘测 	
			rt_thread_delay(50);								// 延时置于此处，既可等待回声响应，亦能方便后续统一判距 		
			Get_WaveDistance(cap_temp2, &cap_temp_4);
			
			if(1 == Check_WaveDistance(cap_temp_3, cap_temp_4, &cap_temp))
			{
				if((motor_value.m_status & 0x81) == 0x80)
				{
					obstacle_Trumpet = 1;
					avoid_dir = Motor_Pause;
					obstacle_flag = 1;
				}
			}
			else if(obstacle_flag)
			{
				obstacle_Trumpet = 0;
				obstacle_flag = 0;
				avoid_dir = Backward;
			}
		}
		else
			rt_thread_delay(150);	
		
		if(PYRO_Trumpet || obstacle_Trumpet || (Trumprt_Switch == Trumpet))
		{
			Trumpet_GPIO_SET;
			LCD_ClearWindows(55,240,230,260,WHITE);
			LCD_Multiwordsprintf(55,240,225,260,font_size16,Word_Color,end_mode,"open");	
			if(Trumprt_Switch == Trumpet)
				Trumprt_Switch = 0;
		}
		else
		{
			LCD_ClearWindows(55,240,230,260,WHITE);
			LCD_Multiwordsprintf(55,240,225,260,font_size16,Word_Color,end_mode,"close");	
			Trumpet_GPIO_CLR;
		}
	}
}

//! \brief     Temperature_thread_entry
//! \function  温度传感器检测温度 (此处不设时间片，因为该线程无需空闲等待)
//! \param[in] None
//! \param[out] None
static void Temperature_thread_entry(void *parameter)
{
	uint16_t  Word_Color = BLUE;
	uint8_t temparray[8] = {0}, temp_lastdat;
	
	while(True)
	{	
		LCD_ClearWindows(55,180,230,200,WHITE);
		
		GetDS18B20Temperature(temparray, &temp_lastdat);
		
		/* 发送帧头 */
		Usart_SendByte(USARTx_ZigBee, Temp_Priority);
		/* 发送数据帧 */
		Usart_SendString(USARTx_ZigBee, temparray);
		/* 发送校验长度 */
		Usart_SendByte(USARTx_ZigBee, temp_lastdat);
	
		LCD_Multiwordsprintf(55,180,225,200,font_size16,Word_Color,end_mode,temparray);	
		
		rt_thread_delay(800);
	}
}

/* 定义一个大数组，规定：前x位存放定位导航信息，第一位存放标识符（0或1）；中间y位存放车向信息（仅一个字符），第x+1位存放标识符（0或1）；
最后z位存放车速信息，同理设置标识符。实际上此法并不可取，因为如此一来势必会使每次发送时都需要发一组大数据，实在拖累接收方；所以三类数据
仍宜分开发送。对于GPS数据，不需要发那么长，只需截取经纬度信息即可。 */
//! \brief     Positioning_thread_entry
//! \function  全球定位导航系统
//! \param[in] None
//! \param[out] None
static void Positioning_thread_entry(void *parameter)
{
	uint16_t  Word_Color = BLUE;
	uint8_t latitude_lenth, logitude_lenth;
	
	while(True)
	{	
		/* 
			本线程不设时间片，以防中途挂起导致数据丢失；但由于中断服务程序影响，可能会使本线程突然打断。
			建议添加DMA结合USART接收数据。当成功接收到想要的数据时，发出标志指令，控制数据转存与发送。
			且，应限制接收数据的长度。
			若不采用DMA，可使用轮询方式查取串口数据。如下：
			//Usart_ReceiveGPS_BDS_Infor(USARTx_GPS_BDS, &infor_flag);			
			//Usart_GetEveryInfor(&OSPosition_Infor, ReceiveSateBuf);
			此法与下述DMA不可共存。轮询方式工作量极大，其它线程受其影响，响应缓慢。
		 */
		if(DMA_RX_FLAG)
		{
			GPS_BDS_Infor_Search(ReceiveSateBuf, ReceiveDMABuf);
			Usart_GetEveryInfor(&OSPosition_Infor, ReceiveSateBuf);							/* 按类存到各数组 */
			GetEveryConvered_Infor(&OSPosition_Infor, &latitude_lenth, &logitude_lenth);	/* 将各类数组重计算，转化度分秒，再存回 */
			//Usart_SendString(USARTx_ZigBee, ReceiveSateBuf);								/* 此句可删 */		
			DMA_RX_FLAG = 0;
			DMA_GPS_BDS_Cmd_Enable();
		}
		
		/* GPS采集到的信息，由ZigBee发送出去 */	
		/* 发送帧头 */
		Usart_SendByte(USARTx_ZigBee, GPS_BDS_NSPriority);
		/* 发送数据帧 */
		Usart_SendString(USARTx_ZigBee, OSPosition_Infor.NS_Latitude); 
		/* 发送校验长度 */
		Usart_SendByte(USARTx_ZigBee, latitude_lenth);
		rt_thread_delay(150);
		
		/* 发送帧头 */
		Usart_SendByte(USARTx_ZigBee,GPS_BDS_EWPriority);
		/* 发送数据帧 */
		Usart_SendString(USARTx_ZigBee, OSPosition_Infor.EW_Longitude);
		/* 发送校验长度 */
		Usart_SendByte(USARTx_ZigBee, logitude_lenth);
		
		LCD_ClearWindows(92,200,230,220,WHITE);
		LCD_ClearWindows(92,220,230,240,WHITE);			
		LCD_Multiwordsprintf(92,200,225,220,font_size16,Word_Color,end_mode,OSPosition_Infor.EW_Longitude);
		LCD_Multiwordsprintf(92,220,225,240,font_size16,Word_Color,end_mode,OSPosition_Infor.NS_Latitude);
		
		rt_thread_delay(300);
	}
}

//		// 避障转向，在30cm之内且大于20cm，允许转向；在20cm之内，直接停车，或先倒退一段距离，再转向 
//		if(1 == Check_WaveDistance(cap_temp_1, cap_temp_2, &cap_temp))	// 前方有障 
//		{
//			if((motor_value.m_status & 0xE0) == 0xC0)		// 若正在前进，宜转向 
//			{				
//				if(Read_Left_InfraRed_H)					// 前方有障，且左方无障，则左转 
//				{
//					avoid_dir = Left_turn;				
//				}
//				else if(Read_Right_InfraRed_H)				// 前方有障，且左方有障，右方无障，则右转 
//				{
//					avoid_dir = Right_turn;
//				}
//				else										// 前进已无路，建议停车或后退 
//				{
//					avoid_dir = Motor_Pause;
//				}
//				
//				obstacle_flag = 1;
//			}
//		}
//		else if(2 == Check_WaveDistance(cap_temp_1, cap_temp_2, &cap_temp))
//		{
//			if((motor_value.m_status & 0xE0) == 0xC0)		// 若正在前进，宜转向 
//			{				
//				avoid_dir = Motor_Pause;				
//				obstacle_flag = 1;
//			}				
//		}
////		else if(1 == Get_WaveDistance(cap_temp2, &cap_temp))// 后方有障，宜前行或停车。若转向，因后方无避障，易撞左右 
////		{
////			if(((motor_value.m_status & 0xE0) == 0xA0))		// 前提：车子正在后退 
////			{
////				obstacle_flag = 1;
////				avoid_dir = Motor_Pause;		
////			}				
////		}
//		else if(Read_Left_InfraRed_L)						// 前方无障，左方有障 
//		{
//			if((motor_value.m_status & 0xE0) == 0xC0)		// 若正在前进，宜转向 
//			{				
//				if(Read_Right_InfraRed_H)					// 前方无障，左方有障，但右方无障，则右转 
//				{
//					avoid_dir = Right_turn;
//				}
//				else if(Read_Right_InfraRed_L)				// 左右皆障，转无可转，建议停车或后退 
//				{
//					avoid_dir = Motor_Pause;
//				}
//				
//				obstacle_flag = 1;
//			}
//		}
//		else if(Read_Right_InfraRed_L)						// 前方无障，右方有障 
//		{
//			if((motor_value.m_status & 0xE0) == 0xC0)		// 若正在前进，宜转向 
//			{				
//				if(Read_Left_InfraRed_H)					// 前方无障，右方有障，但左方无障，则左转 
//				{
//					avoid_dir = Left_turn;	
//				}
//				else if(Read_Left_InfraRed_L)				// 左右皆障，转无可转，建议停车或后退 
//				{
//					avoid_dir = Motor_Pause;
//				}
//				
//				obstacle_flag = 1;
//			}
//		}
//		else												// 三面无障，退出转向，改为直行(调速即可) 
//		{
//			 //在避障结束后，要沿原方向运行。在没有避障前提时，请不要赋予速度和方向 		
//			 //obstacle_flag，记录是否在上一秒时间内避障过，若无，应忽略以下程序；车未启动，但前方、左右方或有障碍，则车子不做避障处理
//			 
//			if(obstacle_flag)
//			{
//				avoid_dir = Forward;
//			}				
//			obstacle_flag = 0;
//		}	
	
/*	
//双超声波前置避障
		ForWard_Wave_Enable_Bits();							// 1. 左方勘测 
		rt_thread_delay(20);								// 延时置于此处，既可等待回声响应，亦能方便后续统一判距 
		BackWard_Wave_Enable_Bits();						// 2. 右方勘测 
		rt_thread_delay(20);								// 延时置于此处，既可等待回声响应，亦能方便后续统一判距 

		Get_WaveDistance(cap_temp1, &cap_temp_1);
		Get_WaveDistance(cap_temp2, &cap_temp_2);
	
		if((motor_value.m_status & 0xE0) == 0xC0)			// 若正在前进，宜转向 
		{		
			if(0 == obstacle_flag)
			{
				if((cap_temp_1 < 40) && (cap_temp_1 >= 15))
				{
					obstacle_flag = 2;
					avoid_dir = Right_turn;
				}
				else if((cap_temp_2 < 40) && (cap_temp_2 >= 15))
				{
					obstacle_flag = 3;
					avoid_dir = Left_turn;
				}
				else if((cap_temp_1 <= 10) && (cap_temp_1 > 0))
				{
					obstacle_flag = 4;
					avoid_dir = Motor_Pause;
				}
				else if((cap_temp_2 <= 10) && (cap_temp_2 > 0))
				{
					obstacle_flag = 4;
					avoid_dir = Motor_Pause;
				}
			}
			else
			{
				if(obstacle_flag == 2)
				{
					if((cap_temp_1 <= 10) && (cap_temp_1 > 0) && (cap_temp_2 > 0) && (cap_temp_2 <= 20))
						avoid_dir = Motor_Pause;
					else if((cap_temp_1 > 40) && (cap_temp_2 > 40))
						obstacle_flag = 1;
				}
				else if(obstacle_flag == 3)
				{
					if((cap_temp_2 <= 10) && (cap_temp_2 > 0) && (cap_temp_1 > 0) && (cap_temp_1 <= 20))
						avoid_dir = Motor_Pause;
					else if((cap_temp_1 > 40) && (cap_temp_2 > 40))
						obstacle_flag = 1;
				}
				else if(obstacle_flag == 4)
				{
					if((cap_temp_1 > 40) && (cap_temp_2 > 40))
						obstacle_flag = 1;
				}
				
				if(obstacle_flag == 1)
				{
					avoid_dir = Forward;
					obstacle_flag = 0;
				}
			}
		}
		else if((motor_value.m_status & 0xE0) == 0xA0)
		{
			if(obstacle_flag != 0)
				obstacle_flag = 0;
		}
*/

/* ----------------------------------------------------------------------------------------------------------------------------*/
/* 若不使用中断接收程序，则采用下述线程 */
//! \brief     ZigBee_thread_entry
//! \function  ZigBee无线通信传输
//! \param[in] None
//! \param[out] None
/* 本线程每次接收两个字符，车向指令和灯光信息，若F103发送车向指令后突然挂起，那这里仅接收到一个字符，然后死循环，等待下一个字符；
若发送车向指令时本线程未在运行，则将错过该数据，并可能将灯光信息作为数组第一个数据。在本线程中，数组数据接收错位是经常性发生的。
如何避免错位接收，是本线程需要的问题。
错误现象：设照明按键已按下（在未能再次按下时，照明按键不弹开），且同时长按喇叭键，则蜂鸣信号与灯光信号将先后发给本芯片。
未错位时，首地址存喇叭信号和车向信息，次地址存灯光信号
错位时，首地址存灯光信号，次地址存喇叭信号和车向信息。为此得程序修改如下：
	while(True)
	{		
		Usart_ReceiveNonBlocking(USARTx_ZigBee, 2);
		
		if(*ReceiveBuf != Lighting)
		{
			if(*ReceiveBuf != Trumpet)
			{
				vehicle_dir = *ReceiveBuf;
				Trumprt_Switch = 0;
			}
			else
				Trumprt_Switch = *ReceiveBuf;
			Light_Switch = *(ReceiveBuf + 1);				
		}
		else
		{
			Light_Switch = *ReceiveBuf;
			if(*(ReceiveBuf + 1) != Trumpet)
			{
				vehicle_dir = *(ReceiveBuf + 1);
				Trumprt_Switch = 0;
			}
			else
				Trumprt_Switch = *(ReceiveBuf + 1);
		}
		
		rt_thread_delay(100);
	}
当*ReceiveBuf不等于Trumpet，但实际上是因为车灯关闭，发来的是0, 但接收的仍是灯光信息；此时执行第一个If语句，将造成：
车灯信息0送给了车向标识，车向信息送给了车灯标识。
当车灯信号亮时，才会正确地执行第二条语句。应对措施：灯亮和灯灭均用两个非0不相等字符表示；当无车信号时，默认发非0
字符。无信号时，均发0*/
//static void ZigBee_thread_entry(void *parameter)
//{	
//	uint8_t ReceiveBuf[3];
//	
//	while(True)
//	{		
//		Usart_ReceiveNonBlocking(USARTx_ZigBee, ReceiveBuf, 2);
//		
//		if((*ReceiveBuf != Lighting) && (*ReceiveBuf != 0))
//		{
//			if(*ReceiveBuf != Trumpet)
//			{
//				vehicle_dir = *ReceiveBuf;
//				Trumprt_Switch = 0;
//			}
//			else
//				Trumprt_Switch = *ReceiveBuf;
//			Light_Switch = *(ReceiveBuf + 1);				
//		}
//		else
//		{
//			Light_Switch = *ReceiveBuf;
//			if(*(ReceiveBuf + 1) != Trumpet)
//			{
//				vehicle_dir = *(ReceiveBuf + 1);
//				Trumprt_Switch = 0;
//			}
//			else
//				Trumprt_Switch = *(ReceiveBuf + 1);
//		}
		
		/* 下面这个显示数字的程序会造成系统卡死，万万不可使用 */
////		LCD_ClearWindows(25,240,240,256,WHITE);
////		LCD_Numberprintf(25,240,235,256,font_size16,RED,end_mode,vehicle_dir);
////		LCD_ClearWindows(25,260,240,276,WHITE);
////		LCD_Numberprintf(25,260,235,276,font_size16,RED,end_mode,Light_Switch);
////		LCD_ClearWindows(25,280,240,296,WHITE);
////		LCD_Numberprintf(25,280,235,296,font_size16,RED,end_mode,Trumprt_Switch);
////		rt_thread_delay(100);
//	}
//}


// end of file
