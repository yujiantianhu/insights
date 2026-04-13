#ifndef __MOTOR_H
#define __MOTOR_H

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
#define Motor_PWM_TIMx           		TIM2
#define Motor_GPIO_AF_TIMx				GPIO_AF_TIM2
/*-----------------------------------------------------------------------------------------------------------------------------------------------------
TIM2频率为168MHz / 2 = 84MHz
设置计数频率为84MHz / (Prescaler + 1) = 1MHz = 0.001ms, 即每1us计数一次，数到Period（999us）时从头开始，相当于一个计数周期为10000us = 10ms
其周期、高电平时间、低电平时间的单位均为us
-----------------------------------------------------------------------------------------------------------------------------------------------------*/
#define Motor_TIMx_CHx_Period			1000-1
#define Motor_TIMx_CHx_Prescaler		84-1

/* left-forward PWM Output */
#define Motor_TIMx_CH1_Period			Motor_TIMx_CHx_Period
#define Motor_TIMx_CH1_Prescaler		Motor_TIMx_CHx_Prescaler
#define Motor_TIMx_CH1_PIN              GPIO_Pin_5              
#define Motor_TIMx_CH1_PORT     		GPIOA                      
#define Motor_TIMx_CH1_PinSource		GPIO_PinSource5

/* left-backward PWM Output */
#define Motor_TIMx_CH2_Period			Motor_TIMx_CHx_Period
#define Motor_TIMx_CH2_Prescaler		Motor_TIMx_CHx_Prescaler
#define Motor_TIMx_CH2_PIN              GPIO_Pin_3              
#define Motor_TIMx_CH2_PORT     		GPIOB                      
#define Motor_TIMx_CH2_PinSource		GPIO_PinSource3

/* right-forward PWM Output */
#define Motor_TIMx_CH3_Period			Motor_TIMx_CHx_Period
#define Motor_TIMx_CH3_Prescaler		Motor_TIMx_CHx_Prescaler
#define Motor_TIMx_CH3_PIN              GPIO_Pin_10              
#define Motor_TIMx_CH3_PORT     		GPIOB                      
#define Motor_TIMx_CH3_PinSource		GPIO_PinSource10

/* right-backward PWM Output */
#define Motor_TIMx_CH4_Period			Motor_TIMx_CHx_Period
#define Motor_TIMx_CH4_Prescaler		Motor_TIMx_CHx_Prescaler
#define Motor_TIMx_CH4_PIN              GPIO_Pin_11              
#define Motor_TIMx_CH4_PORT     		GPIOB                      
#define Motor_TIMx_CH4_PinSource		GPIO_PinSource11

/*---------------------------------------------------------------------------
正反转控制引脚配置
---------------------------------------------------------------------------*/
/* L298N 左二电机控制 */
#define L298N_Left_IN1_PORT				GPIOC
#define L298N_Left_IN1_PIN				GPIO_Pin_8

#define L298N_Left_IN2_PORT				GPIOC
#define L298N_Left_IN2_PIN				GPIO_Pin_9

#define L298N_Left_IN3_PORT				GPIOC
#define L298N_Left_IN3_PIN				GPIO_Pin_10

#define L298N_Left_IN4_PORT				GPIOC
#define L298N_Left_IN4_PIN				GPIO_Pin_11

/* L298N 右二电机控制 */
#define L298N_Right_IN1_PORT			GPIOC
#define L298N_Right_IN1_PIN				GPIO_Pin_1

#define L298N_Right_IN2_PORT			GPIOC
#define L298N_Right_IN2_PIN				GPIO_Pin_2

#define L298N_Right_IN3_PORT			GPIOC
#define L298N_Right_IN3_PIN				GPIO_Pin_3

#define L298N_Right_IN4_PORT			GPIOC
#define L298N_Right_IN4_PIN				GPIO_Pin_4

/* 引脚电平设置 */
#define L298N_Left_IN1_SET				L298N_Left_IN1_PORT->BSRRL = L298N_Left_IN1_PIN
#define L298N_Left_IN1_CLR				L298N_Left_IN1_PORT->BSRRH = L298N_Left_IN1_PIN

#define L298N_Left_IN2_SET				L298N_Left_IN2_PORT->BSRRL = L298N_Left_IN2_PIN
#define L298N_Left_IN2_CLR				L298N_Left_IN2_PORT->BSRRH = L298N_Left_IN2_PIN

#define L298N_Left_IN3_SET				L298N_Left_IN3_PORT->BSRRL = L298N_Left_IN3_PIN
#define L298N_Left_IN3_CLR				L298N_Left_IN3_PORT->BSRRH = L298N_Left_IN3_PIN

#define L298N_Left_IN4_SET				L298N_Left_IN4_PORT->BSRRL = L298N_Left_IN4_PIN
#define L298N_Left_IN4_CLR				L298N_Left_IN4_PORT->BSRRH = L298N_Left_IN4_PIN

#define L298N_Right_IN1_SET				L298N_Right_IN1_PORT->BSRRL = L298N_Right_IN1_PIN
#define L298N_Right_IN1_CLR				L298N_Right_IN1_PORT->BSRRH = L298N_Right_IN1_PIN

#define L298N_Right_IN2_SET				L298N_Right_IN2_PORT->BSRRL = L298N_Right_IN2_PIN
#define L298N_Right_IN2_CLR				L298N_Right_IN2_PORT->BSRRH = L298N_Right_IN2_PIN

#define L298N_Right_IN3_SET				L298N_Right_IN3_PORT->BSRRL = L298N_Right_IN3_PIN
#define L298N_Right_IN3_CLR				L298N_Right_IN3_PORT->BSRRH = L298N_Right_IN3_PIN

#define L298N_Right_IN4_SET				L298N_Right_IN4_PORT->BSRRL = L298N_Right_IN4_PIN
#define L298N_Right_IN4_CLR				L298N_Right_IN4_PORT->BSRRH = L298N_Right_IN4_PIN

/*------- Globals of the example module   -------------*/
// the globals

//! \brief Defines the Variable
typedef struct
{
	float  Ref;   			/* 输入：参考输入       Input: Reference input */
	float  Fdb;   			/* 输入：反馈输入  	    Input: Feedback input */
	float  Err1;			/* 变量：误差信号e(k-1) Variable: Error */
	float  Err2;			/* 变量：误差信号e(k-2) Variable: Error */
	float  umax;			/* 参数：控制量的饱和限幅值 */
	float  Ts;   			/* 控制周期 */
	float  Ka;				/* 参数：转换变送增益   Parameter: Transfer gain*/
	float  kw;				/* 参数：抗饱和方案：0 （无）；1（条件积分）；2（反馈抑制）*/ 	
	float  Kp;				/* 参数：比例增益 	    Parameter: Proportional gain	*/	   
	float  Ki;				/* 参数：积分增益 	    Parameter: Integral gain */
	float  Kc;				/* 参数：积分修正增益   Parameter: Integral correction gain */  
	float  Kd; 		    	/* 参数：微分增益       Parameter: Derivative gain */
	float  Up;				/* 变量：比例输出       Variable: Proportional output */
	float  Ui;				/* 变量：积分输出       Variable: Integral output */
	float  Ud;				/* 变量：微分输出       Variable: Derivative output */	
	float  Ud1;				/* 变量：微分输出(k-1)  Variable: Derivative output */
	float  N;				/* 变量：低通滤波参数 */	
	float  OutPreSat; 		/* 变量：饱和输出       Variable: Pre-saturated output */
	float  OutMax;			/* 参数：最大输出       Parameter: Maximum output */
	float  OutMin;			/* 参数：最小输出       Parameter: Minimum output */
	float  Out;   			/* 输出：PID输出        Output: PID output */
	float  Ks;				/* 参数：与执行机构之间的比例增益 */
	float  SatErr;			/* 变量：饱和差值       Variable: Saturated difference */
}PID_MINE;	            

typedef struct
{
	uint16_t velocity_duty;
	uint16_t left_duty;
	uint16_t right_duty;
	int16_t lf_high_t;
	int16_t rf_high_t;	
	uint16_t max_min_duty[2];
	int16_t turn_angle;
	uint8_t m_status;			
} MOTOR_Typedef;
/*------------------------------------------------------------------------------------------------- 
行车状态标志变量m_status：
第7位：启停，0为停车，1为启动
第6位：前进，1表示前进
第5位：后退，1表示倒车
第4位：左转，1表示左转
第3位：右转，1表示右转
第2位：加速，1表示加速
第1位：减速，1表示减速
第0位：速度状态，1表示车子在运动，速度不为0；0表示车速为0，即使启动和前、后、左、右均为1
注意，当前进后退，或左右转，或加减速两位同时为1或为0时，电机状态保持不变。低六位生效的前提，必须是
最高位为1，只有车子启动了，才有后6位存在的可能。停车后，所有位均置0。
m_status的最低位，即速度状态位，可直接通过占空比来硬赋值，也可由测速器测得速度，然后再赋值。两者是
有一定差别的：前者即便占空比达到了额定启动值，但可能由于地面摩擦力的关系，实际上转不动，速度仍为0；
后者，只有当车子能动，测速器输出才不会为0，这样的测取会更为准确。
-------------------------------------------------------------------------------------------------*/
/*------- end of globals  -------------*/

/*------- Defines of the example module   -------------*/
// the defines

//! \brief Defines the constant
//#define EXAMPLE_DEF
/* 1. Motor */
#define		Motor_Start			'S'	/* 启动 */
#define		Motor_Quit			'Q'	/* 停止 */
#define		Motor_Pause			'P' /* 暂停 */
#define		Forward				'F'	/* 前进 */
#define		Backward			'B'	/* 后退 */
#define		Left_turn			'L'	/* 左转 */
#define		Right_turn			'R'	/* 右转 */
#define		Speed_Down			'D'	/* 减速 */
#define		Speed_Up			'U'	/* 加速 */
#define		Trumpet				'T'	/* 喇叭 */
#define		Lighting			'G'	/* 照明开 */
#define		NoLight				'C'	/* 照明关 */

/*-----------------------------------------------------------------------------
  默认初始化   Default initalizer for the PID_MINE object.
-----------------------------------------------------------------------------*/                     
#define PIDMINE_DEFAULTS { 0, 0, 0, 0, 0, 0, \
                           1, 0, 0, 0, 0, 0, \
                           0, 0, 0, 0, 10, 0, \
                           Motor_TIMx_CHx_Period, \
						   0, 0, 1, 0}

#define	MOTOR_DEFAULTS	{0, 0, 0, 0, 0, \
						{0}, 0, 0}

#define Clock_Wise						0		/* 顺时针 */
#define Anti_Clock_Wise					1		/* 逆时针 */

#define Full_Duty						1000-1	/* 满速 */
#define Half_Duty						800-1	/* 半速 */
#define Initial_Duty					500-1	/* 最低驱动速度 */
#define Zero_Duty						0		/* 零速 */

#define full_speed						3.2f
#define half_speed						2.5f
#define work_speed						2.0f
#define initial_speed					2.1f
#define zero_speed						0.0f

#define fast_turn90_speed				3.2f
#define fast_turn45_speed				2.5f
						
#define slow_turn90_speed				0.0f
#define slow_turn45_speed				1.0f

/*------- end of defines  -------------*/

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
/*------------------------------------------------------------------------------
  函数原型   Prototypes for the functions in Motor.c
------------------------------------------------------------------------------*/
extern void pid_mine_calc(PID_MINE* v);									/* 位置式PID */
extern void pid_inc_calc(PID_MINE* v, int16_t *pwm_value);				/* 增量式PID */

void Left_Forward_Rotate(uint8_t rotate_direct);
void Left_Backward_Rotate(uint8_t rotate_direct);
void Right_Forward_Rotate(uint8_t rotate_direct);
void Right_Backward_Rotate(uint8_t rotate_direct);

void Motor_LeftDutyConfigure(MOTOR_Typedef* v, uint16_t duty);
void Motor_RightDutyConfigure(MOTOR_Typedef* v, uint16_t duty);
void Motor_DutyConfigure(MOTOR_Typedef* v, uint16_t duty1, uint16_t duty2);
void MotorAll_DutyConfigure(MOTOR_Typedef* v, uint16_t duty);
void Motor_PWMConfigure(MOTOR_Typedef* v);
void Velocity_LeftPWMConfigure(MOTOR_Typedef* v, uint16_t duty);
void Velocity_RightPWMConfigure(MOTOR_Typedef* v, uint16_t duty);
void Velocity_PWMConfigure(MOTOR_Typedef* v, uint16_t duty1, uint16_t duty2);
void VelocityAll_PWMConfigure(MOTOR_Typedef* v, uint16_t duty);

void left_high_initial(MOTOR_Typedef* v, uint16_t duty_base);
void right_high_initial(MOTOR_Typedef* v, uint16_t duty_base);

extern void Motor_Work(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2);
extern void Motor_Stop(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2);
extern void Motor_Halt(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2);
extern void Motor_SpeedUp(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2, float plus_value);
extern void Motor_SpeedDown(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2, float minor_value);
extern void TurnSpeed_Configure(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2);
extern void ForwardConfigure(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2);
extern void BackwardConfigure(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2);
extern void LeftTurnConfigure(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2, uint16_t angle);
extern void RightTurnConfigure(MOTOR_Typedef* v, PID_MINE* pid1, PID_MINE* pid2, uint16_t angle);

extern void Current_Speed_Calc(uint8_t *speed_array, float journey, uint8_t *lastdat);

// the function prototypes
//
// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
extern void PWM_Motor_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void PWM_Motor_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void PWM_Motor_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void PWM_Motor_eventConfigure(void);
//
/*******************************************/

#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition
