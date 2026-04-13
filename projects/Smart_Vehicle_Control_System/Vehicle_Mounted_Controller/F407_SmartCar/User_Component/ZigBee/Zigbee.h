#ifndef __ZIGBEE_H
#define __ZIGBEE_H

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
/* -------------------------------------------------------------------
 * 不同的串口挂载的总线不一样，时钟使能函数也不一样
 * 串口1和6是      RCC_APB2PeriphClockCmd
 * 串口2/3/4/5/7是 RCC_APB1PeriphClockCmd
 * -----------------------------------------------------------------*/
#define USARTx_ZigBee                      USART1
#define USARTx_ZigBee_BAUDRATE             115200  //串口波特率

#define USARTx_ZigBee_RX_GPIO_PORT         GPIOA
#define USARTx_ZigBee_RX_PIN               GPIO_Pin_10
#define USARTx_ZigBee_RX_AF                GPIO_AF_USART1
#define USARTx_ZigBee_RX_SOURCE            GPIO_PinSource10

#define USARTx_ZigBee_TX_GPIO_PORT         GPIOA
#define USARTx_ZigBee_TX_PIN               GPIO_Pin_9
#define USARTx_ZigBee_TX_AF                GPIO_AF_USART1
#define USARTx_ZigBee_TX_SOURCE            GPIO_PinSource9

#define USARTx_ZigBee_IRQ				   USART1_IRQn
#define USARTx_ZigBee_IRQHandler           USART1_IRQHandler

/*-------------------------------------------------------------------------*/
#define GPS_BDS_NSPriority					0x01	/* 发送两个长数组，各为一段字符串 */
#define GPS_BDS_EWPriority					0x02	/* 发送两个长数组，各为一段字符串 */
#define Vehicle_Speed_Priority				0x03	/* 速度里程数据 */
#define Temp_Priority						0x04	/* 温度数值 */
#define Singel_Char_Priority				0x05	/* 单个字符，热释电感应与车身方向 */

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
extern void Usart_ReceiveNonBlocking(USART_TypeDef * pUSARTx, uint8_t *ResBuf, uint16_t count);
extern void Usart_SendMoreBytes(USART_TypeDef *pUSARTx, uint8_t Byte1, uint8_t Byte2);

/*------- Defines of the example module   -------------*/
// the defines

//! \brief Defines the constant
//#define EXAMPLE_DEF


/*------- end of defines  -------------*/

/*------- Globals of the example module   -------------*/
// the globals


//! \brief Defines the Variable

/*------- end of globals  -------------*/

// the function prototypes
//
// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
extern void USART_ZigBee_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void USART_ZigBee_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void USART_ZigBee_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void USART_ZigBee_eventConfigure(void);
//
/*******************************************/

#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition
