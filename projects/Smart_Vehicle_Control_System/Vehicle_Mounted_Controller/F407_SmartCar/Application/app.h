#ifndef _APP_H_
#define _APP_H_

// **************************************************************************
// the includes
#include <stdint.h>

// driver
#include "System.h"
#include "GPIO.h"
#include "USART.h"
#include "User_LCD.h"
#include "Motor.h"
#include "Zigbee.h"
#include "Satellite.h"
#include "DS18B20.h"
#include "TP_LCD.h"
#include "Avoid_Obs.h"
#include "Measure.h"

#ifdef __cplusplus
extern "C" {
#endif

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
extern void Float_LED(void);
extern void Display_Color(void);
extern void PWM_LED(void);
extern void TX_RX_Test(void);
extern void USART_PutString(void);
extern void USART_GPS_SendString(void);
extern void Pid_Motor(void);
extern void _TransportArrayCopy(uint8_t *conver_str, uint8_t *str, uint16_t num);
extern void Display_Arry_test(void);
extern void DS18B20_Test(void);
extern void Touch_test(void);
extern void Motor_Control_Test(void);
extern void TIM_CAP_Test(void);
extern void Measure_Motor_Speed(void);
extern void PID_CloseLoop_System(void);

/*-------RTOS API description -------------*/
//! \brief     board function
//! \param[in] None
//! \param[out] None
void rt_hw_board_init(void);
void SysTick_Handler(void);

//! \brief     app_os API
//! \param[in] None
//! \param[out] None
static int16_t AppTaskStart(void);
void OS_ThreadStart(void);

static void Main_menu_thread_entry(void *parameter);
static void Direction_thread_entry(void *parameter);
static void Digital_PID_thread_entry(void *parameter);
static void Pyroelectric_thread_entry(void *parameter);
static void Temperature_thread_entry(void *parameter);
static void Positioning_thread_entry(void *parameter);

/*-------end of API description -------------*/

/*------- Globals of the example module   -------------*/
// the globals

//! \brief Defines the Variable
//extern uint16_t  Example;
extern uint16_t cap_temp1, cap_temp2;
extern uint16_t Plus_dir;
extern uint16_t PWM_duty_val;
extern uint8_t ReceiveSateBuf[20];
extern uint8_t ReceiveDMABuf[USARTx_GPS_DMA_RBUFF_Size];

/*------- end of globals  -------------*/


/*------- Defines of the example module   -------------*/
// the defines

//! \brief Defines the constant
//#define EXAMPLE_DEF

/*-----------------------------------------------------------
介绍一下堆栈大小的重要性：
系统能支持的最大任务数取决于芯片内存RAM的大小。F407VET6的芯片
RAM为192KB，若每个任务均设置堆栈内存512字节，则最多能支持5个
任务多一点，故每个任务的堆栈大小需要合理分配。1KB = 1024B
-----------------------------------------------------------*/
/*!< 堆栈大小 */
#define	Main_menu_Start_Sik_Size		128
#define	Direction_Start_Sik_Size		512
#define	Digital_PID_Start_Sik_Size		256
#define	Pyroelectric_Start_Sik_Size		256
#define	Temperature_Start_Sik_Size		256
#define	Positioning_Start_Sik_Size		512
/*!< 线程优先级 */
#define Main_menu_thread_priority		2
#define Direction_thread_priority		4
#define Digital_PID_thread_priority		5
#define Pyroelectric_thread_priority	5
#define Temperature_thread_priority		7
#define Positioning_thread_priority		6
/*!< 时间片 */
#define Main_menu_thread_schedule		0
#define Direction_thread_schedule		0
#define Digital_PID_thread_schedule		0
#define Pyroelectric_thread_schedule	0
#define Temperature_thread_schedule		0
#define Positioning_thread_schedule		0

/*------- end of defines  -------------*/


#ifdef __cplusplus
}
#endif // extern "C"


#endif  // end of _APP_H_ definition
