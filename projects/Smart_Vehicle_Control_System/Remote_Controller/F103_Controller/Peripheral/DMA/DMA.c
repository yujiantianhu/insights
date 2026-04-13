// **************************************************************************
// the includes
#include "DMA.h"

// **************************************************************************
// the defines

// **************************************************************************
// the globals

// **************************************************************************
// the functions

//! \brief     User_System module initial
//! \param[in] None
//! \param[out] None
void MY_DMA_initial(void)
{

}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     User_System Pin configure
//! \param[in] None
//! \param[out] None
void MY_DMA_pinConfigure(void)
{

}

// (2.2) module function configure
//! \brief     User_System function configure
//! \param[in] None
//! \param[out] None
void MY_DMA_functionConfigure(void)
{
	DMA_InitTypeDef DMA_InitStructure;
	
	//将DMA的通道1寄存器重设为缺省值
    DMA_DeInit(DMA_Channelx);  
	//DMA1_MEM_LEN=cndtr;
	//DMA外设ADC基地址
	DMA_InitStructure.DMA_PeripheralBaseAddr = DMA_Base_Address; 
	//数据传输方向，从内存读取发送到外设
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;  
	//外设地址寄存器不变
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;  
	//内存地址寄存器递增
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;  
	//数据宽度为8位
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte; 
	//数据宽度为8位
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte; 
	//工作在正常缓存模式
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;  
	//DMA通道 x拥有中优先级 
	DMA_InitStructure.DMA_Priority = DMA_Priority_Medium; 
	//DMA通道x没有设置为内存到内存传输
	DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;  
	//根据DMA_InitStruct中指定的参数初始化DMA的通道USART1_Tx_DMA_Channel所标识的寄存器
	DMA_Init(DMA_Channelx, &DMA_InitStructure);  
}

// (2.3) module Event configure
//! \brief     User_System Event configure
//! \param[in] None
//! \param[out] None
void MY_DMA_eventConfigure(void)
{

}
                      
// **************************************************************************
// the API functions
//! \brief     Delay
//! \param[in] None
//! \param[out] None
//开启一次DMA传输
void MYDMA_Enable(DMA_Channel_TypeDef*DMA_CHx, uint32_t cmar, uint16_t cndtr)
{ 
	//关闭USART1 TX DMA1 所指示的通道  
	DMA_Cmd(DMA_CHx, DISABLE);  
	DMA_CHx->CMAR = cmar;
	DMA_CHx->CNDTR = cndtr;
	//使能USART1 TX DMA1 所指示的通道 
 	DMA_Cmd(DMA_CHx, ENABLE); 
}	  

// end of file
