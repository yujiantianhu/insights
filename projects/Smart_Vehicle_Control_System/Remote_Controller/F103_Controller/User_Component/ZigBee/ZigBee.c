// **************************************************************************
// the includes
#include "ZigBee.h"
#include "USART.h"

// **************************************************************************
// the defines

// **************************************************************************
// the globals
uint8_t ZigBee_Rx_Buf[DMA_ZigBee_RBUFF_Size] = {0};

// **************************************************************************
// the functions

//! \brief     User_System module initial
//! \param[in] None
//! \param[out] None
void ZigBee_initial(void)
{

}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     User_System Pin configure
//! \param[in] None
//! \param[out] None
void ZigBee_pinConfigure(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	// 将USART Tx的GPIO配置为推挽复用模式
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = ZigBee_USART_TX_GPIO_PIN;
	GPIO_Init(ZigBee_USART_TX_GPIO_PORT, &GPIO_InitStructure);

	// 将USART Rx的GPIO配置为浮空输入模式
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = ZigBee_USART_RX_GPIO_PIN;
	GPIO_Init(ZigBee_USART_RX_GPIO_PORT, &GPIO_InitStructure);
}

// (2.2) module function configure
//! \brief     User_System function configure
//! \param[in] None
//! \param[out] None
void ZigBee_functionConfigure(void)
{
	USART_InitTypeDef USART_InitStructure;
	
	// 配置串口的工作参数
	// 配置波特率
	USART_InitStructure.USART_BaudRate = ZigBee_USART_BaudRate;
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
	USART_Init(ZigBee_USARTx, &USART_InitStructure);

#if	ZigBee_USE_DMA
	DMA_InitTypeDef DMA_InitStructure;
	
	//将DMA的通道1寄存器重设为缺省值
	DMA_DeInit(DMA_ZigBee_Channel_x);  
	//DMA1_MEM_LEN=cndtr;
	//DMA外设ADC基地址
	DMA_InitStructure.DMA_PeripheralBaseAddr = DMA_ZigBee_Base_Addr; 
	// 内存地址(要传输的变量的指针)
	DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)ZigBee_Rx_Buf;
	// 数据传输方向，从外设读取到内存，用于接收	
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
	//数据传输方向，从内存读取发送到外设，用于双向传输
	//DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST; 
	// 传输大小	
	DMA_InitStructure.DMA_BufferSize = DMA_ZigBee_RBUFF_Size;
	//外设地址寄存器不变
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;  
	//内存地址寄存器递增
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;  
	//外设数据单位，数据宽度为8位
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte; 
	//内存数据单位，数据宽度为8位
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte; 
	//工作在正常缓存模式
	DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;	/* 循环模式 */
	//DMA_InitStructure.DMA_Mode = DMA_Mode_Normal; /* 单次模式 */
	//DMA通道 x拥有中优先级 
	DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh; 	/* 优先级：very high */
	//DMA_InitStructure.DMA_Priority = DMA_Priority_Medium; 
	//DMA通道x没有设置为内存到内存传输
	DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;  
	//根据DMA_InitStruct中指定的参数初始化DMA的通道USART2_Tx_DMA_Channel所标识的寄存器
	DMA_Init(DMA_ZigBee_Channel_x, &DMA_InitStructure);  
#endif
}

// (2.3) module Event configure
//! \brief     User_System Event configure
//! \param[in] None
//! \param[out] None
void ZigBee_eventConfigure(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;

	/* 嵌套向量中断控制器组选择 */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	/* 配置USART为中断源 */
	NVIC_InitStructure.NVIC_IRQChannel = ZigBee_USARTx_IRQ;
	/* 抢断优先级*/
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	/* 子优先级 */
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	/* 使能中断 */
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	/* 初始化配置NVIC */
	NVIC_Init(&NVIC_InitStructure);	
	
	// 开启 串口空闲IDEL 中断
	USART_ITConfig(ZigBee_USARTx, USART_IT_IDLE, ENABLE);  
	
#if	ZigBee_USE_DMA
	// 清除DMA所有标志
    DMA_ClearFlag(DMA_ZigBee_FLAG_GLx);
    DMA_ITConfig(DMA_ZigBee_Channel_x, DMA_IT_TE, ENABLE);
	// 使能DMA
	DMA_Cmd(DMA_ZigBee_Channel_x, ENABLE);
	// 开启串口DMA接收
	USART_DMACmd(ZigBee_USARTx, USART_DMAReq_Rx, ENABLE); 
#endif

	// 使能串口
	USART_Cmd(ZigBee_USARTx, ENABLE);
}
                      
// **************************************************************************
// the API functions
//! \brief     Delay
//! \param[in] None
//! \param[out] None

//! \brief     Usart_ReceiveNonBlocking
//! \param[in] led
//! \param[out] None
/* 注意，由于接收到的数组数据长短不一，可能前面接收到的是12345，后面接收到的就只是123，那45没有被新数据覆盖，
就会错误地保留下来，造成数据打印错误。故，要么每次都清空一次数组，要么附加结束符，且要求打印数据时遇到结束符
必须停止打印 */
void Usart_ReceiveNonBlocking(USART_TypeDef * pUSARTx, uint8_t *ResBuf)
{
	unsigned int k=0;
//	memset(ReceiveBuf, 0, sizeof(ReceiveBuf));
	do
	{
		*(ResBuf + k) = Usart_ReceiveByte(pUSARTx); /* 若接收数据时被挂起，可能会错失'#",从而卡在此处 */
		k++;
	}while(*(ResBuf + k - 1) != '\0');
}

//! \brief     DMA_ZigBee_ReceiveEnable
//! \param[in] DMA
//! \param[out] None
void DMA_ZigBee_ReceiveEnable(void)
{
#if	ZigBee_USE_DMA
	arraydata_Assign(ZigBee_Rx_Buf, 0, DMA_ZigBee_RBUFF_Size);/* 清零 */
	
	DMA_Cmd(DMA_ZigBee_Channel_x, ENABLE); 
	// 使能接收
	ZigBee_USARTx->CR1 |= (1 << 2);
#endif
}

//! \brief     DMA_ZigBee_ReceiveBuff
//! \param[in] DMA
//! \param[out] None
void DMA_ZigBee_ReceiveBuff(void)
{
#if	ZigBee_USE_DMA
	// 失能接收
	ZigBee_USARTx->CR1 &= ~(1 << 2);
	// 关闭DMA ，防止干扰
	DMA_Cmd(DMA_ZigBee_Channel_x, DISABLE);  
	// 清DMA标志位
	DMA_ClearFlag(DMA_ZigBee_FLAG_GLx);          
	// 重新赋值计数值，必须大于等于最大可能接收到的数据帧数目
	DMA_ZigBee_Channel_x->CNDTR = DMA_ZigBee_RBUFF_Size;    
	/* 可以等数据处理完毕之后，再开启DMA，这样可以避免因数据发送过快造成的覆盖 */
	//DMA_ZigBee_ReceiveEnable();
	//DMA_Cmd(DMA_ZigBee_Channel_x, ENABLE);       
    // 给出二值信号量 ，发送接收到新数据标志，供前台程序查询
    //rt_sem_release(test_sem);  
	
/* 
    DMA 开启，等待数据。注意，如果中断发送数据帧的速率很快，MCU来不及处理此次接收到的数据，
    中断又发来数据的话，这里不能开启，否则数据会被覆盖。有2种方式解决：

    1. 在重新开启接收DMA通道之前，将ZigBee_Rx_Buf缓冲区里面的数据复制到另外一个数组中，
    然后再开启DMA，然后马上处理复制出来的数据。

    2. 建立双缓冲，在ZigBee_functionConfigure函数中，重新配置DMA_MemoryBaseAddr 的缓冲区地址，
    那么下次接收到的数据就会保存到新的缓冲区中，不至于被覆盖。
 */
#endif
 	
	//DMA_ITConfig(DMA_ZigBee_Channel_x, DMA_IT_TC, ENABLE);
	//DMA_ITConfig(DMA_ZigBee_Channel_x, DMA_IT_TE, ENABLE);	
}


// end of file
