#ifndef __DS18B20_H
#define __DS18B20_H

// **************************************************************************
// the includes
#include <stdint.h>

// driver
#include "System.h"

#ifdef __cplusplus
extern "C" {
#endif

/*------- hardware description of the example module   -------------*/
// For example
// The module derived from GPIO
//#define   EXAMPLE_obj   myGpio          //here myGpio is defined in                                   
#define DS18B20_GPIO_PORT		GPIOC
#define DS18B20_GPIO_PIN		GPIO_Pin_0

#define DS18B20_IO_IN() 	    {GPIOC->MODER &= ~(3 << (2 * 0)); GPIOC->MODER |= 0 << (2 * 0);}	
#define DS18B20_IO_OUT() 		{GPIOC->MODER &= ~(3 << (2 * 0)); GPIOC->MODER |= 1 << (2 * 0);} 	
////IO操作函数											   
#define	DS18B20_DQ_SET			DS18B20_GPIO_PORT->BSRRL = DS18B20_GPIO_PIN			/* 高电平 */
#define	DS18B20_DQ_CLR			DS18B20_GPIO_PORT->BSRRH = DS18B20_GPIO_PIN
#define	Read_DS18B20_DQ_H  		((DS18B20_GPIO_PORT->IDR & DS18B20_GPIO_PIN) != 0)	/* 读到高电平 */
#define	Read_DS18B20_DQ_L  		((DS18B20_GPIO_PORT->IDR & DS18B20_GPIO_PIN) == 0)	/* 读到低电平 */

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
uint8_t DS18B20_Init(void);				//初始化DS18B20
short DS18B20_Get_Temp(void);			//获取温度
void DS18B20_Start(void);				//开始温度转换
void DS18B20_Write_Byte(uint8_t dat);	//写入一个字节
uint8_t DS18B20_Read_Byte(void);		//读出一个字节
uint8_t DS18B20_Read_Bit(void);			//读出一个位
uint8_t DS18B20_Check(void);			//检测是否存在DS18B20
void DS18B20_Reset(void);				//复位DS18B20    
void GetDS18B20Temperature(uint8_t *str, uint8_t *last_dat);

/*------- Globals of the example module   -------------*/
// the globals

//! \brief Defines the Variable

/*------- end of globals  -------------*/

/*------- Defines of the example module   -------------*/
// the defines

//! \brief Defines the constant
//#define EXAMPLE_DEF

/*------- end of defines  -------------*/

// the function prototypes
//
// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
extern void DS18B20_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void DS18B20_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void DS18B20_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void DS18B20_eventConfigure(void);
//
/*******************************************/

#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition

