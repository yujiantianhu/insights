#ifndef __MEASURE_H
#define __MEASURE_H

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
#define Measure_TIMx           			TIM5			/* 定时器 */
#define Measure_GPIO_AF_TIMx			GPIO_AF_TIM5

#define Measure_Left_TIMx           	TIM3			/* 计数器 */
#define Measure_Left_GPIO_AF_TIMx		GPIO_AF_TIM3

#define Measure_Right_TIMx           	TIM8			/* 计数器 */
#define Measure_Right_GPIO_AF_TIMx		GPIO_AF_TIM8	
/*-----------------------------------------------------------------------------------------------------------------------------------------------------
TIM5频率为168MHz / 2 = 84MHz
设置计数频率为84MHz / (Prescaler + 1) = 10KHz = 0.1ms, 即每0.1ms计数一次，数到Period（9999us, 即10000 - 1，数值类型的最大极限）时从头开始
其周期、高电平时间、低电平时间的单位均为us，周期为0.1ms * 10000 = 1000ms = 1s, 计数至10000后产生一个更新或者中断
-----------------------------------------------------------------------------------------------------------------------------------------------------*/
#define Measure_TIMx_CHx_Period			10000 - 1 
#define Measure_TIMx_CHx_Prescaler		8400 - 1

#define Measure_TIMx_ETR_Period			4 - 1 				/* 每4个脉冲进入一次中断，即0.25圈 */
#define Measure_TIMx_ETR_Prescaler		1 - 1

#define Measure_TIMx_IRQn				TIM5_IRQn
#define Measure_TIMx_IRQHandler   		TIM5_IRQHandler

#define Measure_Left_TIMx_IRQn			TIM3_IRQn
#define Measure_Left_TIMx_IRQHandler    TIM3_IRQHandler

#define Measure_Right_TIMx_IRQn			TIM8_UP_TIM13_IRQn
#define Measure_Right_TIMx_IRQHandler   TIM8_UP_TIM13_IRQHandler

#define Measure_TIMx_PIN     	  	    GPIO_Pin_2              
#define Measure_TIMx_PORT     			GPIOA                      
#define Measure_TIMx_PinSource			GPIO_PinSource2

#define Measure_Left_TIMx_PIN     	    GPIO_Pin_2              
#define Measure_Left_TIMx_PORT     		GPIOD                      
#define Measure_Left_TIMx_PinSource		GPIO_PinSource2

#define Measure_Right_TIMx_PIN     	    GPIO_Pin_0              
#define Measure_Right_TIMx_PORT     	GPIOA                      
#define Measure_Right_TIMx_PinSource	GPIO_PinSource0

/*------- Globals of the example module   -------------*/
// the globals

//! \brief Defines the Variable
typedef struct
{
	uint16_t timer_cnt1;
	uint16_t timer_cnt2;
	uint16_t timer_sum1;
	uint16_t timer_sum2;
	uint16_t timeout1;
	uint16_t timeout2;
}Measure_Timedef;

extern Measure_Timedef Measure_Time;

/*------- end of globals  -------------*/

/*------- Defines of the example module   -------------*/
// the defines

//! \brief Defines the constant
//#define EXAMPLE_DEF
/* -----------------------------------------------------------------------------------------------------
M/T法测速：
转速n = (M1*f)/(Z*M2) rad/s，M1为编码器（码盘）输出的脉冲个数，可固定每4个脉冲采样一次时间，即，M1 = 4
Z为码盘转一圈产生的脉冲数，已固定Z = 20；
f为定时器每次计时频率，这里定时器周期定10000次为1s，即0.1ms每次，故频率f = 1/T = 1/0.1ms = 10000Hz；
M2为定时器采样M1个脉冲所计的定时器脉冲数，即timer_sum，每计时一次，走过0.1ms
故，除M2未知外，其余皆可设置为常数，可将前三者之值计算好，再除以M2即可。算法如下所述。
----------------------------------------------------------------------------------------------------- */
/* 
 *	脉冲转化值，Pulse_Conver_Value = 2000 = （4 × 10000）/ 20 = （M1 * f）/ Z；
 *  10000：TIM5每0.1ms计数一次，计10000次为1s，即周期
 *	4：每次计数器中断采样的脉冲个数，相当于某段时间t内，得到的脉冲个数
 *	20: 20个脉冲为一圈，若某段时间内采集到m个脉冲，那圈数即m / 20
 *  1秒内走过的圈数，即转速，n = Pulse_Conver_Value / timer_sum，timer_sum为m个脉冲的计数值，m取4
 *	例，4个脉冲的周期timer_sum = 5000 = 500ms，则1s就能产生8个脉冲，转速即2000 / 5000 = 0.4rad/s
 *  例，4个脉冲的周期timer_sum = 200 = 20ms，则1s可以产生200个脉冲，转速即2000 / 200 = 10rad/s
 */
#define Pulse_Conver_Value				2000.0f
/* 
 *  Circle_Lenth：车轮周长，电机转速n × 轮胎周长 = 车速
 */
#define Circle_Lenth					20.5f	
/*  
 *  车速 = n * Circle_Lenth = (Pulse_Conver_Value * Circle_Lenth) / timer_sum = Circle_Conver_Value / timer_sum
 */
#define Circle_Conver_Value				41000.0f	

/*------- end of defines  -------------*/

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
void get_motorspeed_Measure(uint16_t timevalue, float *radsecond);
void get_velocity_Measure(uint16_t timevalue, float *velocity);

// the function prototypes
//
// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
extern void Measure_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void Measure_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void Measure_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void Measure_eventConfigure(void);
//
/*******************************************/

#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition
