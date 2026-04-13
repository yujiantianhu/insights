#ifndef __SATELLITE_H
#define __SATELLITE_H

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
#define USARTx_GPS_BDS                      USART6
#define USARTx_GPS_BDS_BAUDRATE             9600  //串口波特率

#define GPS_BDS_USE_DMA						1

#if GPS_BDS_USE_DMA
	/* DMA2功能配置 */
	#define	 USARTx_GPS_DMA_Channel_x		DMA_Channel_5
	#define	 USARTx_GPS_DMA_Base_Addr		(uint32_t)&USARTx_GPS_BDS->DR
	#define  USARTx_GPS_DMA_STREAM    		DMA2_Stream2
	#define	 USARTx_GPS_DMA_FLAG_TCIFx		DMA_FLAG_TCIF2
	#define	 USARTx_GPS_DMA_IT_TCIFx		DMA_IT_TCIF2
#endif

#define  USARTx_GPS_DMA_RBUFF_Size			140

/* 
 * DMA中断判定：
 * if(DMA_GetITStatus(USARTx_GPS_DMA_STREAM, USARTx_GPS_DMA_FLAG_TCIFx) != RESET)
 * {
 *		DMA_ClearFlag(USARTx_GPS_DMA_STREAM, USARTx_GPS_DMA_FLAG_TCIFx);
 *		DMA_Cmd(USARTx_GPS_DMA_STREAM, DISABLE);
 * }
 */
 
#define DMAx_GPS_BDS_IRQn                   DMA2_Stream2_IRQn
#define DMAx_GPS_BDS_IRQHandler             DMA2_Stream2_IRQHandler

#define USARTx_GPS_BDS_RX_GPIO_PORT         GPIOC
#define USARTx_GPS_BDS_RX_PIN               GPIO_Pin_7
#define USARTx_GPS_BDS_RX_AF                GPIO_AF_USART6
#define USARTx_GPS_BDS_RX_SOURCE            GPIO_PinSource7

#define USARTx_GPS_BDS_TX_GPIO_PORT         GPIOC
#define USARTx_GPS_BDS_TX_PIN               GPIO_Pin_6
#define USARTx_GPS_BDS_TX_AF                GPIO_AF_USART6
#define USARTx_GPS_BDS_TX_SOURCE            GPIO_PinSource6

/*------- Defines of the example module   -------------*/
// the defines

//! \brief Defines the constant
//#define EXAMPLE_DEF

/*------- end of defines  -------------*/

/*------- Globals of the example module   -------------*/
// the globals
typedef struct
{
	uint8_t UTCTime[11];
	uint8_t UTCType[2];
	uint8_t Longitude[12];
	uint8_t North_or_South[2];
	uint8_t Latitude[12];
	uint8_t East_or_West[2];
	uint8_t NS_Latitude[20];
	uint8_t EW_Longitude[20];
}GPS_BDS_Infortypedef;

//! \brief Defines the Variable

/*------- end of globals  -------------*/
/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
extern void DMA_GPS_BDS_Cmd_Enable(void);
extern void DMA_GPS_BDS_ReceiveBuff(void);
extern void GPS_BDS_Infor_Search(uint8_t *newstr, const uint8_t *str);

extern uint8_t x_tenpow(uint16_t x, uint16_t y);
extern uint8_t ASCII_BCD_Conver(uint8_t *str, uint8_t int_number, uint8_t float_number);
extern void Usart_ReceiveGPS_BDS_Infor(USART_TypeDef * pUSARTx, uint8_t *RX_FLAG);
extern uint8_t EveryInforConver(uint8_t *conver_str, uint8_t k, uint8_t *str);
extern void Usart_GetEveryInfor(GPS_BDS_Infortypedef * Position_Infor, uint8_t *str);
extern void GetEveryConvered_Infor(GPS_BDS_Infortypedef *Position_Infor, uint8_t *la_lastdat, uint8_t *lo_lastdat);

// the function prototypes
//
// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
extern void USART_GPS_BDS_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void USART_GPS_BDS_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void USART_GPS_BDS_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void USART_GPS_BDS_eventConfigure(void);
//
/*******************************************/

#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition
