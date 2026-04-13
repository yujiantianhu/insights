/*--------------------------------------------------------------------------*/
/* the includes */
#include "USART.h"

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
void My_USART_initial(void)
{

}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
void My_USART_pinConfigure(void)
{

}

// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
void My_USART_functionConfigure(void)
{

}

// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
void My_USART_eventConfigure(void)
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

//! \brief     Usart_SendByte
//! \param[in] led
//! \param[out] None
/*****************  发送一个字符 **********************/
void Usart_SendByte( USART_TypeDef * pUSARTx, uint8_t ch)
{
	/* 发送一个字节数据到USART */
	USART_SendData(pUSARTx,ch);
		
	/* 等待发送数据寄存器为空 */
	while (USART_GetFlagStatus(pUSARTx, USART_FLAG_TXE) == RESET);	
}

//! \brief     Usart_SendString
//! \param[in] led
//! \param[out] None
/*****************  发送字符串 **********************/
void Usart_SendString(USART_TypeDef * pUSARTx, uint8_t *str)
{
	uint8_t k=0;
	do 
	{
		Usart_SendByte(pUSARTx, *(str + k));
		k++;
	} while(*(str + k - 1)!='\0');

	/* 等待发送完成 */
	while(USART_GetFlagStatus(pUSARTx,USART_FLAG_TC) == RESET)
	{}
}

//! \brief     Usart_SendHalfWord
//! \param[in] led
//! \param[out] None
/*****************  发送一个16位数 **********************/
void Usart_SendHalfWord(USART_TypeDef * pUSARTx, uint16_t ch)
{
	uint8_t temp_h, temp_l;
	
	/* 取出高八位 */
	temp_h = (ch & 0XFF00) >> 8;
	/* 取出低八位 */
	temp_l = ch & 0XFF;
	
	/* 发送高八位 */
	USART_SendData(pUSARTx,temp_h);	
	while (USART_GetFlagStatus(pUSARTx, USART_FLAG_TXE) == RESET);
	
	/* 发送低八位 */
	USART_SendData(pUSARTx,temp_l);	
	while (USART_GetFlagStatus(pUSARTx, USART_FLAG_TXE) == RESET);	
}

//! \brief     Usart_ReceiveByte
//! \param[in] led
//! \param[out] None
//USART_GetITStatus(USART1, USART_IT_RXNE) != RESET
/*****************  接收一个字符 **********************/
uint16_t Usart_ReceiveByte(USART_TypeDef * pUSARTx)
{
	uint16_t ReceiveByte=0;
	/* 等待接收数据寄存器为空 */
	while (USART_GetFlagStatus(pUSARTx, USART_FLAG_RXNE) == RESET);	
	/* 接收一个字节数据到USART */
	ReceiveByte = USART_ReceiveData(pUSARTx);
	
	return ReceiveByte;
}

// end of file
