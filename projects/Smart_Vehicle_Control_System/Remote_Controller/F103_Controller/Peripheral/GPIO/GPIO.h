#ifndef __GPIO_H
#define __GPIO_H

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

//ÂÌµÆ
#define LED1_GPIO_PORT            GPIOA   
#define LED1_GPIO_PIN             GPIO_Pin_8                                    

//ºìµÆ
#define LED2_GPIO_PORT            GPIOD
#define LED2_GPIO_PIN             GPIO_Pin_2      

#define	BLUE_LED_SET			  LED1_GPIO_PORT->BRR = LED1_GPIO_PIN
#define BLUE_LED_CLR			  LED1_GPIO_PORT->BSRR = LED1_GPIO_PIN

#define	RED_LED_SET			      LED2_GPIO_PORT->BRR = LED2_GPIO_PIN
#define RED_LED_CLR				  LED2_GPIO_PORT->BSRR = LED2_GPIO_PIN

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
extern void LED_GPIO_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void LED_GPIO_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void LED_GPIO_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void LED_GPIO_eventConfigure(void);
//
/*******************************************/


#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition

