/*--------------------------------------------------------------------------*/
/* the includes */
#include "Extern_Key.h"

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */

/*--------------------------------------------------------------------------*/
/* the functions */

// (1) module Initial
//! \brief     Extern_Key_initial
//! \param[in] None
//! \param[out] None
void Extern_Key_initial(void)
{

}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     Extern_Key_pinConfigure
//! \param[in] None
//! \param[out] None
void Extern_Key_pinConfigure(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	
	/*set io mode */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	/*speed */
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	/*!< KEY1 initial */
	/*set gpio pin */
	GPIO_InitStructure.GPIO_Pin = Extern_KEY1_PIN;	
	/*initial */
	GPIO_Init(Extern_KEY1_PORT, &GPIO_InitStructure);
	
	/*!< KEY2 initial */
	/*set gpio pin */
	GPIO_InitStructure.GPIO_Pin = Extern_KEY2_PIN;	
	/*initial */
	GPIO_Init(Extern_KEY2_PORT, &GPIO_InitStructure);
	
	/*!< KEY3 initial */
	/*set gpio pin */
	GPIO_InitStructure.GPIO_Pin = Extern_KEY3_PIN;	
	/*initial */
	GPIO_Init(Extern_KEY3_PORT, &GPIO_InitStructure);
	
	/*!< KEY4 initial */
	/*set gpio pin */
	GPIO_InitStructure.GPIO_Pin = Extern_KEY4_PIN;	
	/*initial */
	GPIO_Init(Extern_KEY4_PORT, &GPIO_InitStructure);
}

// (2.2) module function configure
//! \brief     Extern_Key_functionConfigure
//! \param[in] None
//! \param[out] None
void Extern_Key_functionConfigure(void)
{
	EXTI_InitTypeDef EXTI_InitStructure;

	/* EXTI为中断模式 */
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	/* 上升沿中断 */
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	/* 使能中断 */	
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	
	/* 选择EXTI1的信号源 */
	GPIO_EXTILineConfig(Extern_KEY1_EXTI_PORTSOURCE, Extern_KEY1_EXTI_PINSOURCE); 
	EXTI_InitStructure.EXTI_Line = Extern_KEY1_EXTI_LINE;
	EXTI_Init(&EXTI_InitStructure);	
	
	/* 选择EXTI2的信号源 */
	GPIO_EXTILineConfig(Extern_KEY2_EXTI_PORTSOURCE, Extern_KEY2_EXTI_PINSOURCE); 
	EXTI_InitStructure.EXTI_Line = Extern_KEY2_EXTI_LINE;
	EXTI_Init(&EXTI_InitStructure);	
	
	/* 选择EXTI3的信号源 */
	GPIO_EXTILineConfig(Extern_KEY3_EXTI_PORTSOURCE, Extern_KEY3_EXTI_PINSOURCE); 
	EXTI_InitStructure.EXTI_Line = Extern_KEY3_EXTI_LINE;
	EXTI_Init(&EXTI_InitStructure);	
	
	/* 选择EXTI4的信号源 */
	GPIO_EXTILineConfig(Extern_KEY4_EXTI_PORTSOURCE, Extern_KEY4_EXTI_PINSOURCE); 
	EXTI_InitStructure.EXTI_Line = Extern_KEY4_EXTI_LINE;
	EXTI_Init(&EXTI_InitStructure);	
}

// (2.3) module Event configure
//! \brief     Extern_Key_eventConfigure
//! \param[in] None
//! \param[out] None
void Extern_Key_eventConfigure(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;

	/* 配置NVIC为优先级组2 */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	/* 配置抢占优先级 */
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	/* 使能中断通道 */
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

	/* 配置中断源：按键1 */
	NVIC_InitStructure.NVIC_IRQChannel = Extern_KEY_EXTI_IRQ;
	/* 配置子优先级 */
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure);
}

// **************************************************************************
// the API functions
//! \brief     None
//! \param[in] None
//! \param[out] None
/*
void example(void)
{
}
*/

// end of file

 
