#ifndef __AVOID_OBS_H
#define __AVOID_OBS_H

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
#define WAVE_CapEdge_TIMx           	TIM4
#define WAVE_GPIO_AF_TIMx				GPIO_AF_TIM4
/*-----------------------------------------------------------------------------------------------------------------------------------------------------
TIM4频率为168MHz / 2 = 84MHz
设置计数频率为84MHz / (Prescaler + 1) = 1MHz = 0.0001ms, 即每1us计数一次，数到Period（65535us, 即0xFFFF - 1，数值类型的最大极限）时从头开始
其周期、高电平时间、低电平时间的单位均为us
-----------------------------------------------------------------------------------------------------------------------------------------------------*/
#define WAVE_TIMx_CHx_Period			65535 - 1 
#define WAVE_TIMx_CHx_Prescaler			84 - 1

#define WAVE_TIMx_IRQn					TIM4_IRQn
#define WAVE_TIMx_IRQHandler   		    TIM4_IRQHandler

#define Forward_WAVE_TIMx_Polarity		TIM_OC1PolarityConfig
#define Backward_WAVE_TIMx_Polarity		TIM_OC2PolarityConfig
/*---------------------------------------------------------------------------
超声波测距引脚配置
---------------------------------------------------------------------------*/
#define Forward_WAVE_TIMx_PIN     	    GPIO_Pin_6              
#define Forward_WAVE_TIMx_PORT     		GPIOB                      
#define Forward_WAVE_TIMx_PinSource		GPIO_PinSource6

#define Backward_WAVE_TIMx_PIN     	    GPIO_Pin_7              
#define Backward_WAVE_TIMx_PORT     	GPIOB                      
#define Backward_WAVE_TIMx_PinSource	GPIO_PinSource7

#define Forward_WAVE_Out_PIN     		GPIO_Pin_0              
#define Forward_WAVE_Out_PORT     		GPIOE    

#define Backward_WAVE_Out_PIN     		GPIO_Pin_2              
#define Backward_WAVE_Out_PORT     		GPIOE   

/*---------------------------------------------------------------------------
红外避障引脚配置
---------------------------------------------------------------------------*/
#define	Left_InfraRed_PORT				GPIOB
#define	Left_InfraRed_PIN				GPIO_Pin_8

#define	Right_InfraRed_PORT				GPIOB
#define	Right_InfraRed_PIN				GPIO_Pin_9

/*---------------------------------------------------------------------------
热释电引脚配置
---------------------------------------------------------------------------*/
#define PYRO_GPIO_PORT					GPIOB
#define PYRO_GPIO_PIN					GPIO_Pin_5

#define Trumpet_GPIO_PORT				GPIOA
#define Trumpet_GPIO_PIN				GPIO_Pin_4

#define Forward_WAVE_SET				Forward_WAVE_Out_PORT->BSRRL = Forward_WAVE_Out_PIN
#define Forward_WAVE_CLR				Forward_WAVE_Out_PORT->BSRRH = Forward_WAVE_Out_PIN

#define Backward_WAVE_SET				Backward_WAVE_Out_PORT->BSRRL = Backward_WAVE_Out_PIN
#define Backward_WAVE_CLR				Backward_WAVE_Out_PORT->BSRRH = Backward_WAVE_Out_PIN

#define Trumpet_GPIO_SET				Trumpet_GPIO_PORT->BSRRL = Trumpet_GPIO_PIN
#define Trumpet_GPIO_CLR				Trumpet_GPIO_PORT->BSRRH = Trumpet_GPIO_PIN

#define Read_Left_InfraRed_L			((Left_InfraRed_PORT->IDR & Left_InfraRed_PIN) == 0)	/* 读到低电平,相当于判断该引脚是否电平为0 */
#define Read_Left_InfraRed_H			((Left_InfraRed_PORT->IDR & Left_InfraRed_PIN) != 0)	/* 读到高电平,相当于判断该引脚是否电平为1 */

#define Read_Right_InfraRed_L			((Right_InfraRed_PORT->IDR & Right_InfraRed_PIN) == 0)	/* 读到低电平,相当于判断该引脚是否电平为0 */
#define Read_Right_InfraRed_H			((Right_InfraRed_PORT->IDR & Right_InfraRed_PIN) != 0)	/* 读到高电平,相当于判断该引脚是否电平为1 */

#define Read_PYRO_GPIO_L				((PYRO_GPIO_PORT->IDR & PYRO_GPIO_PIN) == 0)			/* 读到低电平,相当于判断该引脚是否电平为0 */
#define Read_PYRO_GPIO_H				((PYRO_GPIO_PORT->IDR & PYRO_GPIO_PIN) != 0)			/* 读到高电平,相当于判断该引脚是否电平为1 */

/*------- Globals of the example module   -------------*/
// the globals

//! \brief Defines the Variable


/*------- end of globals  -------------*/

/*------- Defines of the example module   -------------*/
// the defines

//! \brief Defines the constant
//#define EXAMPLE_DEF
#define Anti_Transpeed					58		/* 空气中声速为0.0343cm/us，每走1cm路程，需1/0.0343=29.15us，来回即2*29.15us=58.3us */
#define Warn_Distance					30		/* 在该距离下，车子可转向避开前方障碍 */
#define Error_Distance					12		/* 在该距离下，车子转向可能会撞向障碍 */

/*------- end of defines  -------------*/

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
void ForWard_Wave_Enable_Bits(void);
void BackWard_Wave_Enable_Bits(void);
uint8_t Get_WaveDistance(uint16_t temp, uint16_t *cap_temp);
uint8_t Check_WaveDistance(uint16_t temp1, uint16_t temp2, uint16_t *cap_temp);

// the function prototypes
//
// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
extern void Avoid_Obs_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void Avoid_Obs_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void Avoid_Obs_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void Avoid_Obs_eventConfigure(void);
//
/*******************************************/

#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition
