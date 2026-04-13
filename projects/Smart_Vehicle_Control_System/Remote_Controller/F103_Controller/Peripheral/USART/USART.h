#ifndef _USART_H
#define _USART_H

// **************************************************************************
// the includes

// driver
#include "System.h"

#ifdef __cplusplus
extern "C" {
#endif

/*------- hardware description of the example module   -------------*/
// For example
// The module derived from GPIO
//#define   EXAMPLE_obj   myGpio          //here myGpio is defined in 
/** 
  * 串口宏定义，不同的串口挂载的总线和IO不一样，移植时需要修改这几个宏
	* 1-修改总线时钟的宏，uart1挂载到apb2总线，其他uart挂载到apb1总线
	* 2-修改GPIO的宏
  */
	
// 串口1-USART1
#define  Debug_USARTx                   USART1
#define  Debug_USART_BaudRate           115200

// USART GPIO 引脚宏定义   
#define  Debug_USART_TX_GPIO_PORT       GPIOA   
#define  Debug_USART_TX_GPIO_PIN        GPIO_Pin_9

#define  Debug_USART_RX_GPIO_PORT       GPIOA
#define  Debug_USART_RX_GPIO_PIN        GPIO_Pin_10

// 串口2-USART2
//#define  DEBUG_USARTx                   USART2
//#define  DEBUG_USART_BAUDRATE           115200

// USART GPIO 引脚宏定义 
//#define  DEBUG_USART_TX_GPIO_PORT       GPIOA   
//#define  DEBUG_USART_TX_GPIO_PIN        GPIO_Pin_2

//#define  DEBUG_USART_RX_GPIO_PORT       GPIOA
//#define  DEBUG_USART_RX_GPIO_PIN        GPIO_Pin_3

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
extern void Usart_SendByte( USART_TypeDef * pUSARTx, uint8_t ch);
extern void Usart_SendString( USART_TypeDef * pUSARTx, uint8_t *str);
extern void Usart_SendHalfWord( USART_TypeDef * pUSARTx, uint16_t ch);
extern uint16_t Usart_ReceiveByte( USART_TypeDef * pUSARTx);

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
extern void MY_USART_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void MY_USART_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void MY_USART_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void MY_USART_eventConfigure(void);
//
/*******************************************/

#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition

