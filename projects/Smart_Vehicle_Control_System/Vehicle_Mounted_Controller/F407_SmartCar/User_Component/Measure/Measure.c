/*--------------------------------------------------------------------------*/
/* the includes */
#include "Measure.h"
#include "Motor.h"

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */
Measure_Timedef Measure_Time;

/*--------------------------------------------------------------------------*/
/* the functions */

// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
void Measure_initial(void)
{
	// 使能定时器
	TIM_Cmd(Measure_Left_TIMx, ENABLE);	
	TIM_Cmd(Measure_Right_TIMx, ENABLE);
	TIM_Cmd(Measure_TIMx, ENABLE);	
}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
void Measure_pinConfigure(void)
{
	/*定义一个GPIO_InitTypeDef类型的结构体*/
	GPIO_InitTypeDef GPIO_InitStructure;
	
	/* 定时器通道引脚复用 */
	GPIO_PinAFConfig(Measure_TIMx_PORT, Measure_TIMx_PinSource, Measure_GPIO_AF_TIMx); 
	GPIO_PinAFConfig(Measure_Left_TIMx_PORT, Measure_Left_TIMx_PinSource, Measure_Left_GPIO_AF_TIMx); 
	GPIO_PinAFConfig(Measure_Right_TIMx_PORT, Measure_Right_TIMx_PinSource, Measure_Right_GPIO_AF_TIMx); 
	
	/* 定时器通道引脚配置 */															   		
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;    
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; 

	/* 定时器通道1引脚配置 */	
	GPIO_InitStructure.GPIO_Pin = Measure_TIMx_PIN;
	GPIO_Init(Measure_TIMx_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = Measure_Left_TIMx_PIN;
	GPIO_Init(Measure_Left_TIMx_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = Measure_Right_TIMx_PIN;
	GPIO_Init(Measure_Right_TIMx_PORT, &GPIO_InitStructure);
}

// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
void Measure_functionConfigure(void)
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;

	// 采样时钟分频
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	// 计数方式
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;	
	
	TIM_TimeBaseStructure.TIM_Period = Measure_TIMx_CHx_Period;       	
	// 通用控制定时器时钟源TIMxCLK = HCLK/2=84MHz 
	TIM_TimeBaseStructure.TIM_Prescaler = Measure_TIMx_CHx_Prescaler;	
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(Measure_TIMx, &TIM_TimeBaseStructure);
	
	TIM_TimeBaseStructure.TIM_Period = Measure_TIMx_ETR_Period;       	
	TIM_TimeBaseStructure.TIM_Prescaler = Measure_TIMx_ETR_Prescaler;	
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(Measure_Left_TIMx, &TIM_TimeBaseStructure);
	
	TIM_TimeBaseStructure.TIM_Period = Measure_TIMx_ETR_Period;       	
	TIM_TimeBaseStructure.TIM_Prescaler = Measure_TIMx_ETR_Prescaler;	
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(Measure_Right_TIMx, &TIM_TimeBaseStructure);
	
	Measure_TIMx->CNT = 0;
	
	TIM_TIxExternalClockConfig(Measure_Left_TIMx, TIM_TIxExternalCLK1Source_TI2, TIM_ICPolarity_Falling, 7);
	TIM_ETRClockMode2Config(Measure_Left_TIMx, TIM_ExtTRGPSC_OFF, TIM_ExtTRGPolarity_Inverted, 7);
	Measure_Left_TIMx->CNT = 0;
	
	TIM_TIxExternalClockConfig(Measure_Right_TIMx, TIM_TIxExternalCLK1Source_TI2, TIM_ICPolarity_Falling, 7);
	TIM_ETRClockMode2Config(Measure_Right_TIMx, TIM_ExtTRGPSC_OFF, TIM_ExtTRGPolarity_Inverted, 7);
	Measure_Right_TIMx->CNT = 0;
}

// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
void Measure_eventConfigure(void)
{
    NVIC_InitTypeDef NVIC_InitStructure; 
	
    // 设置中断组为2
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);		
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;	
	// 设置抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;	

	// 设置中断来源
    NVIC_InitStructure.NVIC_IRQChannel = Measure_Left_TIMx_IRQn; 
	// 设置子优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;	
    NVIC_Init(&NVIC_InitStructure);	
	
	// 设置中断来源
    NVIC_InitStructure.NVIC_IRQChannel = Measure_Right_TIMx_IRQn; 
	// 设置子优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 4;	
    NVIC_Init(&NVIC_InitStructure);	
	
	// 设置中断来源
    NVIC_InitStructure.NVIC_IRQChannel = Measure_TIMx_IRQn; 
	// 设置子优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 5;	
	NVIC_Init(&NVIC_InitStructure);	
	
	TIM_ClearITPendingBit(Measure_TIMx, TIM_IT_Update); 	  //清除中断标志位
	TIM_ITConfig(Measure_TIMx, TIM_IT_Update, ENABLE);

	TIM_ClearITPendingBit(Measure_Left_TIMx, TIM_IT_Update);  //清除中断标志位
	TIM_ITConfig(Measure_Left_TIMx, TIM_IT_Update, ENABLE);
	
	TIM_ClearITPendingBit(Measure_Right_TIMx, TIM_IT_Update); //清除中断标志位
	TIM_ITConfig(Measure_Right_TIMx, TIM_IT_Update, ENABLE);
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

//! \brief     get_motorspeed_Measure
//! \param[in] example
//! \param[out] None
void get_motorspeed_Measure(uint16_t timevalue, float *radsecond)
{
	*radsecond = Pulse_Conver_Value / timevalue;
}

//! \brief     get_velocity_Measure
//! \param[in] example
//! \param[out] None
void get_velocity_Measure(uint16_t timevalue, float *velocity)
{
	*velocity = Circle_Conver_Value / timevalue;
}

// end of file
