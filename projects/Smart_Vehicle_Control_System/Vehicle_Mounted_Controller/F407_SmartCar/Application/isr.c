//#############################################################################
//
//! \file  Application\Isr.c
//!
//! \brief  Interrupt Service Routine
//
//  Author:			yang yujun
//  Group:          ARM Cotex-M4
//  Target Device:  STM32F407Vet

// **************************************************************************
// the includes
#include "isr.h"

// **************************************************************************
// the defines

// **************************************************************************
// the globals
/* 外部定义信号量控制块 */
//extern rt_sem_t test_sem;
extern uint8_t DMA_RX_FLAG;
extern uint8_t vehicle_dir;
extern uint8_t transfer_dir;
extern uint8_t Light_Switch;
extern uint8_t Trumprt_Switch;
uint16_t cap_temp1, cap_temp2;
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
void Measure_TIMx_IRQHandler(void)
{
	if(TIM_GetITStatus(Measure_TIMx, TIM_IT_Update) != RESET)
	{
		if(Measure_Time.timeout1 < 10)
			Measure_Time.timeout1 ++;	
		if(Measure_Time.timeout2 < 10)
			Measure_Time.timeout2 ++;				
	}
	
	TIM_ClearITPendingBit(Measure_TIMx, TIM_IT_Update); //清除中断标志位
}

//! \brief     Interrupt Service Routine
//! \param[in] None
//! \param[out] None
void Measure_Left_TIMx_IRQHandler(void)
{
	static uint16_t initial_time1 = 0;
	
	if(TIM_GetITStatus(Measure_Left_TIMx, TIM_IT_Update) != RESET)
	{
		Measure_Time.timer_cnt1 = Measure_TIMx->CNT;
		
		if(Measure_Time.timeout1 > 1)											/* 计数溢出2次，形如2000->9999->0->9999->0->1000,共计1.9s */
		{
			if((initial_time1 < 2000) || (Measure_Time.timeout1 > 2))
			{
				Measure_Time.timer_sum1 = 0;
			}
			else
			{
				Measure_Time.timer_sum1 = Measure_Time.timer_cnt1 + (Measure_TIMx_CHx_Period + 1 - initial_time1);
				Measure_Time.timer_sum1 += Measure_TIMx_CHx_Period + 1;
			}
			Measure_Time.timeout1 = 0;
		}
		else if(Measure_Time.timeout1 > 0)										/* 计数溢出1次，如第一次读到995，第二次读到5，那肯定不能用5减995了 */
		{
			Measure_Time.timer_sum1 = Measure_Time.timer_cnt1 + (Measure_TIMx_CHx_Period + 1 - initial_time1);
			Measure_Time.timeout1 = 0;
		}
		else
		{
			Measure_Time.timer_sum1 = Measure_Time.timer_cnt1 - initial_time1;	/* 计数每增加10次，即1ms，增加10000次，即1s */
		}
		
		initial_time1 = Measure_Time.timer_cnt1;								/* 此语句要求initial_time1为全局或静态变量 */
	}
	
	TIM_ClearITPendingBit(Measure_Left_TIMx, TIM_IT_Update); //清除中断标志位	
}

//! \brief     Interrupt Service Routine
//! \param[in] None
//! \param[out] None
void Measure_Right_TIMx_IRQHandler(void)
{	
	static uint16_t initial_time2 = 0;
	
	if(TIM_GetITStatus(Measure_Right_TIMx, TIM_IT_Update) != RESET)
	{
		Measure_Time.timer_cnt2 = Measure_TIMx->CNT;
		
		if(Measure_Time.timeout2 > 1)											/* 计数溢出2次，形如2000->9999->0->9999->0->1000,共计1.9s */
		{
			if((initial_time2 < 2000) || (Measure_Time.timeout2 > 2))
			{
				Measure_Time.timer_sum2 = 0;
			}
			else
			{
				Measure_Time.timer_sum2 = Measure_Time.timer_cnt2 + (Measure_TIMx_CHx_Period + 1 - initial_time2);
				Measure_Time.timer_sum2 += Measure_TIMx_CHx_Period + 1;
			}
			Measure_Time.timeout2 = 0;
		}
		else if(Measure_Time.timeout2 > 0)										/* 计数溢出1次，如第一次读到995，第二次读到5，那肯定不能用5减995了 */
		{
			Measure_Time.timer_sum2 = Measure_Time.timer_cnt2 + (Measure_TIMx_CHx_Period + 1 - initial_time2);
			Measure_Time.timeout2 = 0;
		}
		else
		{
			Measure_Time.timer_sum2 = Measure_Time.timer_cnt2 - initial_time2;	/* 计数每增加10次，即1ms，增加10000次，即1s */
		}
		
		initial_time2 = Measure_Time.timer_cnt2;								/* 此语句要求initial_time2为全局或静态变量 */
	}
	
	TIM_ClearITPendingBit(Measure_Right_TIMx, TIM_IT_Update); //清除中断标志位
}

//! \brief     Interrupt Service Routine
//! \param[in] None
//! \param[out] None
void WAVE_TIMx_IRQHandler(void)
{ 		    
	static uint16_t cap_value1, cap_value2;
	static uint16_t cap_value3, cap_value4;
	static uint8_t cap_status1 = 0, cap_status2 = 0;

	if(TIM_GetITStatus(WAVE_CapEdge_TIMx, TIM_IT_CC1) != RESET)
	{
		if(cap_status1 == 0)
		{
			cap_status1 = 1;
			cap_value1 = WAVE_CapEdge_TIMx->CCR1;
			Forward_WAVE_TIMx_Polarity(WAVE_CapEdge_TIMx, TIM_ICPolarity_Falling);
		}
		else if(cap_status1 == 1)
		{
			cap_status1 = 0;
			cap_value2 = WAVE_CapEdge_TIMx->CCR1;
			Forward_WAVE_TIMx_Polarity(WAVE_CapEdge_TIMx, TIM_ICPolarity_Rising);
			cap_temp1 = cap_value2 - cap_value1;
		}
	}
	
	if(TIM_GetITStatus(WAVE_CapEdge_TIMx, TIM_IT_CC2) != RESET)
	{
		if(cap_status2 == 0)
		{
			cap_status2 = 1;
			cap_value3 = WAVE_CapEdge_TIMx->CCR2;		
		}
		else if(cap_status2 == 1)
		{
			cap_status2 = 0;
			cap_value4 = WAVE_CapEdge_TIMx->CCR2;
			cap_temp2 = cap_value4 - cap_value3;
		}
	}
	
	TIM_ClearITPendingBit(WAVE_CapEdge_TIMx, TIM_IT_CC1 | TIM_IT_Update); //清除中断标志位
	TIM_ClearITPendingBit(WAVE_CapEdge_TIMx, TIM_IT_CC2 | TIM_IT_Update); //清除中断标志位
}

//! \brief     Interrupt Service Routine
//! \param[in] None
//! \param[out] None
void USARTx_ZigBee_IRQHandler(void)
{
	static uint8_t receive_bits = 0;
	
	if(USART_GetITStatus(USARTx_ZigBee, USART_IT_RXNE) != RESET)
	{				
		receive_bits = USART_ReceiveData(USARTx_ZigBee);
		
		if(receive_bits != Trumpet)
		{
			transfer_dir = receive_bits;
			Trumprt_Switch = 0;
		}
		else
			Trumprt_Switch = receive_bits;
	}
	
	/* 清除标志位 */
	USART_ClearITPendingBit(USARTx_ZigBee, USART_IT_RXNE);
}	

//! \brief     Interrupt Service Routine
//! \param[in] None
//! \param[out] None
void DMAx_GPS_BDS_IRQHandler(void)
{		
	if(DMA_GetITStatus(USARTx_GPS_DMA_STREAM, USARTx_GPS_DMA_IT_TCIFx) != RESET)
	{		
		DMA_GPS_BDS_ReceiveBuff();   
		USART_ReceiveData(USARTx_GPS_BDS);
		DMA_RX_FLAG = 1;
	}	
	
	/* 清除标志位 */
	DMA_ClearITPendingBit(USARTx_GPS_DMA_STREAM, USARTx_GPS_DMA_IT_TCIFx);
}


// end of file
