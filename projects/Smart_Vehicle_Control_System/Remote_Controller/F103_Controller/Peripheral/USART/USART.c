// **************************************************************************
// the includes
#include "USART.h"

// **************************************************************************
// the defines

// **************************************************************************
// the globals

// **************************************************************************
// the functions

//! \brief     User_System module initial
//! \param[in] None
//! \param[out] None
void MY_USART_initial(void)
{

}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     User_System Pin configure
//! \param[in] None
//! \param[out] None
void MY_USART_pinConfigure(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	// 将USART Tx的GPIO配置为推挽复用模式
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = Debug_USART_TX_GPIO_PIN;
	GPIO_Init(Debug_USART_TX_GPIO_PORT, &GPIO_InitStructure);

	// 将USART Rx的GPIO配置为浮空输入模式
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = Debug_USART_RX_GPIO_PIN;
	GPIO_Init(Debug_USART_RX_GPIO_PORT, &GPIO_InitStructure);
}

// (2.2) module function configure
//! \brief     User_System function configure
//! \param[in] None
//! \param[out] None
void MY_USART_functionConfigure(void)
{
	USART_InitTypeDef USART_InitStructure;
	
	// 配置串口的工作参数
	// 配置波特率
	USART_InitStructure.USART_BaudRate = Debug_USART_BaudRate;
	// 配置 针数据字长
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	// 配置停止位
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	// 配置校验位
	USART_InitStructure.USART_Parity = USART_Parity_No ;
	// 配置硬件流控制
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	// 配置工作模式，收发一起
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	// 完成串口的初始化配置
	USART_Init(Debug_USARTx, &USART_InitStructure);
	
	// 使能串口
	USART_Cmd(Debug_USARTx, ENABLE);
}

// (2.3) module Event configure
//! \brief     User_System Event configure
//! \param[in] None
//! \param[out] None
void MY_USART_eventConfigure(void)
{

}
                      
// **************************************************************************
// the API functions
//! \brief     Delay
//! \param[in] None
//! \param[out] None
//! \brief     Usart_SendByte
//! \param[in] led
//! \param[out] None
/*****************  发送一个字符 **********************/
void Usart_SendByte(USART_TypeDef * pUSARTx, uint8_t ch)
{
	/* 发送一个字节数据到USART */
	USART_SendData(pUSARTx, ch);
		
	/* 等待发送数据寄存器为空 */
	while(USART_GetFlagStatus(pUSARTx, USART_FLAG_TC) == RESET);	
}

//! \brief     Usart_SendString
//! \param[in] led
//! \param[out] None
/*****************  发送字符串 **********************/
void Usart_SendString(USART_TypeDef * pUSARTx, uint8_t *str)
{
	unsigned int k = 0;
	do 
	{
		Usart_SendByte(pUSARTx, *(str + k));
		k ++;
	} while(*(str + k - 1) != '\0');

	/* 等待发送完成 */
	while(USART_GetFlagStatus(pUSARTx, USART_FLAG_TC) == RESET);
}

//! \brief     Usart_SendHalfWord
//! \param[in] led
//! \param[out] None
/*****************  发送一个16位数 **********************/
void Usart_SendHalfWord( USART_TypeDef * pUSARTx, uint16_t ch)
{
	uint8_t temp_h, temp_l;
	
	/* 取出高八位 */
	temp_h = (ch & 0XFF00) >> 8;
	/* 取出低八位 */
	temp_l = ch & 0XFF;
	
	/* 发送高八位 */
	USART_SendData(pUSARTx, temp_h);	
	while(USART_GetFlagStatus(pUSARTx, USART_FLAG_TXE) == RESET);
	
	/* 发送低八位 */
	USART_SendData(pUSARTx,temp_l);	
	while(USART_GetFlagStatus(pUSARTx, USART_FLAG_TXE) == RESET);	
}

//! \brief     Usart_ReceiveByte
//! \param[in] led
//! \param[out] None
//USART_GetITStatus(USART1, USART_IT_RXNE) != RESET
/*****************  接收一个字符 **********************/
uint16_t Usart_ReceiveByte(USART_TypeDef * pUSARTx)
{
	uint16_t ReceiveByte = 0;
	/* 等待接收数据寄存器为空 */
	while(USART_GetFlagStatus(pUSARTx, USART_FLAG_RXNE) == RESET);	
	/* 接收一个字节数据到USART */
	ReceiveByte = USART_ReceiveData(pUSARTx);
	
	return ReceiveByte;
}

//! \brief     fputc
//! \param[in] fputc
//! \param[out] None
//printf("\r\n Printf:xxx \r\n");	
///重定向c库函数printf到串口，重定向后可使用printf函数
int fputc(int ch, FILE *f)
{
	/* 发送一个字节数据到串口 */
	USART_SendData(Debug_USARTx, (uint8_t) ch);
	
	/* 等待发送完毕 */
	while(USART_GetFlagStatus(Debug_USARTx, USART_FLAG_TXE) == RESET);		

	return (ch);
}

//! \brief     fgetc
//! \param[in] fgetc
//! \param[out] None
///重定向c库函数scanf到串口，重写向后可使用scanf、getchar等函数
int fgetc(FILE *f)
{
	/* 等待串口输入数据 */
	while(USART_GetFlagStatus(Debug_USARTx, USART_FLAG_RXNE) == RESET);

	return (int)USART_ReceiveData(Debug_USARTx);
}

// end of file
