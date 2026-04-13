#ifndef _ZIGBEE_H
#define _ZIGBEE_H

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

// 串口2-USART2
#define  ZigBee_USARTx                   USART2
#define  ZigBee_USART_BaudRate           115200

/* 若使用DMA，此标志置1 */
#define  ZigBee_USE_DMA					 1

#if ZigBee_USE_DMA
	/* DMA1功能配置 */
	#define	 DMA_ZigBee_Channel_x		 DMA1_Channel6
	#define	 DMA_ZigBee_Base_Addr		 (uint32_t)&ZigBee_USARTx->DR
	#define	 DMA_ZigBee_FLAG_GLx		 DMA1_FLAG_GL6
	#define  DMA_ZigBee_RBUFF_Size		 20
#endif

#define  ZigBee_USARTx_IRQ               USART2_IRQn
#define  ZigBee_USARTx_IRQHandler        USART2_IRQHandler

// USART GPIO 引脚宏定义 
#define  ZigBee_USART_TX_GPIO_PORT       GPIOA   
#define  ZigBee_USART_TX_GPIO_PIN        GPIO_Pin_2

#define  ZigBee_USART_RX_GPIO_PORT       GPIOA
#define  ZigBee_USART_RX_GPIO_PIN        GPIO_Pin_3

/*------- Globals of the example module   -------------*/
// the globals

//! \brief Defines the Variable
#define ReceivePoint		50

typedef struct
{
	uint8_t Control_Mode;
	uint8_t Light_Switch;
	uint16_t VehicleArea;
	uint16_t VehicleSpeed;
	uint8_t UTCTime[11];
	uint8_t UTCType[2];
	uint8_t Longitude[11];
	uint8_t North_or_South[2];
	uint8_t Latitude[11];
	uint8_t East_or_West[2];
}ShowParameterTypedef;

/*------- end of globals  -------------*/

/*------- Defines of the example module   -------------*/
// the defines

//! \brief Defines the constant
//#define EXAMPLE_DEF
#define	 Motor_Start			'S'		/* 启动 */
#define	 Motor_Quit				'Q'		/* 停止 */
#define	 Forward				'F'		/* 前进 */
#define	 Backward				'B'		/* 后退 */
#define	 Left_turn				'L'		/* 左转 */
#define	 Right_turn				'R'		/* 右转 */
#define	 Speed_Down				'D'		/* 减速 */
#define	 Speed_Up				'U'		/* 加速 */
#define  Motor_Pause			'P'		/* 暂停 */
#define	 Trumpet				'T'		/* 喇叭 */
#define	 Lighting				'G'		/* 照明开 */
#define	 NoLight				'C'		/* 照明开 */

/*-------------------------------------------------------------------------*/
#define  GPS_BDS_NSPriority		0x01	/* 发送两个长数组，各为一段字符串 */
#define  GPS_BDS_EWPriority		0x02	/* 发送两个长数组，各为一段字符串 */
#define  Vehicle_Speed_Priority	0x03	/* 速度里程数据 */
#define  Temp_Priority			0x04	/* 温度数值 */
#define  Singel_Char_Priority	0x05	/* 单个字符，热释电感应与车身方向 */

/*------- end of defines  -------------*/

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
void Usart_ReceiveNonBlocking(USART_TypeDef * pUSARTx, uint8_t *ResBuf);
void DMA_ZigBee_ReceiveEnable(void);
void DMA_ZigBee_ReceiveBuff(void);

// the function prototypes
//
// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
extern void ZigBee_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void ZigBee_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void ZigBee_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void ZigBee_eventConfigure(void);
//
/*******************************************/

#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition

