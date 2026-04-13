/*--------------------------------------------------------------------------*/
/* the includes */
#include "Avoid_Obs.h"
#include "Motor.h"

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */

/*--------------------------------------------------------------------------*/
/* the functions */

// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
void Avoid_Obs_initial(void)
{
	Forward_WAVE_CLR;
	Backward_WAVE_CLR;	
	// 使能定时器
	TIM_Cmd(WAVE_CapEdge_TIMx, ENABLE);	
}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
void Avoid_Obs_pinConfigure(void)
{
	/*定义一个GPIO_InitTypeDef类型的结构体*/
	GPIO_InitTypeDef GPIO_InitStructure;
	
	/* 定时器通道引脚复用 */
	GPIO_PinAFConfig(Forward_WAVE_TIMx_PORT, Forward_WAVE_TIMx_PinSource, WAVE_GPIO_AF_TIMx); 
	GPIO_PinAFConfig(Backward_WAVE_TIMx_PORT, Backward_WAVE_TIMx_PinSource, WAVE_GPIO_AF_TIMx); 
  
	/* 定时器通道引脚配置 */															   		
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;    
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; 

	/* 定时器通道1引脚配置 */			
	GPIO_InitStructure.GPIO_Pin = Forward_WAVE_TIMx_PIN;
	GPIO_Init(Forward_WAVE_TIMx_PORT, &GPIO_InitStructure);
	/* 定时器通道2引脚配置 */		
	GPIO_InitStructure.GPIO_Pin = Backward_WAVE_TIMx_PIN;
	GPIO_Init(Backward_WAVE_TIMx_PORT, &GPIO_InitStructure);
	
/*---------------------------------------------------------------------------------------*/
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;  
	
	GPIO_InitStructure.GPIO_Pin = Forward_WAVE_Out_PIN;
	GPIO_Init(Forward_WAVE_Out_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = Backward_WAVE_Out_PIN;
	GPIO_Init(Backward_WAVE_Out_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = Trumpet_GPIO_PIN;
	GPIO_Init(Trumpet_GPIO_PORT, &GPIO_InitStructure);
	
/*---------------------------------------------------------------------------------------*/	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;  
	
	GPIO_InitStructure.GPIO_Pin = Left_InfraRed_PIN;
	GPIO_Init(Left_InfraRed_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = Right_InfraRed_PIN;
	GPIO_Init(Right_InfraRed_PORT, &GPIO_InitStructure);	
	
/*--------------------------------------------------------------------------------------*/
	/*pupd */
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;
	
	/*set gpio pin */
	GPIO_InitStructure.GPIO_Pin = PYRO_GPIO_PIN;	
	/*initial */
	GPIO_Init(PYRO_GPIO_PORT, &GPIO_InitStructure);
}

// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
void Avoid_Obs_functionConfigure(void)
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_ICInitTypeDef  TIM_ICInitStructure;

	// 采样时钟分频
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	// 计数方式
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;	
	
	/* 累计 TIM_Period个后产生一个更新或者中断*/		
	//当定时器从0计数到8399，即为8400次，为一个定时周期
	TIM_TimeBaseStructure.TIM_Period = WAVE_TIMx_CHx_Period;       	
	// 通用控制定时器时钟源TIMxCLK = HCLK/2=84MHz 
	// 设定定时器频率为=TIMxCLK/(TIM_Prescaler+1)=100KHz
	TIM_TimeBaseStructure.TIM_Prescaler = WAVE_TIMx_CHx_Prescaler;	
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	// 初始化定时器TIMx, x[2,3,4,5,12,13,14] 
	TIM_TimeBaseInit(WAVE_CapEdge_TIMx, &TIM_TimeBaseStructure);
	
	/*CAP模式配置*/
	//映射到TI1上
	TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI; 
//	TIM_OCInitStructure.TIM_Pulse = 2800-1;	
	//配置输入分频,不分频 
	TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;	 		
	//IC1F=0000 配置输入滤波器 不滤波
	TIM_ICInitStructure.TIM_ICFilter = 0x00;
	/* IC捕获：双边沿触发 TIxFP1 */    
	TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_BothEdge;	
	
	/* CAP1 Mode configuration: Channel1 */
	//配置CC1S=01 	选择输入端 IC1映射到TI1上
	TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;	
	TIM_ICInit(WAVE_CapEdge_TIMx, &TIM_ICInitStructure);
	
	/* CAP2 Mode configuration: Channel2 */
	//配置CC2 	选择输入端 IC2映射到TI2上
	TIM_ICInitStructure.TIM_Channel = TIM_Channel_2;
	TIM_ICInit(WAVE_CapEdge_TIMx, &TIM_ICInitStructure);	

	TIM_ITConfig(WAVE_CapEdge_TIMx, TIM_IT_Update | TIM_IT_CC1, ENABLE);				//允许更新中断 ,允许CC1IE捕获中断	
	TIM_ITConfig(WAVE_CapEdge_TIMx, TIM_IT_Update | TIM_IT_CC2, ENABLE);				//允许更新中断 ,允许CC2IE捕获中断	
}

// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
void Avoid_Obs_eventConfigure(void)
{
    NVIC_InitTypeDef NVIC_InitStructure; 
	
    // 设置中断组为0
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);		
		// 设置中断来源
    NVIC_InitStructure.NVIC_IRQChannel = WAVE_TIMx_IRQn; 	
		// 设置抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;	 
	  // 设置子优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;	
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);	
//	
//	  /* 清除定时器捕获/比较1中断 */
	TIM_ClearITPendingBit(WAVE_CapEdge_TIMx, TIM_IT_CC1);
	TIM_ClearITPendingBit(WAVE_CapEdge_TIMx, TIM_IT_CC2);
}

// **************************************************************************
// the API functions
//! \brief     example
//! \param[in] example
//! \param[out] None
/*
void example(void)
{
}
*/ 

//! \brief     ForWard_Wave_Enable_Bits
//! \param[in] None
//! \param[out] None
void ForWard_Wave_Enable_Bits(void)
{
	Forward_WAVE_SET;			
	delay_us(40);
	Forward_WAVE_CLR;
	delay_us(2);
//	WAVE_CapEdge_TIMx->CNT = 0;
}

//! \brief     BackWard_Wave_Enable_Bits
//! \param[in] None
//! \param[out] None
void BackWard_Wave_Enable_Bits(void)
{
	Backward_WAVE_SET;			
	delay_us(40);
	Backward_WAVE_CLR;
	delay_us(2);
//	WAVE_CapEdge_TIMx->CNT = 0;
}

//! \brief     Get_WaveDistance
//! \param[in] None
//! \param[out] None
uint8_t Get_WaveDistance(uint16_t temp, uint16_t *cap_temp)
{
	*cap_temp = temp / Anti_Transpeed;
//	if((*cap_temp <= Warn_Distance) && (*cap_temp >= Error_Distance))
//		return 1;
//	else if((*cap_temp < Error_Distance) && (*cap_temp > 0))
//		return 2;
	return 0;
}

//! \brief     Check_WaveDistance
//! \param[in] None
//! \param[out] None
uint8_t Check_WaveDistance(uint16_t temp1, uint16_t temp2, uint16_t *cap_temp)
{
	*cap_temp = (temp1 + temp2) >> 1;
	if(abs((int16_t)temp1 - (int16_t)temp2) <= 5)
	{
		if((*cap_temp <= Warn_Distance) && (*cap_temp > 0))
			return 1;
	}
	
	return 0;
}

// end of file
