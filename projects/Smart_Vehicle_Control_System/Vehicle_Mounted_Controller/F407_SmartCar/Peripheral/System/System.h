#ifndef _SYSTEM_H_
#define _SYSTEM_H_

// **************************************************************************
// the includes
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// driver
#include "stm32f4xx.h"

#ifdef __cplusplus
extern "C" {
#endif

/*--------------------------------------------------------------------------------------------------------------------------------------------
--------------------------------------------------------芯片引脚分配一览（STM32F407VET）------------------------------------------------------													
引脚  | 功能			是否使用	备注	  | 引脚  | 功能			是否使用	备注	  | 引脚  | 功能			是否使用	备注
----------------------------------------------------------------------------------------------------------------------------------------------
PA0	  | WK_UP				√		板载按键  | PC0	  | DS18B20				√		温度采集  | PE0	  | 	
PA1	  | 									  | PC1	  | 									  | PE1	  | 	
PA2	  | 									  | PC2	  | 									  | PE2	  | 	
PA3	  | 									  | PC3	  | 									  | PE3	  | KEY1				√		板载按键
PA4	  | 									  | PC4	  | 									  | PE4	  | KEY0				√		板载按键
PA5	  | TIM2_CH1/PWM(32位)	√		电机1	  | PC5	  | T_PEN						触摸屏	  | PE5	  | 	
PA6	  | LED1				√		板载LED	  | PC6	  | USART6_TX(DMA)		√		GPS		  | PE6	  | 	
PA7	  | LED2				√		板载LED	  | PC7	  | USART6_RX(DMA)		√		GPS		  | PE7	  | FSMC_D4				√		LCD
PA8	  | 									  | PC8	  | SDIO_D0				√		SD卡	  | PE8	  | FSMC_D5				√		LCD
PA9	  | USART1_TX(DMA)		√		ZigBee	  | PC9	  | SDIO_D1				√		SD卡	  | PE9	  | FSMC_D6				√		LCD
PA10  | USART1_RX(DMA)		√		ZigBee	  | PC10  | SDIO_D2				√		SD卡	  | PE10  | FSMC_D7				√		LCD
PA11  | USB_DM				√		电源接口  | PC11  | SDIO_D3				√		SD卡	  | PE11  | FSMC_D8				√		LCD
PA12  | USB_DP				√		电源接口  | PC12  | SDIO_SCK			√		SD卡	  | PE12  | FSMC_D9				√		LCD
PA13  | SWDIO（调试）		√		调试接口  | PC13  | 									  | PE13  | FSMC_D10			√		LCD
PA14  | SWCLK（调试）		√		调试接口  | PC14  | OSC_IN				√		晶振	  | PE14  | FSMC_D11			√		LCD
PA15  | 									  | PC15  | OSC_OUT				√		晶振	  | PE15  | FSMC_D12			√		LCD
----------------------------------------------------------------------------------------------------------------------------------------------		
引脚  | 功能			是否使用	备注	  | 引脚  | 功能			是否使用	备注	  | 引脚  | 功能			是否使用	备注
----------------------------------------------------------------------------------------------------------------------------------------------
PB0	  | ADC1_8								  | PD0	  | FSMC_D2				√		LCD					
PB1	  | FSMC_BLK			√		LCD背光	  | PD1	  | FSMC_D3				√		LCD					
PB2	  | 									  | PD2	  | SDIO_CMD			√		SD卡					
PB3	  | TIM2_CH2/PWM(32位)	√		电机2	  | PD3	  | 						
PB4	  | 									  | PD4	  | FSMC_RD				√		LCD					
PB5	  | 									  | PD5	  | FSMC_WR				√		LCD					
PB6	  | TIM4_CH1/CAP(16位)	√		热释电	  | PD6	  | 						
PB7	  | TIM4_CH2/CAP(16位)			超声波	  | PD7	  | FSMC_CS				√		LCD					
PB8	  | TIM4_CH3/CCP(16位)			红外避障  | PD8	  | FSMC_D13			√		LCD					
PB9	  | TIM4_CH4/CCP(16位)			红外避障  | PD9	  | FSMC_D14			√		LCD					
PB10  | TIM2_CH3/PWM(32位)	√		电机3	  | PD10  | FSMC_D15			√		LCD					
PB11  | TIM2_CH4/PWM(32位)	√		电机4	  | PD11  | 							
PB12  | T_CS						触摸屏	  | PD12  | 							
PB13  | T_SCK						触摸屏	  | PD13  | FSMC_DC				√		LCD					
PB14  | T_MISO						触摸屏	  | PD14  | FSMC_D0				√		LCD					
PB15  | T_MOSI						触摸屏	  | PD15  | FSMC_D1				√		LCD					
--------------------------------------------------------------------------------------------------------------------------------------------*/

/*------- hardware description of the example module   -------------*/
// For example
// The module derived from GPIO
//#define   EXAMPLE_obj   myGpio            //here myGpio is defined in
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

extern uint16_t parameter_setnumber(uint8_t parameter_type);
extern void arraydata_Move(uint8_t *to_str, const uint8_t *str, uint16_t size);
extern void arraydata_Assign(uint8_t *to_str, uint8_t value, uint16_t size);

/*------- Globals of the example module   -------------*/
// the globals

//! \brief Defines the Variable
//extern uint16_t  Example;

/*------- end of globals  -------------*/


/*------- Defines of the example module   -------------*/
// the defines
#define False		0
#define True		1
#define Store       2

#define BITBAND(addr, bitnum) 		((addr & 0xF0000000)+0x2000000+((addr &0xFFFFF)<<5)+(bitnum<<2)) 
#define MEM_ADDR(addr)			    *((volatile unsigned long  *)(addr)) 
#define BIT_ADDR(addr, bitnum)  	MEM_ADDR(BITBAND(addr, bitnum)) 
//IO口地址映射
#define GPIOA_ODR_Addr    (GPIOA_BASE+20) //0x40020014
#define GPIOB_ODR_Addr    (GPIOB_BASE+20) //0x40020414 
#define GPIOC_ODR_Addr    (GPIOC_BASE+20) //0x40020814 
#define GPIOD_ODR_Addr    (GPIOD_BASE+20) //0x40020C14 
#define GPIOE_ODR_Addr    (GPIOE_BASE+20) //0x40021014 
#define GPIOF_ODR_Addr    (GPIOF_BASE+20) //0x40021414      

#define GPIOA_IDR_Addr    (GPIOA_BASE+16) //0x40020010 
#define GPIOB_IDR_Addr    (GPIOB_BASE+16) //0x40020410 
#define GPIOC_IDR_Addr    (GPIOC_BASE+16) //0x40020810 
#define GPIOD_IDR_Addr    (GPIOD_BASE+16) //0x40020C10 
#define GPIOE_IDR_Addr    (GPIOE_BASE+16) //0x40021010 
#define GPIOF_IDR_Addr    (GPIOF_BASE+16) //0x40021410 
 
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

#define PEout(n)   BIT_ADDR(GPIOE_ODR_Addr,n)  //输出 
#define PEin(n)    BIT_ADDR(GPIOE_IDR_Addr,n)  //输入

#define PFout(n)   BIT_ADDR(GPIOF_ODR_Addr,n)  //输出 
#define PFin(n)    BIT_ADDR(GPIOF_IDR_Addr,n)  //输入

//! \brief Defines the constant
//#define EXAMPLE_DEF

/*------- end of defines  -------------*/



#ifdef __cplusplus
}
#endif // extern "C"


#endif  // end of _USER_SYSTEM_H_ definition
