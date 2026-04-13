// **************************************************************************
// the includes
#include "System.h"

/*--------------------------------------------------------------------------------------------------------------------------------------------
--------------------------------------------------------芯片引脚分配一览（STM32F407VET）------------------------------------------------------													
引脚  | 功能			是否使用	备注	  | 引脚  | 功能			是否使用	备注	  | 引脚  | 功能			是否使用	备注
----------------------------------------------------------------------------------------------------------------------------------------------
PA0	  | TIM8_ETR				√	K_UP按键  | PC0	  | DS18B20				√		温度采集  | PE0	  | 
PA1	  | TIM5_CH2					    	  | PC1	  | 							L298N	  | PE1	  | TRIG1						超声波输出							
PA2	  | TIM5_CH3							  | PC2	  | 							L298N	  | PE2	  | TRIG2						超声波输出							
PA3	  | TIM5_CH2							  | PC3	  | 							L298N	  | PE3	  | KEY1				√		板载按键
PA4	  | 									  | PC4	  | 							L298N	  | PE4	  | KEY0				√		板载按键
PA5	  | TIM2_CH1/PWM(32位)	√		电机1	  | PC5	  | T_PEN						触摸屏	  | PE5	  | 							红外避障
PA6	  | LED1				√		板载LED	  | PC6	  | USART6_TX(DMA)		√		GPS		  | PE6	  | 							红外避障
PA7	  | LED2				√		板载LED	  | PC7	  | USART6_RX(DMA)		√		GPS		  | PE7	  | FSMC_D4				√		LCD
PA8	  | 									  | PC8	  | 							L298N	  | PE8	  | FSMC_D5				√		LCD
PA9	  | USART1_TX(DMA)		√		ZigBee	  | PC9	  | 							L298N	  | PE9	  | FSMC_D6				√		LCD
PA10  | USART1_RX(DMA)		√		ZigBee	  | PC10  | 							L298N  	  | PE10  | FSMC_D7				√		LCD
PA11  | USB_DM				√		电源接口  | PC11  | 							L298N     | PE11  | FSMC_D8				√		LCD
PA12  | USB_DP				√		电源接口  | PC12  | 									  | PE12  | FSMC_D9				√		LCD
PA13  | SWDIO（调试）		√		调试接口  | PC13  | 									  | PE13  | FSMC_D10			√		LCD
PA14  | SWCLK（调试）		√		调试接口  | PC14  | OSC_IN				√		晶振	  | PE14  | FSMC_D11			√		LCD
PA15  | 									  | PC15  | OSC_OUT				√		晶振	  | PE15  | FSMC_D12			√		LCD
----------------------------------------------------------------------------------------------------------------------------------------------		
引脚  | 功能			是否使用	备注	  | 引脚  | 功能			是否使用	备注	  | 引脚  | 功能			是否使用	备注
----------------------------------------------------------------------------------------------------------------------------------------------
PB0	  | ADC1_8								  | PD0	  | FSMC_D2				√		LCD					
PB1	  | FSMC_BLK			√		LCD背光	  | PD1	  | FSMC_D3				√		LCD					
PB2	  | 									  | PD2	  | TIM3_ETR			
PB3	  | TIM2_CH2/PWM(32位)	√		电机2	  | PD3	  | 						
PB4	  | 									  | PD4	  | FSMC_RD				√		LCD					
PB5	  | 							热释电	  | PD5	  | FSMC_WR				√		LCD					
PB6	  | TIM4_CH1/CAP(16位)	√		超声波输入| PD6	  | 						
PB7	  | TIM4_CH2/CAP(16位)			超声波输入| PD7	  | FSMC_CS				√		LCD					
PB8	  | TIM4_CH3/PWM(16位)					  | PD8	  | FSMC_D13			√		LCD					
PB9	  | TIM4_CH4/CCP(16位)					  | PD9	  | FSMC_D14			√		LCD					
PB10  | TIM2_CH3/PWM(32位)	√		电机3	  | PD10  | FSMC_D15			√		LCD					
PB11  | TIM2_CH4/PWM(32位)	√		电机4	  | PD11  | 							
PB12  | T_CS						触摸屏	  | PD12  | 							
PB13  | T_SCK						触摸屏	  | PD13  | FSMC_DC				√		LCD					
PB14  | T_MISO						触摸屏	  | PD14  | FSMC_D0				√		LCD					
PB15  | T_MOSI						触摸屏	  | PD15  | FSMC_D1				√		LCD					
--------------------------------------------------------------------------------------------------------------------------------------------*/

// **************************************************************************
// the defines


// **************************************************************************
// the globals


// **************************************************************************
// the functions

//! \brief     User_System module initial
//! \param[in] None
//! \param[out] None
void User_System_initial(void)
{

}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     User_System Pin configure
//! \param[in] None
//! \param[out] None
void User_System_pinConfigure(void)
{

}

// (2.2) module function configure
//! \brief     User_System function configure
//! \param[in] None
//! \param[out] None
void User_System_functionConfigure(void)
{
#if !RTOS_MultiThreading_Enable
	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
#endif
	
	/*!>GPIOA CLOCK Enable */
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	/*!>GPIOB CLOCK Enable */
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
	/*!>GPIOC CLOCK Enable */
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
	/*!>GPIOD CLOCK Enable */
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
	/*!>GPIOE CLOCK Enable */
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
	/*!>GPIOF CLOCK Enable */
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
	
	/*!>开启TIMx_CLK,x[2,3,4,5,12,13,14] */
	/*!>TIM2 CLOCK Enable */
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);  
	/*!>TIM3 CLOCK Enable */
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); 
	/*!>TIM4 CLOCK Enable */
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);  
	/*!>TIM5 CLOCK Enable */
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5, ENABLE);  	
	/*!>TIM8 CLOCK Enable */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM8, ENABLE);  
	
	/*!>USART1 CLOCK Enable */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	/*!>USART6 CLOCK Enable */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART6, ENABLE);
	
	/*!>FSMC CLOCK Enable */
	RCC_AHB3PeriphClockCmd(RCC_AHB3Periph_FSMC, ENABLE);
	/*!>DMA2 CLOCK Enable  */
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);
}

// (2.3) module Event configure
//! \brief     User_System Event configure
//! \param[in] None
//! \param[out] None
void User_System_eventConfigure(void)
{

}
                      
// **************************************************************************
// the API functions
//! \brief     Delay
//! \param[in] None
//! \param[out] None
void Delay(uint32_t nCount)
{
	for(; nCount != 0; nCount--);
}

//! \brief     delay_us
//! \param[in] None
//! \param[out] None
void delay_us(uint32_t nCount)
{
	static uint32_t counter;
	counter = 11 * nCount;
	for(; counter != 0; counter--);
}

/* 最大可计390451ms = 390s = 6.5min */
//! \brief     delay_ms
//! \param[in] None
//! \param[out] None
void delay_ms(uint32_t nCount)
{
	static uint32_t counter;
	counter = 11000 * nCount;
	for(; counter != 0; counter--);
}

//! \brief     parameter_setnumber
//! \param[in] led
//! \param[out] None
uint16_t parameter_setnumber(uint8_t parameter_type)
{
	if(parameter_type == True)
		return 0;
	else if(parameter_type == False)
		return 1;
	
	return 0;
}

//! \brief     getintegraterlen
//! \param[in] led
//! \param[out] None
uint16_t getintegraterlen(uint16_t num)
{
	uint16_t count;
	uint8_t len = 0;
	count = num;
	while(count != 0)
	{
		count = count / 10;
		len ++;
	}
	
	return len;
}

//! \brief     arraydata_Move
//! \param[in] arraydata_Move
//! \param[out] None
void arraydata_Move(uint8_t *to_str, const uint8_t *str, uint16_t size)
{
	uint16_t str_i = 0;
	
	if(!size)
	{
		do
		{
			*(to_str + str_i) = *(str + str_i);
			str_i ++;
		}while(*(str + str_i - 1) != '\0');
	}
	else
	{
		for(str_i = 0; str_i < size; str_i ++)
		{
			*(to_str + str_i) = *(str + str_i);
		}
	}
}

//! \brief     arraydata_Assign
//! \param[in] arraydata_Assign
//! \param[out] None
void arraydata_Assign(uint8_t *to_str, uint8_t value, uint16_t size)
{
	uint16_t str_i = 0;
	
	for(str_i = 0; str_i < size; str_i ++)
	{
		*(to_str + str_i) = value;
	}
}

// end of file
