/*--------------------------------------------------------------------------*/
/* the includes */
#include "GPIO.h"

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */

/*--------------------------------------------------------------------------*/
/* the functions */

// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
void LED_GPIO_initial(void)
{
	/*LED1 set high bits*/
	GPIO_SetBits(LED1_GPIO_PORT,LED1_GPIO_PIN);
	
	/*LED2 set high bits*/
	GPIO_SetBits(LED2_GPIO_PORT,LED2_GPIO_PIN);
}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
void LED_GPIO_pinConfigure(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	
	/*!< LED1 initial */
	/*set gpio pin */
	GPIO_InitStructure.GPIO_Pin = LED1_GPIO_PIN;	
	/*set io mode */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	/*speed */
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	/*pupd */
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	/*initial */
	GPIO_Init(LED1_GPIO_PORT, &GPIO_InitStructure);
	
	/*!< LED2 initial */
	/*set gpio pin */
	GPIO_InitStructure.GPIO_Pin = LED2_GPIO_PIN;	
	/*set io mode */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	/*speed */
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	/*pupd */
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	/*initial */
	GPIO_Init(LED2_GPIO_PORT, &GPIO_InitStructure);
	
	/*!< LED3 initial */
	/*set gpio pin */
	GPIO_InitStructure.GPIO_Pin = LED3_GPIO_PIN;	
	/*set io mode */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	/*speed */
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	/*pupd */
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	/*initial */
	GPIO_Init(LED3_GPIO_PORT, &GPIO_InitStructure);
	
	/*!< LED4 initial */
	/*set gpio pin */
	GPIO_InitStructure.GPIO_Pin = LED4_GPIO_PIN;	
	/*set io mode */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	/*speed */
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	/*pupd */
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	/*initial */
	GPIO_Init(LED4_GPIO_PORT, &GPIO_InitStructure);
	
	/*!< LED5 initial */
	/*set gpio pin */
	GPIO_InitStructure.GPIO_Pin = LED5_GPIO_PIN;	
	/*set io mode */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	/*speed */
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	/*pupd */
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	/*initial */
	GPIO_Init(LED5_GPIO_PORT, &GPIO_InitStructure);
}

// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
void LED_GPIO_functionConfigure(void)
{

}

// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
void LED_GPIO_eventConfigure(void)
{
	
}

// **************************************************************************
// the API functions
//! \brief     LED ON
//! \param[in] led
//! \param[out] None
/*
void example(void)
{
}
*/

// end of file
