//#############################################################################
//
//! \file  Application\Isr.c
//!
//! \brief  Interrupt Service Routine
//
//  Author:			yang yujun
//  Group:          ARM Cotex-M3
//  Target Device:  STM32F103RCT

// **************************************************************************
// the includes
#include "isr.h"

// **************************************************************************
// the defines

// **************************************************************************
// the globals
/* 外部定义信号量控制块 */
//extern rt_sem_t test_sem;
extern uint8_t idle_flag;
extern ShowParameterTypedef vehicle_value;

// **************************************************************************
// the functions

//interrupt void isr(void)
//{
//
//    // Acknowledge this interrupt to get more from group 1
//    PIE_clearInt(myPie, PIE_GroupNumber_1);
//
//}

//! \brief     Interrupt Service Routine
//! \param[in] None
//! \param[out] None
void Extern_KEY_IRQHandler(void)
{
	if(EXTI_GetITStatus(Extern_KEY1_EXTI_LINE) != RESET) 
	{	
		vehicle_value.Control_Mode = Motor_Start;
		
		/* 清除中断标志位 */
		EXTI_ClearITPendingBit(Extern_KEY1_EXTI_LINE);     
	}  	
	
	else if(EXTI_GetITStatus(Extern_KEY2_EXTI_LINE) != RESET)
	{
		vehicle_value.Control_Mode = Trumpet;
		
		/* 清除中断标志位 */
		EXTI_ClearITPendingBit(Extern_KEY2_EXTI_LINE);   
	}
	
	else if(EXTI_GetITStatus(Extern_KEY3_EXTI_LINE) != RESET) 
	{	
		vehicle_value.Control_Mode = Motor_Pause;
		
		/* 清除中断标志位 */
		EXTI_ClearITPendingBit(Extern_KEY3_EXTI_LINE);     
	}  	
	
	else if(EXTI_GetITStatus(Extern_KEY4_EXTI_LINE) != RESET)
	{
		vehicle_value.Control_Mode = Motor_Quit;
		
		/* 清除中断标志位 */
		EXTI_ClearITPendingBit(Extern_KEY4_EXTI_LINE);   
	}	
}

//! \brief     Interrupt Service Routine
//! \param[in] None
//! \param[out] None
void ZigBee_USARTx_IRQHandler(void)
{	
	if(USART_GetITStatus(ZigBee_USARTx, USART_IT_IDLE) != RESET)
	{				
		DMA_ZigBee_ReceiveBuff();		
		idle_flag = 1;
	}
	
	/* 清除中断标志位 */
	USART_ClearITPendingBit(ZigBee_USARTx, USART_IT_IDLE);
	USART_ReceiveData(ZigBee_USARTx); 
}	

// end of file
