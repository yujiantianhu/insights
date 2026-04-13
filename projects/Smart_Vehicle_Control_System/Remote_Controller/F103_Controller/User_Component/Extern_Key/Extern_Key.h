#ifndef __EXTERN_KEY_H
#define __EXTERN_KEY_H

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

/* 外部按键1 */
#define Extern_KEY1_PORT           		GPIOB   
#define Extern_KEY1_PIN             	GPIO_Pin_14    
#define Extern_KEY1_EXTI_PORTSOURCE   	GPIO_PortSourceGPIOB
#define Extern_KEY1_EXTI_PINSOURCE    	GPIO_PinSource14
#define Extern_KEY1_EXTI_LINE        	EXTI_Line14

/* 外部按键2 */
#define Extern_KEY2_PORT          		GPIOB
#define Extern_KEY2_PIN           	    GPIO_Pin_15      
#define Extern_KEY2_EXTI_PORTSOURCE   	GPIO_PortSourceGPIOB
#define Extern_KEY2_EXTI_PINSOURCE    	GPIO_PinSource15
#define Extern_KEY2_EXTI_LINE        	EXTI_Line15

/* 外部按键3 */
#define Extern_KEY3_PORT            	GPIOC   
#define Extern_KEY3_PIN            	    GPIO_Pin_11                                    
#define Extern_KEY3_EXTI_PORTSOURCE   	GPIO_PortSourceGPIOC
#define Extern_KEY3_EXTI_PINSOURCE    	GPIO_PinSource11
#define Extern_KEY3_EXTI_LINE        	EXTI_Line11

/* 外部按键4 */
#define Extern_KEY4_PORT                GPIOC
#define Extern_KEY4_PIN                 GPIO_Pin_12     
#define Extern_KEY4_EXTI_PORTSOURCE   	GPIO_PortSourceGPIOC
#define Extern_KEY4_EXTI_PINSOURCE    	GPIO_PinSource12
#define Extern_KEY4_EXTI_LINE        	EXTI_Line12

/* --- 1、2、3、4按键共用中断服务程序--- */
#define Extern_KEY_EXTI_IRQ     	    EXTI15_10_IRQn
#define Extern_KEY_IRQHandler  		    EXTI15_10_IRQHandler

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);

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
extern void Extern_Key_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void Extern_Key_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void Extern_Key_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void Extern_Key_eventConfigure(void);
//
/*******************************************/


#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition

