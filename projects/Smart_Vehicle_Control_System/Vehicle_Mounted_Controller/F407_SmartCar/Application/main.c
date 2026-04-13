/*--------------------------------------------------------------------------*/
/* the includes */
#include "app.h"

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */

/*--------------------------------------------------------------------------*/
/* the functions */

/*--------------------------------------------------------------------------*/
/* main */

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
	/*!< 2.2 My_USART */
	My_USART_pinConfigure();
	My_USART_functionConfigure();
	My_USART_eventConfigure();
	My_USART_initial();
	
	/*!< 3. Peripheral */
	/*!< 3.1 FSMC_LCD */
	User_LCD_pinConfigure();
	User_LCD_functionConfigure();
	User_LCD_eventConfigure();
	User_LCD_initial();
	/*!< 3.2 PWM_Motor */
	PWM_Motor_pinConfigure();
	PWM_Motor_functionConfigure();
	PWM_Motor_eventConfigure();
	PWM_Motor_initial();
	/*!< 3.3 USART_ZigBee */
	USART_ZigBee_pinConfigure();
	USART_ZigBee_functionConfigure();
	USART_ZigBee_eventConfigure();
	USART_ZigBee_initial();
	/*!< 3.4 USART_GPS_BDS */
	USART_GPS_BDS_pinConfigure();
	USART_GPS_BDS_functionConfigure();
	USART_GPS_BDS_eventConfigure();
	USART_GPS_BDS_initial();
	/*!< 3.5 DS18B20 */
	DS18B20_pinConfigure();
	DS18B20_functionConfigure();
	DS18B20_eventConfigure();
	DS18B20_initial();
	/*!< 3.6 TP_LCD */
	Touch_LCD_pinConfigure();
	Touch_LCD_functionConfigure();
	Touch_LCD_eventConfigure();
	Touch_LCD_initial();
	/*!< 3.7 Avoid_Obstacle */
	Avoid_Obs_pinConfigure();
	Avoid_Obs_functionConfigure();
	Avoid_Obs_eventConfigure();
	Avoid_Obs_initial();
	/*!< 3.8 Measure_Velocity */
	Measure_pinConfigure();
	Measure_functionConfigure();
	Measure_eventConfigure();
	Measure_initial();
	
#if RTOS_MultiThreading_Enable
	OS_ThreadStart();	
#else	
	/*!< main LOOP */
	while(True)
	{
		//Float_LED();
 		//Display_Color();
		//PWM_LED();
		//TX_RX_Test();
		//USART_PutString();
		//USART_GPS_SendString();
		//Pid_Motor();
		//Display_Arry_test();
		//DS18B20_Test();
		//Touch_test();
		//Motor_Control_Test();
		TIM_CAP_Test();
		//Measure_Motor_Speed();
		//PID_CloseLoop_System();
	}
#endif
}


//end of main
