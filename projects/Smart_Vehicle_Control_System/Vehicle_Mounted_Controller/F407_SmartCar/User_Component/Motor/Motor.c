/*--------------------------------------------------------------------------*/
/* the includes */
#include "Motor.h"

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */
uint16_t Plus_dir = 1;
uint16_t PWM_duty_val = 100;

/*--------------------------------------------------------------------------*/
/* the functions */

// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
void PWM_Motor_initial(void)
{
	
}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
void PWM_Motor_pinConfigure(void)
{
	/*定义一个GPIO_InitTypeDef类型的结构体*/
	GPIO_InitTypeDef GPIO_InitStructure;
	
	/* -------------------------定时器通道引脚复用---------------------------------- */
	GPIO_PinAFConfig(Motor_TIMx_CH1_PORT,Motor_TIMx_CH1_PinSource,Motor_GPIO_AF_TIMx); 
	GPIO_PinAFConfig(Motor_TIMx_CH2_PORT,Motor_TIMx_CH2_PinSource,Motor_GPIO_AF_TIMx); 
	GPIO_PinAFConfig(Motor_TIMx_CH3_PORT,Motor_TIMx_CH3_PinSource,Motor_GPIO_AF_TIMx); 
	GPIO_PinAFConfig(Motor_TIMx_CH4_PORT,Motor_TIMx_CH4_PinSource,Motor_GPIO_AF_TIMx); 
  
	/* 定时器通道引脚配置 */															   		
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;    
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; 
	
	/* 定时器通道1引脚配置 */		
	GPIO_InitStructure.GPIO_Pin = Motor_TIMx_CH1_PIN;
	GPIO_Init(Motor_TIMx_CH1_PORT, &GPIO_InitStructure);
	/* 定时器通道2引脚配置 */		
	GPIO_InitStructure.GPIO_Pin = Motor_TIMx_CH2_PIN;
	GPIO_Init(Motor_TIMx_CH2_PORT, &GPIO_InitStructure);
	/* 定时器通道3引脚配置 */		
	GPIO_InitStructure.GPIO_Pin = Motor_TIMx_CH3_PIN;
	GPIO_Init(Motor_TIMx_CH3_PORT, &GPIO_InitStructure);
	/* 定时器通道4引脚配置 */		
	GPIO_InitStructure.GPIO_Pin = Motor_TIMx_CH4_PIN;
	GPIO_Init(Motor_TIMx_CH4_PORT, &GPIO_InitStructure);
	
	/* -------------------------L298N输入控制引脚配置------------------------------ */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;    
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; 
	
	/* 左电机引脚配置 */
	GPIO_InitStructure.GPIO_Pin = L298N_Left_IN1_PIN;
	GPIO_Init(L298N_Left_IN1_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = L298N_Left_IN2_PIN;
	GPIO_Init(L298N_Left_IN2_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = L298N_Left_IN3_PIN;
	GPIO_Init(L298N_Left_IN3_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = L298N_Left_IN4_PIN;
	GPIO_Init(L298N_Left_IN4_PORT, &GPIO_InitStructure);
	
	/* 右电机引脚配置 */
	GPIO_InitStructure.GPIO_Pin = L298N_Right_IN1_PIN;
	GPIO_Init(L298N_Right_IN1_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = L298N_Right_IN2_PIN;
	GPIO_Init(L298N_Right_IN2_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = L298N_Right_IN3_PIN;
	GPIO_Init(L298N_Right_IN3_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = L298N_Right_IN4_PIN;
	GPIO_Init(L298N_Right_IN4_PORT, &GPIO_InitStructure);	
}

// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
void PWM_Motor_functionConfigure(void)
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;

	// 采样时钟分频
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	// 计数方式
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;	
	
	/* 累计 TIM_Period个后产生一个更新或者中断*/		
	//当定时器从0计数到8399，即为8400次，为一个定时周期
	TIM_TimeBaseStructure.TIM_Period = Motor_TIMx_CHx_Period;       	
	// 通用控制定时器时钟源TIMxCLK = HCLK/2=84MHz 
	// 设定定时器频率为=TIMxCLK/(TIM_Prescaler+1)=100KHz
	TIM_TimeBaseStructure.TIM_Prescaler = Motor_TIMx_CHx_Prescaler;	
	// 初始化定时器TIMx, x[2,3,4,5,12,13,14] 
	TIM_TimeBaseInit(Motor_PWM_TIMx, &TIM_TimeBaseStructure);
	
	/*PWM模式配置*/
	/* PWM1 Mode configuration: Channel1 */
	//配置为PWM模式1
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;	    
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;	
	//当定时器计数值小于CCR1_Val时为高电平
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; 
//	TIM_OCInitStructure.TIM_Pulse = 2800-1;	
 	
	//使能通道1	
	TIM_OC1Init(Motor_PWM_TIMx, &TIM_OCInitStructure);	
	/*使能通道1重载*/
	TIM_OC1PreloadConfig(Motor_PWM_TIMx, TIM_OCPreload_Enable);	
	//使能通道2	
	TIM_OC2Init(Motor_PWM_TIMx, &TIM_OCInitStructure);
	/*使能通道2重载*/
	TIM_OC2PreloadConfig(Motor_PWM_TIMx, TIM_OCPreload_Enable);		
	//使能通道3	
	TIM_OC3Init(Motor_PWM_TIMx, &TIM_OCInitStructure);
	/*使能通道3重载*/
	TIM_OC3PreloadConfig(Motor_PWM_TIMx, TIM_OCPreload_Enable);		
	//使能通道4	
	TIM_OC4Init(Motor_PWM_TIMx, &TIM_OCInitStructure);	
	/*使能通道4重载*/
	TIM_OC4PreloadConfig(Motor_PWM_TIMx, TIM_OCPreload_Enable);		
  
	//ARPE使能 
    TIM_ARRPreloadConfig(Motor_PWM_TIMx, ENABLE);

	// 使能定时器
	TIM_Cmd(Motor_PWM_TIMx, ENABLE);	
}

// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
void PWM_Motor_eventConfigure(void)
{
	
}

// **************************************************************************
// the API functions
//! \brief     LED ON
//! \param[in] led
//! \param[out] None
/*
void example(void)
{
}
*/ 

/* ------------------------------------------------- 直流调速单闭环控制系统 -------------------------------------------------------------
 * 图例：		     + 	     e(k)			   u(k)				   out(out = 0 ~ 999)						     Ud0			转速n
	参考输入电压Ref ——> Add ——————> PID控制器 ——————> 输出饱和限幅 —————————————————> PWM占空比输出(0% ~ 99.9%) ————> 直流电机 ———————>
					   - ^                                                                                                        |
						 |	测速反馈电压Fdb 		电压量		trans_ratio = Refmax / nmax			转速量			          	  |
						 | <—————————————————————————————————————— 检测与转换，反馈变送 <—————————————————————————————————————————|
 * 控制PWM输出电压Ud0可直接控制直流电机转速（改变电枢电压调速）
 * 当转速稳定在一定值时，即达到稳态，此时可求出转换变送比trans_ratio = Ref / n，单位：V/(r/s) = (V * s) / r
 * 因PWM高电平时间只在0 ~ 999变化，代表PWM占空比仅为0 ~ 99.9%，故必须加输入限幅。下面将从位置式PID和增量式PID来分析PWM输出变换：
	数字PID表达式：D(z) = U(z) / E(z) = Kp + Ki * [z / (z - 1)] + Kd * [(z - 1) / z)]，则U(z) = D(z) * E(z)
	或可使PID三项分开，即：Up(z) = Kp * E(z), Ui(z) = Ki * [z / (z - 1)], Ud(z) = Kd * [(z - 1) / z)]，最终U(z) = Up(z) + Ui(z) + Ud(z)
	1、位置式PID
	U(k) = U(k - 1) + Kp * [e(k) - e(k - 1)] + Ki * e(k) + Kd * [e(k) - 2e(k - 1) + e(k - 2)];
	或：U(k) = Up(k) + Ui(k) + Ud(k) = Kp * e(k) + Ki * e(k) + Ui(k - 1) + Kd * [e(k) - e(k - 1)]
	由式可知，最终的PID输出u(k)实际上是累加后的结果，为PWM直接的输入值，为防止u(k)过大或过小导致PWM超出可调范围，故必须添加输出限幅环节，
	限幅为：0 <= u(k) <= 999
	一般情况下不需要微分调节，故PID输出量可表示为：
	U(k) = u(k - 1) + Kp * [e(k) - e(k - 1)] + Ki * e(k)
	或：U(k) = Up(k) + Ui(k) = Kp * e(k) + Ki * e(k) + Ui(k - 1)
	2、增量式PID
	顾名思义，取增量△U(k) = U(k) - U(k - 1) = Kp * [e(k) - e(k - 1)] + Ki * e(k) + Kd * [e(k) - 2e(k - 1) + e(k - 2)]
	或：△U(k) = △Up(k) + △Ui(k) + △Ud(k)。其中：
		△Up(k) = Up(k) - Up(k - 1) = Kp * e(k) - Kp * e(k - 1)
	    △Ui(k) = Ui(k) - Ui(k - 1) = [Ki * e(k) + Ui(k - 1)] - Ui(k - 1) = Ki * e(k)
		△Ud(k) = Ud(k) - Ud(k - 1) = Kd * [e(k) - e(k - 1)] - Kd * [e(k - 1) - e(k - 2)]
		即：△U(k) = △Up(k) + △Ui(k) + △Ud(k) = Kp * [e(k) - e(k - 1)] + Ki * e(k) + Kd * [e(k) - 2e(k - 1) + e(k - 2)]
	△u(k)可正可负，PWM值与u(k)成比例关系，如PWM_Out(hight_t)直接变为PWM_Out(hight_t + △u(k) * Ks)，同样需要做限幅，限幅为：
	0 <= [hight_t + △u(k) * Ks] <= 999
	一般情况下不需要微分调节，故PID输出量可表示为：
	△U(k) = U(k) - U(k - 1) = Kp * [e(k) - e(k - 1)] + Ki * e(k)
	或：△U(k) = △Up(k) + △Ui(k) = Kp * e(k) - Kp * e(k - 1) + Ki * e(k) = Kp * [e(k) - e(k - 1)] + Ki * e(k)
	注意：Ui(k - 1)是Ki * e(k - j)的累加和，j等于小于0的任意自然数。即：Ui(k - 1)理论上 >= Ki * e(k - 1)
 * 上述两种PID，位置式PID需要积分限幅和输出限幅，增量式PID只需要输出限幅。其中积分限幅会给整个系统带来一个问题：
   饱和限幅后，速度输出稳定，但达不到正常标准，以致于Ref始终大于Fdb，e(k) ≠ 0，积分环节不断累积误差，但输出被限幅，执行器PWM无反应，以
   致误差无法消除，积分累积，深度饱和，输出u(k)越来越大，最终[u(k) - out]的值不断增加。当转速增加超过Ref时，Fdb增加，e(k) < 0，积分退
   饱和，但因深度饱和过多，以致退出饱和速度很慢。为此，应防止积分进入饱和，可采取抗积分饱和措施。如遇限积分饱和法，遇限饱和时，去掉积
   分项；不饱和时，引入积分项。还有如反馈抑制积分饱和法，将饱和输出与饱和输入之差作为正反馈引到积分项作为输入。
 * 针对两种PID，可分别设计两种算法，在使用时可择机选取一种，算法如下。
-------------------------------------------------------------------------------------------------------------------------------------- */
//! \brief     pid_mine_calc
//! \param[in] PID
//! \param[out] None
void pid_mine_calc(PID_MINE* v)
{	
    float Err, uk;

    Err = v->Ref - v->Fdb;

	/* Compute the proportional output */
	v->Up = v->Kp * Err;

	/* 
	 * 抗积分饱和措施，防止积分值过大，常见于位置式PID
	 * Kw = 0，不做抗饱和措施；Kw = 1，遇限积分削弱；Kw = 2或其它，反馈抑制积分饱和
	 */
	/* Compute the integral output */
	if (v->kw == 0)
		v->Ui = v->Ui + v->Ki * Err;
	else if (v->kw == 1)
	{   
		if ((v->SatErr == 0) || ( Err * v->SatErr > 0))
			v->Ui = v->Ui + v->Ki * Err;
	} 
	else
		v->Ui = v->Ui + v->Ki * Err + v->Kc * v->SatErr;

	/* Compute the derivative output */
	// v->Ud = v->Ud1 / (v->N + 1) + v->Kd * (Err - v->Err1) * v->N / (v->N + 1);
	/* 不需要使用微分调节时，可令Kd为0 */
	v->Ud = v->Kd * (Err - v->Err1);

	/* Compute the pre-saturated output */
	uk = v->Up + v->Ui + v->Ud;
	v->OutPreSat = uk;

	/* 对于PWM可言，可调范围0~999，故：OutMax = 999，OutMin = 0 */
    /* Saturate the output */
    if (v->OutPreSat > v->OutMax)
        v->Out = v->OutMax;
    else if (v->OutPreSat < v->OutMin)
        v->Out = v->OutMin;
    else
        v->Out = v->OutPreSat;

	/* 用于抗积分饱和 */
    /* Compute the saturate difference */
    v->SatErr = v->Out - v->OutPreSat;

	/* Err = e(k), Err1 = e(k - 1) */
    /* Update the previous proportional output */
    v->Err1 = Err; 
    v->Ud1 = v->Ud;
}

/* 转速为0时，尽量不要做PID调速处理，只有车子稳定能运行时，才可使用，堵转不需要调速 */
//! \brief     pid_inc_calc
//! \param[in] PID
//! \param[out] None
void pid_inc_calc(PID_MINE* v, int16_t *pwm_value)
{
    float Err, uk;

    Err = v->Ref - v->Fdb;

	/*
	 * 增量式PID控制方式
	 * △U(k) = U(k) - U(k - 1) = Kp * [e(k) - e(k - 1)] + Ki * e(k) + Kd * [e(k) - 2e(k - 1) + e(k - 2)]
	 * 令：v->Up = v->Kp * [e(k) - e(k - 1)];
	 * 	   v->Ui = v->Ki * e(k);
	 *	   v->Ud = v->Kd * [e(k) - 2e(k - 1) + e(k - 2)];
	 * 上述三式，结果均为增量，即，现在之值减上一个时间之值。增量式PID不需要抗积分饱和。
     */
	/* Compute the proportional output */
	v->Up = v->Kp * (Err - v->Err1);
	/* Compute the integral output */
	v->Ui = v->Ki * Err;
	/* if you don't want to use derivative, you can make Kd equal to zero */
	/* Compute the derivative output */
	v->Ud = v->Kd * (Err - v->Err1 * 2 - v->Err2);
	
	/* 本程序中，uk = △U(k) */
	/* Compute the pre-saturated output */
	uk = v->Up + v->Ui + v->Ud;				
	v->OutPreSat = *pwm_value + uk * v->Ks;				/* 常使用单位负反馈 */

	/* 对于PWM而言，可调范围0~999，故：OutMax = 999，OutMin = 0 */
    /* Saturate the output */
    if (v->OutPreSat > v->OutMax)
        v->Out = v->OutMax;
    else if (v->OutPreSat < v->OutMin)
        v->Out = v->OutMin;
    else
        v->Out = v->OutPreSat;
	
	/* Update the real output */
	//v->Out = (v->Out - *pwm_value) / v->Ks;
	/* 输出为整数，因为占空比高电平时间不为小数 */
	*pwm_value = v->Out;
	
	/* Err = e(k), Err1 = e(k - 1), Err2 = e(k - 2) */
    /* Update the previous proportional output */
	v->Err2 = v->Err1;    v->Err1 = Err; 
}

/* --------------------------------------------------------------------------------- */
//! \brief     Left_Forward_Rotate
//! \param[in] Forward
//! \param[out] None
void Left_Forward_Rotate(uint8_t rotate_direct)
{
	if(!rotate_direct)
	{
		L298N_Left_IN1_SET;
		L298N_Left_IN2_CLR;
	}
	else
	{
		L298N_Left_IN1_CLR;
		L298N_Left_IN2_SET;
	}
}

//! \brief     Left_Backward_Rotate
//! \param[in] Forward
//! \param[out] None
void Left_Backward_Rotate(uint8_t rotate_direct)
{
	if(!rotate_direct)
	{
		L298N_Left_IN3_SET;
		L298N_Left_IN4_CLR;
	}
	else
	{
		L298N_Left_IN3_CLR;
		L298N_Left_IN4_SET;
	}
}

//! \brief     Right_Forward_Rotate
//! \param[in] Forward
//! \param[out] None
void Right_Forward_Rotate(uint8_t rotate_direct)
{
	if(!rotate_direct)
	{
		L298N_Right_IN1_SET;
		L298N_Right_IN2_CLR;
	}
	else
	{
		L298N_Right_IN1_CLR;
		L298N_Right_IN2_SET;
	}	
}

//! \brief     Right_Backward_Rotate
//! \param[in] Forward
//! \param[out] None
void Right_Backward_Rotate(uint8_t rotate_direct)
{
	if(!rotate_direct)
	{
		L298N_Right_IN3_SET;
		L298N_Right_IN4_CLR;
	}
	else
	{
		L298N_Right_IN3_CLR;
		L298N_Right_IN4_SET;
	}		
}

//! \brief     AllMotor_Stop
//! \param[in] Stop
//! \param[out] None
void AllMotor_Stop(void)
{
	L298N_Left_IN1_CLR;
	L298N_Left_IN2_CLR;
	L298N_Left_IN3_CLR;
	L298N_Left_IN4_CLR;

	L298N_Right_IN1_CLR;
	L298N_Right_IN2_CLR;	
	L298N_Right_IN3_CLR;
	L298N_Right_IN4_CLR;	
}

/*
 * 独立程序：占空比之值写入变量，供后续查询 
 */
//! \brief     Motor_LeftDutyConfigure
//! \param[in] Motor
//! \param[out] None
void Motor_LeftDutyConfigure(MOTOR_Typedef* v, uint16_t duty)
{
	v->left_duty = duty;
}

//! \brief     Motor_RightDutyConfigure
//! \param[in] Motor
//! \param[out] None
void Motor_RightDutyConfigure(MOTOR_Typedef* v, uint16_t duty)
{
	v->right_duty = duty;
}

//! \brief     Motor_DutyConfigure
//! \param[in] Motor
//! \param[out] None
void Motor_DutyConfigure(MOTOR_Typedef* v, uint16_t duty1, uint16_t duty2)
{
	Motor_LeftDutyConfigure(v, duty1);
	Motor_RightDutyConfigure(v, duty2);
}

//! \brief     MotorAll_DutyConfigure
//! \param[in] MotorAll
//! \param[out] None
void MotorAll_DutyConfigure(MOTOR_Typedef* v, uint16_t duty)
{
	Motor_LeftDutyConfigure(v, duty);
	Motor_RightDutyConfigure(v, duty);
}

/* 独立程序：变量写入寄存器，驱动运转 */
//! \brief     Velocity_PWMConfigure
//! \param[in] Velocity
//! \param[out] None
void Motor_PWMConfigure(MOTOR_Typedef* v)
{
	/*!< 左前方电机PWM控制 */
	Motor_PWM_TIMx->CCR1 = v->left_duty;
	/*!< 左后方电机PWM控制 */
	Motor_PWM_TIMx->CCR2 = v->left_duty;
	/*!< 右前方电机PWM控制 */
	Motor_PWM_TIMx->CCR3 = v->right_duty;
	/*!< 右后方电机PWM控制 */
	Motor_PWM_TIMx->CCR4 = v->right_duty;
}

/*
 * 综合程序：占空比之值写入变量，供后续查询；变量中的占空比之值写入PWM寄存器，驱动运转
 */
//! \brief     Velocity_LeftPWMConfigure
//! \param[in] Motor
//! \param[out] None
void Velocity_LeftPWMConfigure(MOTOR_Typedef* v, uint16_t duty)
{
	Motor_LeftDutyConfigure(v, duty);
	/*!< 左前方电机PWM控制 */
	Motor_PWM_TIMx->CCR1 = v->left_duty;
	/*!< 左后方电机PWM控制 */
	Motor_PWM_TIMx->CCR2 = v->left_duty;	
}

//! \brief     Velocity_RightPWMConfigure
//! \param[in] Motor
//! \param[out] None
void Velocity_RightPWMConfigure(MOTOR_Typedef* v, uint16_t duty)
{
	Motor_RightDutyConfigure(v, duty);	
	/*!< 右前方电机PWM控制 */
	Motor_PWM_TIMx->CCR3 = v->right_duty;
	/*!< 右后方电机PWM控制 */
	Motor_PWM_TIMx->CCR4 = v->right_duty;	
}

//! \brief     Motor_PWMConfigure
//! \param[in] Motor
//! \param[out] None
void Velocity_PWMConfigure(MOTOR_Typedef* v, uint16_t duty1, uint16_t duty2)
{
	Velocity_LeftPWMConfigure(v, duty1);
	Velocity_RightPWMConfigure(v, duty2);
}

//! \brief     VelocityAll_PWMConfigure
//! \param[in] Velocity_Drive
//! \param[out] None
void VelocityAll_PWMConfigure(MOTOR_Typedef* v, uint16_t duty)
{
	Velocity_PWMConfigure(v, duty, duty);
}

//! \brief     Max_DutySearch
//! \param[in] Max_Duty
//! \param[out] None
void left_high_initial(MOTOR_Typedef* v, uint16_t duty_base)
{
	if(v->lf_high_t < duty_base)
		v->lf_high_t = duty_base;
}

//! \brief     Min_DutySearch
//! \param[in] Min_Duty
//! \param[out] None
void right_high_initial(MOTOR_Typedef* v, uint16_t duty_base)
{
	if(v->rf_high_t < duty_base)
		v->rf_high_t = duty_base;
}

/*-----------------------------------------------------------------------------------------
以下程序相互独立，各自构成小车某一个运行状态，为主程序调用的部分。启动、停止、前进、后退、
左转、右转都只是一个控制信号，本身不会使电机产生旋转，需要加减速的配合才能实现这一功能。
-----------------------------------------------------------------------------------------*/
//! \brief     Motor_Work
//! \param[in] Motor_Work
//! \param[out] None
void Motor_Work(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2)
{
	if((v->m_status & 0x80) != 0x80)
	{
		v->m_status = 0x80;
		
		v->lf_high_t = Zero_Duty;
		v->rf_high_t = Zero_Duty;		
		
		pid1->Ref = zero_speed;
		pid2->Ref = zero_speed;
	}
}

//! \brief     Motor_Stop
//! \param[in] 终止
//! \param[out] None
void Motor_Stop(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2)
{
	v->m_status = 0x00;								/* 所有状态清空 */
	v->turn_angle = 0;
	
	pid1->Ref = zero_speed;
	pid2->Ref = zero_speed;
	
	v->lf_high_t = Zero_Duty;
	v->rf_high_t = Zero_Duty;
	
	AllMotor_Stop();								/* 控制方式清除，全0停车 */
}

//! \brief     Motor_Halt
//! \param[in] 暂时停止，使减速为0，保留原状态(即保存m_status除最低位外任何值)
//! \param[out] None
void Motor_Halt(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2)
{	
	if(((v->m_status & 0xE0) == 0xC0) || ((v->m_status & 0xE0) == 0xA0))
	{
		pid1->Ref = zero_speed;
		pid2->Ref = zero_speed;
		
		v->lf_high_t = Zero_Duty;
		v->rf_high_t = Zero_Duty;
		
		v->m_status |= (1 << 0);
	}
}

/*----------------------------------------------------------------------------------
转弯的时候不允许加减速，转弯时的速度需要由转向函数规定
----------------------------------------------------------------------------------*/
//! \brief     Motor_SpeedUp
//! \param[in] SpeedUp
//! \param[out] None
void Motor_SpeedUp(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2, float plus_value)
{
	/* 0xE0--->0b1110 0000, 0xA0--->0b1010 0000, 0xC0--->0b1100 0000 */
	if(((v->m_status & 0xE0) == 0xC0) || ((v->m_status & 0xE0) == 0xA0))
	{
		if(0 == v->turn_angle)
		{
			if(pid1->Ref < full_speed)
			{
				pid1->Ref += plus_value;	
			}
			if(pid2->Ref < full_speed)
			{
				pid2->Ref += plus_value;
			}
		}
	}
}

/*----------------------------------------------------------------------------------
转弯的时候不允许加减速，转弯时的速度需要由转向函数规定
----------------------------------------------------------------------------------*/
//! \brief     Motor_SpeedDown
//! \param[in] SpeedDown
//! \param[out] None
void Motor_SpeedDown(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2, float minor_value)
{
	/* 0xE0--->0b1110 0000, 0xA0--->0b1010 0000, 0xC0--->0b1100 0000 */
	if(((v->m_status & 0xE0) == 0xC0) || ((v->m_status & 0xE0) == 0xA0))
	{
		if(0 == v->turn_angle)
		{
			if((pid1->Ref > minor_value) && (v->lf_high_t >= Initial_Duty))
			{
				pid1->Ref -= minor_value;	
			}
			if((pid2->Ref > minor_value) && (v->rf_high_t >= Initial_Duty))
			{
				pid2->Ref -= minor_value;
			}
		}
	}
}

//! \brief     ForwardConfigure
//! \param[in] Forward
//! \param[out] None
/* ----------------------------------------------------------------------------------------
所谓前进，需四轮共速，理论上应配置相同的PWM占空比，前进时，可加速，可减速。Up_Down的值，在
使用后应立即置0，否则一直加速，将使电机速度不断上升，直至空载转速。设置电机正转。正转时，
若电机前一个状态是后退，则电机先减速至0，切换控制电平，再加速至一定速度
-----------------------------------------------------------------------------------------*/
void ForwardConfigure(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2)
{
	/* 电机正转控制, 0xE0--->0b1110 0000, 0x80--->0b1000 0000 */
	/* 只有最高位为1，且第6位为0时，可开启前进。正在前进的车子，再按前进也是前进 */
	if((v->m_status & 0xE0) == 0x80)
	{
		Left_Forward_Rotate(Anti_Clock_Wise);		/* 因硬件接法问题，此处为逆时针旋转 */
		Left_Backward_Rotate(Clock_Wise);
		Right_Forward_Rotate(Anti_Clock_Wise);		/* 因硬件接法问题，此处为逆时针旋转 */		
		Right_Backward_Rotate(Clock_Wise);
		
		pid1->Ref = initial_speed;
		pid2->Ref = initial_speed;
		
		v->m_status |= (1 << 6);					/* 第6位置1，其它位不变 */
	}
	
	/* 若上一个状态是后退，建议先减速至0，切换控制方式后，再启动。给予电机换向的缓冲时间，避免因惯性损坏电机 */
	/* 0xE0--->0b1110 0000, 0xA0--->0b1010 0000 */
	else if(((v->m_status & 0xE0) == 0xC0) || ((v->m_status & 0xE0) == 0xA0))
	{
		if(((v->m_status & 0xE0) == 0xA0) || (v->turn_angle != 0) || ((v->m_status & 0x81) == 0x81))
		{			
			pid1->Ref = initial_speed;
			pid2->Ref = initial_speed;
		}
		
		Left_Forward_Rotate(Anti_Clock_Wise);		/* 因硬件接法问题，此处为逆时针旋转 */
		Left_Backward_Rotate(Clock_Wise);
		Right_Forward_Rotate(Anti_Clock_Wise);		/* 因硬件接法问题，此处为逆时针旋转 */		
		Right_Backward_Rotate(Clock_Wise);
		
		v->m_status |= (1 << 6);
		v->m_status &= ~(4 << 3);
		v->m_status &= ~(1 << 0);
		v->turn_angle = 0;
	}
}

//! \brief     BackwardConfigure
//! \param[in] Backward
//! \param[out] None
/* ----------------------------------------------------------------------------------------
所谓后退，需四轮共速，理论上应配置相同的PWM占空比，后退时，可加速，可减速。Up_Down的值，在
使用后应立即置0，否则一直加速，将使电机速度不断上升，直至空载转速。设置电机反转，反转时，
若电机前一个状态是前进，则电机先减速至0，切换控制电平，再加速至一定速度
-----------------------------------------------------------------------------------------*/
void BackwardConfigure(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2)
{
	/* 电机反转控制, 0xE0--->0b1110 0000, 0x80--->0b1000 0000 */
	/* 只有最高位为1，且第5位为0时，可开启后退。正在后退的车子，再按后退也是后退 */
	if((v->m_status & 0xE0) == 0x80)
	{
		Left_Forward_Rotate(Clock_Wise);	
		Left_Backward_Rotate(Anti_Clock_Wise);		/* 因硬件接法问题，此处为逆时针旋转 */		
		Right_Forward_Rotate(Clock_Wise);				
		Right_Backward_Rotate(Anti_Clock_Wise);		/* 因硬件接法问题，此处为逆时针旋转 */
		
		pid1->Ref = initial_speed;
		pid2->Ref = initial_speed;		
		
		v->m_status |= (1 << 5);					/* 第5位置1，其它位不变 */
	}
	
	/* 若上一个状态是前进，建议先减速，切换控制方式后，再启动。给予电机换向的缓冲时间，避免因惯性损坏电机 */
	/* 0xE0--->0b1110 0000, 0xC0--->0b1100 0000 */
	else if(((v->m_status & 0xE0) == 0xC0) || ((v->m_status & 0xE0) == 0xA0))
	{	
		if(((v->m_status & 0xE0) == 0xC0) || (v->turn_angle != 0) || ((v->m_status & 0x81) == 0x81))
		{			
			pid1->Ref = initial_speed;
			pid2->Ref = initial_speed;
		}

		Left_Forward_Rotate(Clock_Wise);	
		Left_Backward_Rotate(Anti_Clock_Wise);		/* 因硬件接法问题，此处为逆时针旋转 */		
		Right_Forward_Rotate(Clock_Wise);				
		Right_Backward_Rotate(Anti_Clock_Wise);		/* 因硬件接法问题，此处为逆时针旋转 */
		
		v->m_status &= ~(11 << 3);
		v->m_status |= (1 << 5);
		v->m_status &= ~(1 << 0);
		v->turn_angle = 0;
	}
}

/*-----------------------------------------------------------------------------------------
转向，首先要做的第一件事，应该是确定电机旋转方向（顺时针/逆时针），车子有两个车头，前进和后
退影响着转向的方位，车轮必须要先保证同一侧的要走同一个方向。
左右转360度（原地打转）：左侧两车轮顺时针，右侧两车轮逆时针，速度相等
除此情况外，一般都采用一侧车轮加速，另一侧车轮减速，且四个车轮转向相同的方式运行，这意味着，
车轮将同为前进或后退，为此，转向的第一件事，需确定电机旋转方向，不能出现四个车轮背向而驰，
相互拉伸的情况。
-----------------------------------------------------------------------------------------*/
//! \brief     TurnSpeed_Configure
//! \param[in]  TurnSpeed
//! \param[out] None
void TurnSpeed_Configure(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2)
{
	/* turn_angle > 0为左转，turn_angle < 0为右转 */
	
	if((v->turn_angle >= 40) && (v->turn_angle <= 50))
	{
		pid1->Ref = slow_turn45_speed;
		pid2->Ref = fast_turn45_speed;
	}
	else if((v->turn_angle >= 85) && (v->turn_angle <= 95))
	{
		pid1->Ref = slow_turn90_speed;
		pid2->Ref = fast_turn90_speed;
	}
	else if((v->turn_angle >= -50) && (v->turn_angle <= -40))
	{
		pid1->Ref = fast_turn45_speed;
		pid2->Ref = slow_turn45_speed;
	}
	else if((v->turn_angle >= -95) && (v->turn_angle <= -85))
	{
		pid1->Ref = fast_turn90_speed;
		pid2->Ref = slow_turn90_speed;
	}
	
	if(v->turn_angle > 0)							/* 左转标志 */
	{
		v->m_status |= (1 << 4);
		v->m_status &= ~(1 << 3);
	}
	else if(v->turn_angle < 0)						/* 右转标志 */
	{
		v->m_status |= (1 << 3);
		v->m_status &= ~(1 << 4);		
	}
	else											/* 回正标志 */
	{
		v->m_status &= ~(1 << 3);
		v->m_status &= ~(1 << 4);	
	}
}

//! \brief     LeftTurnConfigure
//! \param[in] LeftTurn
//! \param[out] None
/* ----------------------------------------------------------------------------------------
所谓左转，若非原地打转，应使左二轮减速，右二轮加速，或右二轮速度不变，左二轮减速。左转时，可
加速，可减速，但左右速度增加量应保证转速比相等。Up_Down的值，在使用后应立即置0，否则一直加速，
将使电机速度不断上升，直至空载转速。左转能配置的前提，必须是已经配置好了行车方向（前/后）。
-----------------------------------------------------------------------------------------*/
void LeftTurnConfigure(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2, uint16_t angle)
{
	/* 0xE0--->0b1110 0000, 0xC0--->0b1100 0000, 0xA0--->0b1010 0000 */
	if(((v->m_status & 0xE0) == 0xC0) || ((v->m_status & 0xE0) == 0xA0))		/* 确定电机当前旋转状态,确认已处于前进或后退，且电机开启 */
	{
		//v->turn_angle += angle;				/* 建议再增加一个角度确定的，而非角度递增 */
		v->turn_angle = angle;
		if(v->turn_angle >= 180)
			v->turn_angle = 180;
		
		TurnSpeed_Configure(v, pid1, pid2);
		
		v->m_status &= ~(1 << 0);
	}
}

//! \brief     RightTurnConfigure
//! \param[in]  RightTurn
//! \param[out] None
/* ----------------------------------------------------------------------------------------
所谓右转，若非原地打转，应使右二轮减速，左二轮加速，或左二轮速度不变，右二轮减速。右转时，可
加速，可减速，但左右速度增加量应保证转速比相等。Up_Down的值，在使用后应立即置0，否则一直加速，
将使电机速度不断上升，直至空载转速。左转能配置的前提，必须是已经配置好了行车方向（前/后）。
-----------------------------------------------------------------------------------------*/
void RightTurnConfigure(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2, uint16_t angle)
{
	/* 0xE0--->0b1110 0000, 0xC0--->0b1100 0000, 0xA0--->0b1010 0000 */
	if(((v->m_status & 0xE0) == 0xC0) || ((v->m_status & 0xE0) == 0xA0))		/* 确定电机当前旋转状态,确认已处于前进或后退，且电机开启 */
	{
		v->turn_angle = 0 - (int16_t)angle;
		if(v->turn_angle <= -180)
			v->turn_angle = -180;
		
		TurnSpeed_Configure(v, pid1, pid2);
		
		v->m_status &= ~(1 << 0);
	}
}

//! \brief     Current_Speed_Calc
//! \param[in]  Current_Speed
//! \param[out] None
void Current_Speed_Calc(uint8_t *speed_array, float journey, uint8_t *lastdat)
{
	uint8_t integrater_cnt = 0;
	uint8_t int_velocity = 0;
	uint8_t float_velocity = 0;
	
	if(journey >= 10)
		integrater_cnt = 2;
	else
		integrater_cnt = 1;
	
	int_velocity = (uint8_t)journey;
	float_velocity = (journey - (int8_t)int_velocity) * 100;
	
	switch(integrater_cnt)
	{
		case 1:
			*speed_array = int_velocity + '0';		
			break;
		case 2:
			*speed_array = (int_velocity / 10) + '0';			
			*(speed_array + integrater_cnt - 1) = (int_velocity % 10) + '0';	
			break;
		default:break;
	}
	
	*(speed_array + integrater_cnt) = '.';	
	*(speed_array + integrater_cnt + 1) = (float_velocity / 10) + '0';
	*(speed_array + integrater_cnt + 2) = (float_velocity % 10) + '0';
	*(speed_array + integrater_cnt + 3) = 'c';
	*(speed_array + integrater_cnt + 4) = 'm';
	*(speed_array + integrater_cnt + 5) = '/';
	*(speed_array + integrater_cnt + 6) = 's';
	*(speed_array + integrater_cnt + 7) = '\0';
	*lastdat = integrater_cnt + 8;
}

// end of file
