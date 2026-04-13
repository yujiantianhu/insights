/*--------------------------------------------------------------------------*/
/* the includes */
#include "app.h"

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */

/*--------------------------------------------------------------------------*/
/* the functions */

int main(void)
{
	/*!< 1. System runtime environment */
	User_System_pinConfigure();
	User_System_functionConfigure();
	User_System_eventConfigure();
	User_System_initial();
	
	/*!< 2. Module */
	/*!< 2.1 LED_GPIO */
	LED_GPIO_pinConfigure();
	LED_GPIO_functionConfigure();
	LED_GPIO_eventConfigure();
	LED_GPIO_initial();
	/*!< 2.2 MY_USART */
	MY_USART_pinConfigure();
	MY_USART_functionConfigure();
	MY_USART_eventConfigure();
	MY_USART_initial();
	
	/*!< 3. Peripheral */
	/*!< 3.1 SPI_LCD */
	User_LCD_pinConfigure();
	User_LCD_functionConfigure();
	User_LCD_eventConfigure();
	User_LCD_initial();
	/*!< 3.2 ZigBee */
	ZigBee_pinConfigure();
	ZigBee_functionConfigure();
	ZigBee_eventConfigure();
	ZigBee_initial();
	/*!< 3.3 TP_LCD */
	Touch_LCD_pinConfigure();
	Touch_LCD_functionConfigure();
	Touch_LCD_eventConfigure();
	Touch_LCD_initial();
	/*!< 3.4 Extern_Key */
	Extern_Key_pinConfigure();
	Extern_Key_functionConfigure();
	Extern_Key_eventConfigure();
	Extern_Key_initial();
	
	/*!< 4. Initial */
	
	/*!< main function */	
#if RTOS_MultiThreading_Enable
	OS_ThreadStart();
#else
	while(True)
	{
		//Float_LED();
		//QDTFT_Test_Demo();
		//Touch_Test();
		//USART_PutString();
		//Touch_test();
		//ZigBee_Test();
		//ZigBee_ReTest();
	}
#endif
}

