#ifndef _DMA_H
#define _DMA_H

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
#define DMA_Channelx		DMA1_Channel3
#define DMA_Base_Address	(uint32_t)&SPI1->DR

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
/*------------------------------------------------------------------------
配置DMA1_CHx
DMA1的各通道配置
这里的传输形式是固定的,这点要根据不同的情况来修改
从存储器->外设模式/8位数据宽度/存储器增量模式
DMA_CHx:DMA通道CHx
cpar:外设地址
cmar:存储器地址
cndtr:数据传输量
------------------------------------------------------------------------*/
//void MYDMA_Config(DMA_Channel_TypeDef*DMA_CHx,u32 cpar,u32 cmar,u16 cndtr);
//使能DMA1_CHx
void MYDMA_Enable(DMA_Channel_TypeDef*DMA_CHx, uint32_t cmar, uint16_t cndtr);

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
extern void MY_DMA_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void MY_DMA_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void MY_DMA_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void MY_DMA_eventConfigure(void);
//
/*******************************************/

#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition

