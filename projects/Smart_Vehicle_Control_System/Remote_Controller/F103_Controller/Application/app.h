#ifndef __APP_H
#define __APP_H	 

// **************************************************************************
// the includes

// driver
#include "System.h"
#include "GPIO.h"
#include "USART.h"
#include "ZigBee.h"
#include "User_LCD.h"
#include "Touch_LCD.h"
#include "Extern_Key.h"

#ifdef __cplusplus
extern "C" {
#endif

/*------- Globals of the example module   -------------*/
// the globals

//! \brief Defines the Variable
//extern uint16_t  Example;
extern unsigned char gImage_qq[3200];
extern uint8_t ZigBee_Rx_Buf[DMA_ZigBee_RBUFF_Size];

/*------- end of globals  -------------*/

/*------- Defines of the example module   -------------*/
// the defines

//! \brief Defines the constant
//#define EXAMPLE_DEF
/*!< 堆栈大小 */
#define	Main_menu_Start_Sik_Size			256
#define	Vehicle_Control_Start_Sik_Size		512
#define ZigBee_Start_Sik_Size				512
/*!< 线程优先级 */
#define Main_menu_thread_priority			3
#define Vehicle_Control_thread_priority		5
#define ZigBee_thread_priority				5
/*!< 时间片 */
#define Main_menu_thread_schedule			0
#define Vehicle_Control_thread_schedule		0
#define ZigBee_thread_schedule				0

/*------- end of defines  -------------*/

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
extern void Float_LED(void);
extern void Display_Color(void);

void QDTFT_Test_Demo(void);
void Redraw_Mainmenu(void);
void Num_Test(void);
void Font_Test(void);
void Color_Test(void);
void USART_PutString(void);
void Touch_test(void);
void ZigBee_Test(void);
void ZigBee_ReTest(void);

void Touch_Test(void);
void Get_TouchKey_Status(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, TP_LCD_Coordinate_Typedef *tp_value, ShowParameterTypedef* KeyStatusSave, uint8_t Key_Mode);
void Get_LightKey_Status(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2,  TP_LCD_Coordinate_Typedef *tp_value, ShowParameterTypedef* KeyStatusSave, uint8_t Key_Mode);

/*-------RTOS API description -------------*/
//! \brief     board function
//! \param[in] None
//! \param[out] None
//void rt_hw_board_init(void);
//void SysTick_Handler(void);
//! \brief     app_os API
//! \param[in] None
//! \param[out] None
static int16_t AppTaskStart(void);
void OS_ThreadStart(void);

static void Main_Menu_Control_thread_entry(void *parameter);
static void Vehicle_Control_thread_entry(void *parameter);
static void ZigBee_thread_entry(void *parameter);

/*-------end of API description -------------*/


#ifdef __cplusplus
}
#endif // extern "C"


#endif  // end of _APP_H_ definition

