/*--------------------------------------------------------------------------*/
/* the includes */
#include "app.h"

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */
extern uint8_t DMA_RX_FLAG;
uint8_t ArrayBuf[15] = {"hello world!!!"};
uint8_t Array123[10] = {};
uint8_t x=0;
uint8_t lcd_id[12];				//存放LCD ID字符串
extern uint8_t transfer_dir;
extern uint8_t vehicle_dir;
extern uint8_t Light_Switch;
extern uint8_t Trumprt_Switch;
GPS_BDS_Infortypedef Position_Infor;
/*--------------------------------------------------------------------------*/
/* the functions */

// **************************************************************************
// the functions

//! \brief     LED Control
//! \param[in] None
//! \param[out] None
void Float_LED(void)
{
	PAout(6)=0;
	PAout(7)=1;
	Delay(16800000);
	PAout(6)=1;
	PAout(7)=0;
	Delay(16800000);
}

//! \brief     LED Control
//! \param[in] None
//! \param[out] None
void Display_Color(void)
{
	uint16_t Word_Color;
	/* 画笔颜色：红色 */    	
	switch(x)
	{
		case 0:
			LCD_Clear(WHITE);
			break;
		case 1:
			LCD_Clear(BLACK);
			break;
		case 2:
			LCD_Clear(BLUE);
			break;
		case 3:
			LCD_Clear(LGRAY);
			break;
		case 4:
			LCD_Clear(MAGENTA);
			break;
		case 5:
			LCD_Clear(GREEN);
			break;
		case 6:
			LCD_Clear(CYAN);
			break; 
		case 7:
			LCD_Clear(YELLOW);
			break;
		case 8:
			LCD_Clear(BRRED);
			break;
		case 9:
			LCD_Clear(GRAY);
			break;
		case 10:
			LCD_Clear(LGRAY);
			break;
		case 11:
			LCD_Clear(BROWN);
			break;
	}
	Word_Color = RED;	  
	LCD_Multiwordsprintf(10,50,90,70,font_size24,Word_Color,enter_mode,"°智能车控制仪");  					 
	x++;
	if(x==12)
		x=0;
	delay_ms(500);
}

//! \brief     LED Control
//! \param[in] None
//! \param[out] None
void PWM_LED(void)
{ 	
	delay_ms(10);	 
	//Plus_dir==1 PWM_duty_val递增
	if(Plus_dir==1)
		PWM_duty_val+=5;
	//Plus_dir==0 PWM_duty_val递减 
	else 
		PWM_duty_val-=5;	
	//PWM_duty_val到达300后，方向为递减
	if(PWM_duty_val>1000)
		Plus_dir=0;
	//PWM_duty_val递减到0后，方向改为递增
	if(PWM_duty_val==0)
		Plus_dir=1;	
	//修改比较值，修改占空比
	TIM_SetCompare1(Motor_PWM_TIMx,PWM_duty_val);	
	TIM_SetCompare2(Motor_PWM_TIMx,PWM_duty_val);	
	TIM_SetCompare3(Motor_PWM_TIMx,PWM_duty_val);	
	TIM_SetCompare4(Motor_PWM_TIMx,PWM_duty_val);	
}
//! \brief     LED Control
//! \param[in] None
//! \param[out] None
void TX_RX_Test(void)
{
	uint8_t receivech = '1';
	//receivech = Usart_ReceiveByte(USARTx_ZigBee);
	
	if(transfer_dir == '1')
	{
		PAout(6) = 1;
		PAout(7) = 0;
	}
	else if(transfer_dir == '2')
	{
		PAout(6) = 0;
		PAout(7) = 1;
	}
	transfer_dir = 0;
	Usart_SendByte(USARTx_ZigBee, '1');
}

//! \brief     LED Control
//! \param[in] None
//! \param[out] None
void USART_PutString(void)
{
	uint8_t ReceiveBuf[3];
	*ReceiveBuf = Usart_ReceiveByte(USARTx_GPS_BDS);
	Usart_SendByte(USARTx_GPS_BDS, *ReceiveBuf);
	
//	if(PAout(7) == 0)
//		PAout(7) = 1;
//	else
//		PAout(7) = 0;
	
	delay_ms(200);
}

//! \brief     LED Control
//! \param[in] None
//! \param[out] None
void USART_GPS_SendString(void)
{	
	if(DMA_RX_FLAG)
	{
		GPS_BDS_Infor_Search(ReceiveSateBuf, ReceiveDMABuf);
		Usart_SendString(USARTx_ZigBee, ReceiveSateBuf);				
		DMA_RX_FLAG = 0;
		DMA_GPS_BDS_Cmd_Enable();
	}
	delay_ms(300);
}

//! \brief     LED Control
//! \param[in] None
//! \param[out] None
void Pid_Motor(void)
{
	//pid_mine_calc(&pid);
}

//! \brief     LED Control
//! \param[in] None
//! \param[out] None
void _TransportArrayCopy(uint8_t *conver_str, uint8_t *str, uint16_t num)
{
	uint8_t str_count;
	str_count = 0;
	*conver_str = num;
	while('\0' != *(str + str_count))
	{
		*(conver_str + str_count + 1) = *(str + str_count);
		str_count += 1;
	}
}

//! \brief     LED Control
//! \param[in] None
//! \param[out] None
void Display_Arry_test(void)
{
	uint8_t temparray[8];
	int16_t temp;
//	_TransportArrayCopy(Array123, ArrayBuf, 1);
////	*Array123 = 1;
////	memcpy(Array123 + 1, ArrayBuf, sizeof(ArrayBuf));
	temp = DS18B20_Get_Temp();	
//	GetDS18B20Temperature(temparray);
	delay_ms(100);
}

//! \brief     DS18B20_Test
//! \param[in] None
//! \param[out] None
void DS18B20_Test(void)
{

}

//! \brief     Touch_test
//! \param[in] None
//! \param[out] None
void Touch_test(void)
{
	float xf, yf;
	int16_t xs, ys;
	static uint8_t temp = 0;
	static uint32_t x, y; 
	static uint8_t xarray[10] = {0}, t = 0, j, k = 0;
	TP_LCD_Coordinate_Typedef tp_v = TPLCD_Value_Initial;
	
	if(!temp)
	{
//		TP_LCD_Ajust(&tp_v);				/* 触摸屏校正函数 */
		temp = 1;
	}
	
	Read_TP_LCD_KeyStatus(&tp_v);
	LCD_DrawRectangle(50, 50, 160, 120, BLUE);
	
	if(tp_v.keystatus)
	{
		xf = tp_v.x_fac;
		yf = -tp_v.y_fac;
		xs = -tp_v.x_off;
		ys = tp_v.y_off;
		if((tp_v.new_xplox >= 50) && (tp_v.new_yplox >= 50) && (tp_v.new_xplox < 160) && (tp_v.new_yplox < 120))
			PAout(6) = 0;
		
		x = xf * 1000000;
		y = yf * 1000000;

		while(t < 4)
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
			else if(t == 3)
			{
				x = xs;
			}
			else if(t == 4)
			{
				x = ys;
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
			k = 0;		
			if(t == 1)
			{
				LCD_ClearWindows(100,140,240,156,WHITE);
				LCD_Multiwordsprintf(100,140,235,156,font_size16,RED,end_mode,xarray);	
			}	
			else if(t == 2)
			{
				LCD_ClearWindows(100,160,240,176,WHITE);
				LCD_Multiwordsprintf(100,160,235,176,font_size16,RED,end_mode,xarray);	
			}		
			else if(t == 3)
			{
				LCD_ClearWindows(100,180,240,196,WHITE);
				LCD_Multiwordsprintf(100,180,235,196,font_size16,GREEN,end_mode,xarray);	
			}	
			else if(t == 4)
			{
				LCD_ClearWindows(100,200,240,216,WHITE);
				LCD_Multiwordsprintf(100,200,235,216,font_size16,GREEN,end_mode,xarray);	
			}				
		}
	}		
				
	else
	{
		uint8_t i;
		for(i = 0; i < 10; i ++)
		{
			*(xarray + i) = 0;
		}
		t = 0;
		PAout(6) = 1;
		PAout(7) = 1;    
	}
}

//! \brief     Motor_Control_Test
//! \param[in] None
//! \param[out] None
void Motor_Control_Test(void)
{
	MOTOR_Typedef motor_value = MOTOR_DEFAULTS;
	PID_MINE pid1 = PIDMINE_DEFAULTS;
	PID_MINE pid2 = PIDMINE_DEFAULTS;
	uint8_t flag = 0, count = 0;
	uint16_t cap_temp_1 = 0, cap_temp_2 = 0;
	
	Motor_Work(&motor_value, &pid1, &pid2);
	Velocity_PWMConfigure(&motor_value, 1-1, 500-1);			
	ForwardConfigure(&motor_value, &pid1, &pid2);	
	
	while(1)
	{
//		ForWard_Wave_Enable_Bits();		
//		delay_ms(30);				/* 给100ms的时间，让中断服务程序能够处理完毕 */
//		BackWard_Wave_Enable_Bits();
//		delay_ms(30);				/* 给100ms的时间，让中断服务程序能够处理完毕 */
//		Get_WaveDistance(cap_temp1, &cap_temp_1);
//		Get_WaveDistance(cap_temp2, &cap_temp_2);
//		
//		if(flag == 0)
//		{			
//			if((cap_temp_1 <= 40) && (cap_temp_1 >= 15))
//			{
//				flag = 1;
//				Velocity_PWMConfigure(&motor_value, 800-1, 1-1);					
//			}
//			else if((cap_temp_2 <= 40) && (cap_temp_2 >= 15))
//			{
//				flag = 2;
//				Velocity_PWMConfigure(&motor_value, 1-1, 800-1);						
//			}
//			else if((cap_temp_1 <= 15) && (cap_temp_2 <= 15))
//			{
//				flag = 3;
//				Velocity_PWMConfigure(&motor_value, 1-1, 1-1);			
//			}
//		}
//		else
//		{
//			if(flag == 1)
//			{
//				if((cap_temp_1 <= 10) && (cap_temp_2 - cap_temp_1) <= 10)
//				{
//					Velocity_PWMConfigure(&motor_value, 1-1, 1-1);			
//				}
//				else if((cap_temp_1 > 40) && (cap_temp_2 > 40))
//				{
//					flag = 0;
//				}
//			}
//			else if(flag == 2)
//			{
//				if((cap_temp_2 <= 10) && (cap_temp_1 - cap_temp_2) <= 10)
//				{
//					Velocity_PWMConfigure(&motor_value, 1-1, 1-1);				
//				}
//				else if((cap_temp_1 > 40) && (cap_temp_2 > 40))
//				{
//					flag = 0;
//				}
//			}
//			else if(flag == 3)
//			{
//				if((cap_temp_1 > 40) && (cap_temp_2 > 40))
//				{
//					flag = 0;
//				}
//			}
//			
//			if(flag == 0)
//			{
//				Velocity_PWMConfigure(&motor_value, 500-1, 500-1);				
//			}
//		}
//		
//		LCD_ClearWindows(25,100,240,116,WHITE);
//		LCD_Numberprintf(25,100,235,116,font_size16,RED,end_mode,cap_temp_1);
//		LCD_ClearWindows(25,120,240,136,WHITE);
//		LCD_Numberprintf(25,120,235,136,font_size16,RED,end_mode,cap_temp_2);
		
//		if(motor_value.left_forward_duty == 1000-1)
//		{
//			flag = 1;
//			count ++;
//		}
//		else if(motor_value.left_forward_duty == 400-1)
//		{
//			flag = 0;
//			count ++;
//		}
//		
//		if((count == 1) || (count == 5))
//		{
//			ForwardConfigure(&motor_value);				
//			count = 1;
//		}
//		else if(count == 3)
//		{
//			BackwardConfigure(&motor_value);
//		}
//	
//		ForwardConfigure(&motor_value, &pid1, &pid2);	
		delay_ms(1000);
//		BackwardConfigure(&motor_value, &pid1, &pid2);	
		delay_ms(1000);
//		if(flag)
//		{
//			Motor_SpeedDown(&motor_value, 50);
//		}
//		else
//		{
//			Motor_SpeedUp(&motor_value, 50);
//		}
	}
}

//! \brief     TIM_CAP_Test
//! \param[in] None
//! \param[out] None
void TIM_CAP_Test(void)
{
	uint16_t cap_temp = 0;
	uint16_t cap_temp_1, cap_temp_2;
	uint8_t Infra_Wave = 1;			/* 控制超声波测距与红外避障的切换 */
	
	delay_ms(100);					/* 给100ms的时间，做好准备 */
	while(Infra_Wave == 0)
	{	
		ForWard_Wave_Enable_Bits();		
		delay_ms(50);				/* 给100ms的时间，让中断服务程序能够处理完毕 */
		Get_WaveDistance(cap_temp1, &cap_temp_1);
		ForWard_Wave_Enable_Bits();		
		delay_ms(50);				/* 给100ms的时间，让中断服务程序能够处理完毕 */		
		Get_WaveDistance(cap_temp1, &cap_temp_2);
		
		/* 校验，两次之差小于3，若满足，则取平均 */
		if(1 == Check_WaveDistance(cap_temp_1, cap_temp_2, &cap_temp))
			LED1_GPIO_SET;
		else
			LED1_GPIO_CLR;
		LCD_ClearWindows(25,100,240,116,WHITE);
		LCD_Numberprintf(25,100,235,116,font_size16,RED,end_mode,cap_temp);
		
		BackWard_Wave_Enable_Bits();
		delay_ms(50);				/* 给100ms的时间，让中断服务程序能够处理完毕 */
		if((Get_WaveDistance(cap_temp2, &cap_temp)))
			LED2_GPIO_SET;
		else
			LED2_GPIO_CLR;
		LCD_ClearWindows(25,120,240,136,WHITE);
		LCD_Numberprintf(25,120,235,136,font_size16,RED,end_mode,cap_temp);
	}
	
	while(Infra_Wave == 1)
	{
//		if(Read_Left_InfraRed_L)
//			LED1_GPIO_SET;
//		else if(Read_Left_InfraRed_H)
//			LED1_GPIO_CLR;
//		
//		if(Read_Right_InfraRed_L)
//			LED2_GPIO_SET;
//		else if(Read_Right_InfraRed_H)
//			LED2_GPIO_CLR;
		
		if(Read_PYRO_GPIO_H)
			LED1_GPIO_SET;
		else
			LED1_GPIO_CLR;
	}
	
	while(Infra_Wave == 2)
	{
		LCD_ClearWindows(25,120,240,136,WHITE);
		LCD_Numberprintf(25,120,235,136,font_size16,RED,end_mode,vehicle_dir);
		LCD_ClearWindows(25,140,240,156,WHITE);
		LCD_Numberprintf(25,140,235,156,font_size16,RED,end_mode,Light_Switch);
		LCD_ClearWindows(25,160,240,176,WHITE);
		LCD_Numberprintf(25,160,235,176,font_size16,RED,end_mode,Trumprt_Switch);
		delay_ms(200);
	}
}

/* 最好加个限定条件，比如当某标志位为1时，开启定时器，否则，关闭定时器 */
//! \brief     Measure_Motor_Speed
//! \param[in] None
//! \param[out] None
void Measure_Motor_Speed(void)
{	
	MOTOR_Typedef motor_value = MOTOR_DEFAULTS;
	PID_MINE pid1 = PIDMINE_DEFAULTS;
	PID_MINE pid2 = PIDMINE_DEFAULTS;
	
	float rad_circle1 = 0.0f, rad_circle2 = 0.0f;
	float journey1 = 0.0f, journey2 = 0.0f;
	int16_t lf_pwm_high = 0, rf_pwm_high = 0;
	uint16_t rand_pulse1, rand_pulse2, time_t = 0;
	
	pid1.Ref = 2.0f;			/* 转速输入，?转/秒 */
	pid2.Ref = 2.0f;			/* 转速输入，?转/秒 */
	
	pid1.Kp = 18.0f;
	pid1.Ki = 30.0f;
	
	pid2.Kp = 19.0f;
	pid2.Ki = 28.0f;
	
	lf_pwm_high = 400;
	rf_pwm_high = 400;
	
	Motor_Work(&motor_value, &pid1, &pid2);
	ForwardConfigure(&motor_value, &pid1, &pid2);		
	Velocity_PWMConfigure(&motor_value, 0, 0);
	Measure_TIMx->CNT = 0;
	
	while(1)
	{		
		if(Measure_Time.timer_sum1 != 0)
		{
			get_motorspeed_Measure(Measure_Time.timer_sum1, &rad_circle1);
			get_velocity_Measure(Measure_Time.timer_sum1, &journey1);
			Measure_Time.timer_sum1 = 0;
		}
		else
		{
			if(Measure_Time.timeout1 >= 5)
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
			if(Measure_Time.timeout2 >= 5)
			{
				rad_circle2 = 0;
				journey2 = 0;				
			}
		}
		
		pid1.Fdb = rad_circle1;
		pid_inc_calc(&pid1, &lf_pwm_high);
		Velocity_LeftPWMConfigure(&motor_value, lf_pwm_high);
		
		pid2.Fdb = rad_circle2;
		pid_inc_calc(&pid2, &rf_pwm_high);
		Velocity_RightPWMConfigure(&motor_value, rf_pwm_high);
		
		Usart_SendByte(USARTx_ZigBee, rand_pulse1);
		//Usart_SendByte(USARTx_ZigBee, rand_pulse2);
		
		rand_pulse1 = 100 * rad_circle1;		/* if rad_circle1 = 0.5, then it will become 50; else if rad_circle1 = 2.6, it will be 260 */
		rand_pulse2 = 100 * rad_circle2;
				
		LCD_ClearWindows(25,60,180,76,WHITE);
		LCD_Numberprintf(25,60,180,76,font_size16,RED,end_mode,rand_pulse1);	
		LCD_ClearWindows(25,80,180,96,WHITE);
		LCD_Numberprintf(25,80,180,96,font_size16,RED,end_mode,rand_pulse2);			
		
		LCD_ClearWindows(25,120,180,136,WHITE);
		LCD_Numberprintf(25,120,180,136,font_size16,RED,end_mode,rad_circle1);	
		LCD_ClearWindows(25,140,180,156,WHITE);
		LCD_Numberprintf(25,140,180,156,font_size16,RED,end_mode,lf_pwm_high);		
		
		LCD_ClearWindows(25,180,180,196,WHITE);
		LCD_Numberprintf(25,180,180,196,font_size16,BLUE,end_mode,rad_circle2);	
		LCD_ClearWindows(25,200,180,216,WHITE);
		LCD_Numberprintf(25,200,180,216,font_size16,BLUE,end_mode,rf_pwm_high);	
		
		time_t ++;
		if(time_t >= 200)
		{
			ForwardConfigure(&motor_value, &pid1, &pid2);
			time_t = 0;
		}
		else if(time_t >= 100)
		{
			BackwardConfigure(&motor_value, &pid1, &pid2);
		}
		delay_ms(200);	
	}
}

/* 
 * 闭环控制系统，输出为转速，参考输入Ref为电压值，预取0 ~ 5V，当Ref = 5V时，要求PWM占空比100%，PWM电压输出最高，转速最大；
 * PWM输出电压的范围由驱动电压决定，根据电机参数表，当PWM占空比最大，电机驱动电压最大时，可得最高转速nmax，此时Ref取最大，
 * 稳定运行时，Fdb = Refmax，可得反馈变送变比Ka = Refmax / nmax。此后，转速n只受Ref控制，当Ref = 0.5Refmax时，转速即最大
 * 稳定转速的一半。最大转速值可在电机空载运行时，施加7.2V或6V电压，当电机稳定旋转时测得，或取电机参数表的额定转速值，那么
 * 调节Ref在0 ~ 5变化，即可使转速n在0 ~ 最大额定转速间变化。采用开环控制时，Ref输入的值不能使转速达到效果，因为偏差必定存在，
 * 为此引入转速单闭环系统。转速单闭环，设置PI控制器环节，其输出u(k)控制PWM开度变化，使占空比为0 ~ 100%可调。当然，控制电压
 * u(k)应该是有范围的，比如0 ~ 10V，当u(k) = 0时，PWM占空比为0，当u(k) = 10时，PWM占空比100%，这样两者之间的比例增益即Ks=10.
 * 那u(k)如何能使输出量与PWM占空比一一对应呢？
 * 首先，u(k)来源于P和I两个环节，两个环节的前面则是输入偏差e(k),它的值等于Ref - Fdb。如果只有P控制，假设Ref取5，Fdb反馈是4，
 * 那e(k) = 1，u(k) = Kp * e(k),我们要使转速符合预期，需要让PWM占空比增加20%，因为Ref是5，PWM就应该100%占空比输出，故Kp应该
 * 取20，e(k) = 1, PWM + 20%; e(k) = 0, PWM + 0; 若Ref = 0，Fdb = 5, -->e(k) = -5, PWM - 100%。这个意思，就是说，PWM应该随
 * u(k)的值而做增量，不管是位置式还是增量式PID，都采用PWM增量的形式，并且，要求有一个初始的Ref，初始的PWM值。我们可以看到，
 * PWM每次的变化都很大。使用增量式PID的话，PWM的值应该时刻更新，最新的变化只需在上一个更新值的基础上增加一个u(k)即可。比如，
 * e(k) = 0.9, e(k - 1) = 1, 在e(k - 1) = 1的时候，PWM占空比为80%，增量u(k) = Kp * [e(k) - e(k - 1)] = 
 */
//! \brief     PID_CloseLoop_System
//! \param[in] None
//! \param[out] None
void PID_CloseLoop_System(void)
{
	TP_LCD_Coordinate_Typedef tp_v = TPLCD_Value_Initial;
	PID_MINE pid = PIDMINE_DEFAULTS;
	
	float rad_circle1 = 0.0f, rad_circle2 = 0.0f;
	float left_array[] = {0.26945, 0.36473, -0.1216, 0.67113, -0.2, 0.17625};
	uint16_t usart_data[] = {0, 10, 20, 40, 60, 80, 100, 110, 115, 120, 115, 110, 100};
	uint8_t time_t = 0;
	int16_t pwm_high = 100;
	
	pid.Ref = 5.0f;
	pid.Ka = 5.0f / 50;
	pid.Ks = 10;
	pid.Kp = 0.0f;
	pid.Ki = 0.0f;
	pwm_high = 800;
	
	LCD_DrawRectangle(190, 130, 230, 150, BLUE);
	LCD_DrawRectangle(190, 160, 230, 180, BLUE);
	LCD_DrawRectangle(190, 190, 230, 210, GREEN);
	LCD_DrawRectangle(190, 220, 230, 240, GREEN);
	
	while(1)
	{
		Read_TP_LCD_KeyStatus(&tp_v);	
		if(tp_v.keystatus)
		{
			if((tp_v.new_xplox >= 190) && (tp_v.new_yplox >= 130) 
			 && (tp_v.new_xplox < 230) && (tp_v.new_yplox < 150))
			{
				pid.Kp ++;
			}
			else if((tp_v.new_xplox >= 190) && (tp_v.new_yplox >= 160) 
				  && (tp_v.new_xplox < 230) && (tp_v.new_yplox < 180))
			{
				pid.Kp --;
			}
			else if((tp_v.new_xplox >= 190) && (tp_v.new_yplox >= 190) 
				  && (tp_v.new_xplox < 230) && (tp_v.new_yplox < 210))
			{
				pid.Ki ++;
			}
			else if((tp_v.new_xplox >= 190) && (tp_v.new_yplox >= 220) 
				  && (tp_v.new_xplox < 230) && (tp_v.new_yplox < 240))
			{
				pid.Ki --;
			}
		}

		rad_circle1 = *(left_array + time_t);				
		pid_inc_calc(&pid, &pwm_high);
		pwm_high = pwm_high + pid.Out * pid.Ks;
		rad_circle2 = rad_circle1 + pwm_high / 20;
		pid.Fdb = rad_circle2 * pid.Ka;

		LCD_ClearWindows(25,140,180,156,WHITE);
		LCD_Numberprintf(25,140,175,156,font_size16,RED,end_mode,pid.Kp);	
		LCD_ClearWindows(25,160,180,176,WHITE);
		LCD_Numberprintf(25,160,175,176,font_size16,RED,end_mode,pid.Ki);				
		LCD_ClearWindows(25,180,180,196,WHITE);
		LCD_Numberprintf(25,180,175,196,font_size16,RED,end_mode,rad_circle2);	
		LCD_ClearWindows(25,200,180,216,WHITE);
		LCD_Numberprintf(25,200,175,216,font_size16,RED,end_mode,pid.Out);	
		LCD_ClearWindows(25,220,180,236,WHITE);
		LCD_Numberprintf(25,220,175,236,font_size16,RED,end_mode,pwm_high);	
		
		Usart_SendByte(USARTx_ZigBee, *(usart_data + time_t));
		delay_ms(1000);	
		time_t ++;		
		if(time_t >= 12)
			time_t = 12;
	}
}

// end of file
