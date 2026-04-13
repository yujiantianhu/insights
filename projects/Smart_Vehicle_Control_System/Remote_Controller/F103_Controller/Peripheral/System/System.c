// **************************************************************************
// the includes
#include "System.h"

/*------------------------------------------------------------------------------------------------------------------------------------------------------
------------------------------------------------------------芯片引脚分配一览（STM32F103RCT）------------------------------------------------------------									
引脚  | 功能			是否使用	备注		  | 引脚  | 功能			是否使用	备注	  | 引脚  | 功能			是否使用	备注	
--------------------------------------------------------------------------------------------------------------------------------------------------------
PA0	  | WK_UP				√		板载按键	  | PB0	  | TIM3_CH3/PWM				蜂鸣器	  | PC0	  | T_SCLK				√		触摸屏
PA1	  | ADC1									  | PB1	  | DATSDI						数码管	  | PC1	  | T_INT				√		触摸屏
PA2	  | USART2_TX(DMA)		√		ZigBee		  | PB2	  | BOOT1						悬空	  | PC2	  | T_MISO				√		触摸屏
PA3	  | USART2_RX(DMA)		√		ZigBee		  | PB3	  | LED_0						黄色灯	  | PC3	  | T_MOSI				√		触摸屏
PA4	  | 										  | PB4	  | LED_1						绿色灯	  | PC4	  | 	
PA5	  | SPI_CLK(DMA)		√		LCD			  | PB5	  | LED_2						红色灯	  | PC5	  | KEY0				√		板载按键
PA6	  | SPI_MISO(DMA)		√		LCD			  | PB6	  | LED_3						白色灯	  | PC6	  | KEY_0						外部按键
PA7	  | SPI_MOSI(DMA)		√		LCD			  | PB7	  | LCD_DC				√		LCD		  | PC7	  | KEY_1						外部按键
PA8	  | LED0				√		板载LED		  | PB8	  | LCD_CS				√		LCD		  | PC8	  | LCD_SCK						模拟SPI
PA9	  | USART1_TX			√		串口调试	  | PB9	  | LCHCLK						数码管	  | PC9	  | LCD_SDI						模拟SPI
PA10  | USART1_RX			√		串口调试	  | PB10  | SFTCLK						数码管	  | PC10  | LCD_RST				√		LCD
PA11  | USBDM				√		电源负极	  | PB11  | LCD_LED				√		LCD		  | PC11  | KEY_2						外部按键
PA12  | USBDP				√		电源正极	  | PB12  | SD_CS						SD卡	  | PC12  | KEY_3						外部按键
PA13  | SWDIO				√		SWD调试		  | PB13  | SD_SPI_SCK(DMA)				SD卡	  | PC13  | T_CS				√		触摸屏
PA14  | SWCLK				√		SWD调试		  | PB14  | SD_SPI_MISO(DMA)			SD卡	  | PC14  | OSC_IN1				√		晶振
PA15  | KEY1				√		板载按键	  | PB15  | SD_SPI_MOSI(DMA)			SD卡	  | PC15  | OSC_OUT1			√		晶振
--------------------------------------------------------------------------------------------------------------------------------------------------------	

注：还有PD0、PD1和PD2三个端口，PD0和PD1默认接晶振，PD2接板载LED1。另外，LCD使用的是SPI1,而SD卡采用SPI2									
------------------------------------------------------------------------------------------------------------------------------------------------------*/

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
	/*!>初始化RCC,设置系统主频为72MHZ */
	SystemInit();
	/*!>关闭jtag，使能SWD，可以用SWD模式调试 */
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	
	/*!>GPIOA CLOCK Enable */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	/*!>GPIOB CLOCK Enable */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	/*!>GPIOC CLOCK Enable */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	/*!>GPIOD CLOCK Enable */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
	
	/*!>AFIO CLOCK Enable */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	/*!>DMA1 CLOCK Enable */
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
	/*!>SPI1 CLOCK Enable */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);	
//	/*!>SPI2 CLOCK Enable */
//	RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);	
	/*!>USART1 CLOCK Enable */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	/*!>USART2 CLOCK Enable */
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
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
	counter = 3 * nCount;
	for(; counter != 0; counter--);
}

//! \brief     delay_ms
//! \param[in] None
//! \param[out] None
void delay_ms(uint32_t nCount)
{
	static uint32_t counter;
	counter = 1200 * nCount;
	for(; counter != 0; counter--);
}

//! \brief     arraydata_Move
//! \param[in] arraydata_Move
//! \param[out] None
uint16_t arraydata_Move(uint8_t *to_str, const uint8_t *str, uint16_t size)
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
	
	return str_i;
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

