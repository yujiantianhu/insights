#ifndef __SYSTEM_H
#define __SYSTEM_H	

// **************************************************************************
// the includes
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
// driver
#include "stm32f10x.h"

#ifdef __cplusplus
extern "C" {
#endif

/*------------------------------------------------------------------------------------------------------------------------------------------------------
------------------------------------------------------------芯片引脚分配一览（STM32F103RCT）------------------------------------------------------------								
引脚  | 功能			是否使用	备注		  | 引脚  | 功能			是否使用	备注	  | 引脚  | 功能			是否使用	备注	
--------------------------------------------------------------------------------------------------------------------------------------------------------
PA0	  | WK_UP				√		板载按键	  | PB0	  | 									  | PC0	  | T_SCLK				√		触摸屏
PA1	  | ADC1									  | PB1	  | 									  | PC1	  | T_INT				√		触摸屏
PA2	  | 										  | PB2	  | BOOT1						悬空	  | PC2	  | T_MISO				√		触摸屏
PA3	  | 										  | PB3	  | LED_0						黄色灯	  | PC3	  | T_MOSI				√		触摸屏
PA4	  | 										  | PB4	  | LED_1						绿色灯	  | PC4	  | 	
PA5	  | SPI_CLK(DMA)		√		LCD			  | PB5	  | 									  | PC5	  | KEY0				√		板载按键
PA6	  | SPI_MISO(DMA)		√		LCD			  | PB6	  | 									  | PC6	  | KEY_0						外部按键
PA7	  | SPI_MOSI(DMA)		√		LCD			  | PB7	  | LCD_DC				√		LCD		  | PC7	  | KEY_1						外部按键
PA8	  | LED0				√		板载LED		  | PB8	  | LCD_CS				√		LCD		  | PC8	  | LCD_SCK						模拟SPI
PA9	  | USART1_TX			√		串口调试	  | PB9	  | LCHCLK								  | PC9	  | LCD_SDI						模拟SPI
PA10  | USART1_RX			√		串口调试	  | PB10  | USART2_TX(DMA)		√		ZigBee	  | PC10  | LCD_RST				√		LCD
PA11  | USBDM				√		电源负极	  | PB11  | USART2_RX(DMA)		√		ZigBee	  | PC11  | KEY_3						外部按键
PA12  | USBDP				√		电源正极	  | PB12  | LCD_LED				√		LCD		  | PC12  | KEY_4						外部按键						
PA13  | SWDIO				√		SWD调试		  | PB13  |										  | PC13  | T_CS				√		触摸屏
PA14  | SWCLK				√		SWD调试		  | PB14  | 									  | PC14  | OSC_IN1				√		晶振
PA15  | KEY1				√		板载按键	  | PB15  | 									  | PC15  | OSC_OUT1			√		晶振
--------------------------------------------------------------------------------------------------------------------------------------------------------
													
注：还有PD0、PD1和PD2三个端口，PD0和PD1默认接晶振，PD2接板载LED1。另外，LCD使用的是SPI1,而SD卡采用SPI2									
------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------- hardware description of the example module   -------------*/
// For example
// The module derived from GPIO
//#define   EXAMPLE_obj   myGpio          //here myGpio is defined in
#define		RTOS_MultiThreading_Enable		1

//#define   EXAMPLE_PIN   GPIO_Number_??  //pin
//
// the function prototypes
//
// (1) module Initial
//! \brief     User_System module initial
//! \param[in] None
//! \param[out] None
extern void User_System_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     User_System Pin configure
//! \param[in] None
//! \param[out] None
extern void User_System_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     User_System function configure
//! \param[in] None
//! \param[out] None
extern void User_System_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     User_System Event configure
//! \param[in] None
//! \param[out] None
extern void User_System_eventConfigure(void);
//
/*******************************************/

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
/*-------end of API description -------------*/
extern void Delay(uint32_t nCount);
extern void delay_us(uint32_t nCount);
extern void delay_ms(uint32_t nCount);
extern uint16_t arraydata_Move(uint8_t *to_str, const uint8_t *str, uint16_t size);
extern void arraydata_Assign(uint8_t *to_str, uint8_t value, uint16_t size);

void rt_hw_board_init(void);
void SysTick_Handler(void);
/*------- Globals of the example module   -------------*/
// the globals

//! \brief Defines the Variable
//extern uint16_t  Example;

/*------- end of globals  -------------*/


/*------- Defines of the example module   -------------*/
// the defines
#define BITBAND(addr, bitnum)	 ((addr & 0xF0000000) + 0x2000000 + ((addr & 0xFFFFF) << 5) + (bitnum << 2)) 
#define MEM_ADDR(addr) 			 *((volatile unsigned long  *)(addr)) 
#define BIT_ADDR(addr, bitnum)   MEM_ADDR(BITBAND(addr, bitnum)) 
//IO口地址映射
#define GPIOA_ODR_Addr    (GPIOA_BASE+12) //0x4001080C 
#define GPIOB_ODR_Addr    (GPIOB_BASE+12) //0x40010C0C 
#define GPIOC_ODR_Addr    (GPIOC_BASE+12) //0x4001100C 
#define GPIOD_ODR_Addr    (GPIOD_BASE+12) //0x4001140C 

#define GPIOA_IDR_Addr    (GPIOA_BASE+8) //0x40010808 
#define GPIOB_IDR_Addr    (GPIOB_BASE+8) //0x40010C08 
#define GPIOC_IDR_Addr    (GPIOC_BASE+8) //0x40011008 
#define GPIOD_IDR_Addr    (GPIOD_BASE+8) //0x40011408 
 
//IO口操作,只对单一的IO口!
//确保n的值小于16!
#define PAout(n)   BIT_ADDR(GPIOA_ODR_Addr,n)  //输出 
#define PAin(n)    BIT_ADDR(GPIOA_IDR_Addr,n)  //输入 

#define PBout(n)   BIT_ADDR(GPIOB_ODR_Addr,n)  //输出 
#define PBin(n)    BIT_ADDR(GPIOB_IDR_Addr,n)  //输入 

#define PCout(n)   BIT_ADDR(GPIOC_ODR_Addr,n)  //输出 
#define PCin(n)    BIT_ADDR(GPIOC_IDR_Addr,n)  //输入 

#define PDout(n)   BIT_ADDR(GPIOD_ODR_Addr,n)  //输出 
#define PDin(n)    BIT_ADDR(GPIOD_IDR_Addr,n)  //输入 
//! \brief Defines the constant
//#define EXAMPLE_DEF
#define True		1
#define False		0

/*------- end of defines  -------------*/


#ifdef __cplusplus
}
#endif // extern "C"


#endif  // end of _USER_SYSTEM_H_ definition
