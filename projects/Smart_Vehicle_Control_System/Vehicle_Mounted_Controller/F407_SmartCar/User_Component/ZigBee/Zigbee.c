/*--------------------------------------------------------------------------*/
/* the includes */
#include "Zigbee.h"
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
void USART_ZigBee_initial(void)
{
	/* 使能串口 */
	USART_Cmd(USARTx_ZigBee, ENABLE);
}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
void USART_ZigBee_pinConfigure(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	/* 引脚复用，连接 PXx 到 USARTx_Tx*/
	GPIO_PinAFConfig(USARTx_ZigBee_RX_GPIO_PORT,USARTx_ZigBee_RX_SOURCE,USARTx_ZigBee_RX_AF);
	/* 引脚复用，连接 PXx 到 USARTx__Rx*/
	GPIO_PinAFConfig(USARTx_ZigBee_TX_GPIO_PORT,USARTx_ZigBee_TX_SOURCE,USARTx_ZigBee_TX_AF);
	
	/* GPIO初始化 */
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;  
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	/* 配置Tx、Rx引脚为复用功能  */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	
	/* 配置Tx引脚  */
	GPIO_InitStructure.GPIO_Pin =  USARTx_ZigBee_TX_PIN  ;  
	GPIO_Init(USARTx_ZigBee_TX_GPIO_PORT, &GPIO_InitStructure);

	/* 配置Rx引脚 */
	GPIO_InitStructure.GPIO_Pin =  USARTx_ZigBee_RX_PIN;
	GPIO_Init(USARTx_ZigBee_RX_GPIO_PORT, &GPIO_InitStructure);
}

// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
void USART_ZigBee_functionConfigure(void)
{
	USART_InitTypeDef USART_InitStructure;

	/* 配置串DEBUG_USART 模式 */
	/* 波特率设置：DEBUG_USART_BAUDRATE */
	USART_InitStructure.USART_BaudRate = USARTx_ZigBee_BAUDRATE;
	/* 字长(数据位+校验位)：8 */
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;	
	/* 停止位：1个停止位 */
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	/* 校验位选择：偶校验 */  
	USART_InitStructure.USART_Parity = USART_Parity_No;
	/* 硬件流控制：不使用硬件流 */
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	/* USART模式控制：同时使能接收和发送 */
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	/* 完成USART初始化配置 */
	USART_Init(USARTx_ZigBee, &USART_InitStructure); 
}

// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
void USART_ZigBee_eventConfigure(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;

	/* 嵌套向量中断控制器组选择 */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	/* 配置USART为中断源 */
	NVIC_InitStructure.NVIC_IRQChannel = USARTx_ZigBee_IRQ;
	/* 抢断优先级为1 */
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	/* 子优先级为1 */
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	/* 使能中断 */
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	/* 初始化配置NVIC */
	NVIC_Init(&NVIC_InitStructure);	
	
	/* 使能串口接收中断 */
	USART_ITConfig(USARTx_ZigBee, USART_IT_RXNE, ENABLE);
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

//! \brief     Usart_ReceiveNonBlocking
//! \param[in] USART_ReceiveData
//! \param[out] None
/*-------------------------------------------------------------------------------------------------
接收字符串时会存在一个问题，我们通过上位机给芯片发送数据，每个字符串或字符后面都是不带转义字符的。
接收到数据后，芯片不能确定已经全部接受完，它还会继续等待接收----这给我们的数据处理带来了麻烦。
比如，我们在上位机上发送字符串"I love fzu"，芯片接收完了最后一个字符'u'，陷入了等待，但它没有等到
'\0'，于是它空等循环，后面的任务也就轮不到执行了。所以，我们必须想方设法人为地在字符串接受完之后加
上结束符'\0'。
-------------------------------------------------------------------------------------------------*/
/*---------------  接收字符串 -------------------*/ // 缺少将数组清0的代码
void Usart_ReceiveNonBlocking(USART_TypeDef * pUSARTx, uint8_t *ResBuf, uint16_t count)
{
	uint8_t k=0;
	do
	{
		*(ResBuf + k) = Usart_ReceiveByte(pUSARTx); /* 若接收数据时被挂起，可能会错失'#",从而卡在此处 */
		k++;
	}while(k < count);
}

//! \brief     Usart_ReceiveNonBlocking
//! \param[in] USART_ReceiveData
//! \param[out] None
void Usart_SendMoreBytes(USART_TypeDef *pUSARTx, uint8_t Byte1, uint8_t Byte2)
{
	Usart_SendByte(USARTx_ZigBee, Byte1);
	Usart_SendByte(USARTx_ZigBee, Byte2);
}

// end of file
