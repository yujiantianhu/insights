/*--------------------------------------------------------------------------*/
/* the includes */
#include "Satellite.h"
#include "USART.h"

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */
uint8_t ReceiveSateBuf[20] = {0};
uint8_t ReceiveDMABuf[USARTx_GPS_DMA_RBUFF_Size] = {0};
/*--------------------------------------------------------------------------*/
/* the functions */

// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
void USART_GPS_BDS_initial(void)
{

}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
void USART_GPS_BDS_pinConfigure(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	/* 引脚复用，连接 PXx 到 USARTx_Tx*/
	GPIO_PinAFConfig(USARTx_GPS_BDS_RX_GPIO_PORT,USARTx_GPS_BDS_RX_SOURCE,USARTx_GPS_BDS_RX_AF);
	/* 引脚复用，连接 PXx 到 USARTx__Rx*/
	GPIO_PinAFConfig(USARTx_GPS_BDS_TX_GPIO_PORT,USARTx_GPS_BDS_TX_SOURCE,USARTx_GPS_BDS_TX_AF);
	
	/* GPIO初始化 */
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;  
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	/* 配置Tx、Rx引脚为复用功能  */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	
	/* 配置Tx引脚  */
	GPIO_InitStructure.GPIO_Pin =  USARTx_GPS_BDS_TX_PIN  ;  
	GPIO_Init(USARTx_GPS_BDS_TX_GPIO_PORT, &GPIO_InitStructure);

	/* 配置Rx引脚 */
	GPIO_InitStructure.GPIO_Pin =  USARTx_GPS_BDS_RX_PIN;
	GPIO_Init(USARTx_GPS_BDS_RX_GPIO_PORT, &GPIO_InitStructure);
}

// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
void USART_GPS_BDS_functionConfigure(void)
{
	USART_InitTypeDef USART_InitStructure;

	/* 配置串DEBUG_USART 模式 */
	/* 波特率设置：DEBUG_USART_BAUDRATE */
	USART_InitStructure.USART_BaudRate = USARTx_GPS_BDS_BAUDRATE;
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
	USART_Init(USARTx_GPS_BDS, &USART_InitStructure); 

#if	GPS_BDS_USE_DMA
	DMA_InitTypeDef DMA_InitStructure;
	
	//将DMA的通道1寄存器重设为缺省值
	DMA_DeInit(USARTx_GPS_DMA_STREAM);  
	DMA_InitStructure.DMA_Channel = USARTx_GPS_DMA_Channel_x;
	//DMA1_MEM_LEN=cndtr;
	//DMA外设ADC基地址
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)USARTx_GPS_DMA_Base_Addr; 
	// 内存地址(要传输的变量的指针)
	DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)ReceiveDMABuf;
	// 数据传输方向，从外设读取到内存，用于接收	
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;;
	//数据传输方向，从内存读取发送到外设，用于双向传输
	//DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST; 
	// 传输大小	
	DMA_InitStructure.DMA_BufferSize = USARTx_GPS_DMA_RBUFF_Size;
	//外设地址寄存器不变
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;  
	//内存地址寄存器递增
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;  
	//外设数据单位，数据宽度为8位
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte; 
	//内存数据单位，数据宽度为8位
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte; 
	//工作在正常缓存模式
	//DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;	/* 循环模式 */
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal; 		/* 单次模式 */
	//DMA通道 x拥有中优先级 
	DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh; 	/* 优先级：very high */
	//DMA_InitStructure.DMA_Priority = DMA_Priority_Medium; 
	 // 禁止内存到内存的传输
	/*禁用FIFO*/
	DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;        
	DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;    
	/*存储器突发传输 1个节拍*/
	DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;    
	/*外设突发传输 1个节拍*/
	DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
	//根据DMA_InitStruct中指定的参数初始化DMA的通道USART2_Tx_DMA_Channel所标识的寄存器
	/* 配置DMA2的数据流7 */	
	DMA_Init(USARTx_GPS_DMA_STREAM, &DMA_InitStructure);  
#endif
}

// (2.3) module Event configure
//! \brief     USART_GPS_BDS_eventConfigure
//! \param[in] None
//! \param[out] None
void USART_GPS_BDS_eventConfigure(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;

	/* 嵌套向量中断控制器组选择 */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	/* 配置USART为中断源 */
	NVIC_InitStructure.NVIC_IRQChannel = DMAx_GPS_BDS_IRQn;
	/* 抢断优先级为1 */
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	/* 子优先级为1 */
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	/* 使能中断 */
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	/* 初始化配置NVIC */
	NVIC_Init(&NVIC_InitStructure);
	
#if	GPS_BDS_USE_DMA
	// 清除DMA所有标志
	DMA_ClearFlag(USARTx_GPS_DMA_STREAM, USARTx_GPS_DMA_FLAG_TCIFx);
	DMA_ITConfig(USARTx_GPS_DMA_STREAM, DMA_IT_TC, ENABLE);
	// 使能DMA
	DMA_Cmd(USARTx_GPS_DMA_STREAM, ENABLE);
	// 开启串口DMA接收
	USART_DMACmd(USARTx_GPS_BDS, USART_DMAReq_Rx, ENABLE); 
#endif	
	
	/* 使能串口 */
	USART_Cmd(USARTx_GPS_BDS, ENABLE);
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

//! \brief     DMA_GPS_BDS_Cmd_Enable
//! \param[in] DMA
//! \param[out] None
void DMA_GPS_BDS_Cmd_Enable(void)
{
#if	GPS_BDS_USE_DMA
	/* 清空缓存区 */
	memset(ReceiveDMABuf, 0, USARTx_GPS_DMA_RBUFF_Size);
	
	/* 重新打开DMA */	 	
	DMA_Cmd(USARTx_GPS_DMA_STREAM, ENABLE);	
	/* 开启时，先开DMA，此时串口没开，根本没数据影响；再开串口。若反，则串口打开积累数据，DMA开启时将崩溃 */	
	USART_Cmd(USARTx_GPS_BDS, ENABLE);
#endif	
}

//! \brief     DMA_GPS_BDS_ReceiveBuff
//! \param[in] DMA
//! \param[out] None
void DMA_GPS_BDS_ReceiveBuff(void)
{
#if	GPS_BDS_USE_DMA
	/* 类似倒闸操作，先关串口，再关DMA，阻断一切进入源。若不关，则串口仍能接收数据。 */
	USART_Cmd(USARTx_GPS_BDS, DISABLE);
	/* 关闭DMA ，防止干扰 */
	DMA_Cmd(USARTx_GPS_DMA_STREAM, DISABLE);
	/* 清DMA标志位 */
	DMA_ClearFlag(USARTx_GPS_DMA_STREAM, USARTx_GPS_DMA_FLAG_TCIFx);   
	/* 重新赋值计数值，必须大于等于最大可能接收到的数据帧数目 */
	USARTx_GPS_DMA_STREAM->NDTR = (uint16_t)USARTx_GPS_DMA_RBUFF_Size;  
	/* 重新开启DMA和串口接收--->该功能用于中断且为一次模式时，不常置 */
	//DMA_GPS_BDS_Cmd_Enable();
#endif	
}

/*-----------------------------------------------------------------------------------------------------------------------
												GPS经纬度获取方法
 *1、从GPS模块上得到的信息，实际上是由许多卫星信号构成，它每次发送过来的数据很多对我们的设计没有起到什么太大作用。模块发送
数据，一般是多行信息（数据分行，即每组数组均以换行符'\n'结尾），每行信息代表一组卫星，观察其数据，发现每行数据皆以字符'$'
开头，之后接GNVTG、GNZDA、 ……、 BDGSA、 …… 、GNRMC或GPRMC等等（BD表示北斗模式，GP表示GPS模式，GN表示多模模式），我们要的便
是GNRMC、BDRMC或GPRMC开头的数据，例如，该行数据表示为“ $GNRMC,121520.000,A,3438.1766,N,11224.5016,E, ……”。
 *2、从给出的数据例子来看，在XXRMC（XX表示GN、BD或GP）之后，跟着数字和英文，下面我们分别介绍：
  2.1、121520.000，A，表示UTC时间。可见该数据由11个数字组成（包括小数点）
  2.2、3438.17667，N，表示纬度，N即北纬。可见该数据由10个数字组成（包括小数点）
  2.3、11224.50160，E，表示经度，E即东经。可见该数据由11个数字组成（包括小数点）
 *3、经纬度转换为度分秒。不管是经度还是纬度，其转换方法都是一样的。假设模块所得数据为11319.72036，E，则：
  11319.72036/100 = 113°，11319.72036%100 = 19′，0.72036*60 = 43.2216″。故结果为东经113°19′43.2216″。纬度同理。
  
													代码讲解
刚运行到此段程序，进入循环；
接收模块发来的信息，所得信息有多种情况。
1，所接收的数据中始终没有字符'$'，即没有接收到正确的定位信息。程序不断循环将所得数据送到数组Receive_allinfor，由于数组中
没有接到字符'$'，故第二个if语句不会执行；
2，数据一开始没有收到'$'，但中间收到了（可能在100多次的时候），此时循环次数清0，所接收数据重新送给数组首地址，若后续没有
收到M和C，则200次循环后跳出程序；若后续接着得到了这两个字符，则进入第二个if语句，说明我们已经可以得到正确的数据了。当我们
收到换向符'\n'后，说明一组完整的数据已经得到了，此时可将这些数据转到我们用于ZigBee发送的数组中，并退出该程序。
-----------------------------------------------------------------------------------------------------------------------*/
//! \brief     Usart_ReceiveGPS_BDS_Infor
//! \param[in] led
//! \param[out] None
/* 自定义数组乘法，以避免乘很大的数，number取2或4 */
uint8_t x_tenpow(uint16_t x, uint16_t y)
{
	uint8_t xy = 0;
	x =(x << 1) + (x << 2);	/* y=x*6=x*(2+4)=x*(2^1+2^2)=(x<<1)+(x<<2) */
	x += y;
	while(x > 10)
	{
		x -= 10;
		xy ++;
	}
	
	return xy;
}

//! \brief     Usart_ReceiveGPS_BDS_Infor
//! \param[in] led
//! \param[out] None
/* 字符串转十进制 */
uint8_t ASCII_BCD_Conver(uint8_t *str, uint8_t int_number, uint8_t float_number)
{
	uint8_t BCD_Num = 0, float_num;
	float_num = float_number;
	while(float_num > 0)
	{
		*(str + int_number + float_num) = str[int_number + float_num] - '0';	/* 字符串转十进制存放 */
		/* 各数组元素依次乘以6，所得积的个位数原位置放回 */
		*(str + int_number + float_num) = (str[int_number + float_num] << 1) + (str[int_number + float_num] << 2) + BCD_Num;
		BCD_Num = 0;
		while(*(str + int_number + float_num) >= 10)
		{
			str[int_number + float_num] -= 10;
			BCD_Num ++;
		}

		float_num --;
	}
	BCD_Num = BCD_Num + '0';													/* 最终进位值，大于0表示存在进位，上式总结果为大于1的小数 */
	
	float_num = float_number;
	while(float_num > 0)
	{
		*(str + int_number + float_num) = str[int_number + float_num] + '0';	/* 十进制转字符串原位置放回 */
		float_num --;		
	}
	
	return BCD_Num;			/* 返回值为进位值，若原数据为5位数，无进位时，新数据仍为5位数；有进位时，新数据为6位数 */													/* 返回进位值，用于做小数点判断 */
}

//! \brief     GPS_BDS_Infor_Search
//! \param[in] led
//! \param[out] None
void GPS_BDS_Infor_Search(uint8_t *newstr, const uint8_t *str)
{
	uint16_t gps_t, gps_i, gps_j, gps_flag;
	gps_t = 0; gps_j = 0; gps_flag = 0;
	
	while(gps_t <= 75)
	{
		if((*(str + gps_t) == '$') && (*(str + gps_t + 4) == 'M') && (*(str + gps_t + 5) == 'C'))
		{
			gps_flag = 1;
			break;
		}
		gps_t ++;
	}
	
	if(gps_flag)
	{
		for(gps_i = 0; gps_i <= 70; gps_i ++)
		{
			*(newstr + gps_i) = *(str + gps_t);
			if(*(newstr + gps_i) == ',')
			{
				gps_j ++;
				if(gps_j > 7)
				{
					*(newstr + gps_i) = '\0';
					return;
				}
			}
			gps_t ++;
		}
	}
	
	gps_flag = 0;
}

//! \brief     Usart_ReceiveGPS_BDS_Infor
//! \param[in] led
//! \param[out] None
/************************  接收GPS信息 *******************************/
void Usart_ReceiveGPS_BDS_Infor(USART_TypeDef * pUSARTx, uint8_t *RX_FLAG)
{
	uint8_t ReceiveDataBuf, datapoint, RXNE_Flag;
	
	datapoint = 0; RXNE_Flag = 0;
	*RX_FLAG = 0;
	while(RXNE_Flag <= 100)
	{
		ReceiveDataBuf = Usart_ReceiveByte(pUSARTx);
		if(ReceiveDataBuf == '$')
		{
			datapoint = 0;
			RXNE_Flag = 0;
		}
		*(ReceiveSateBuf + datapoint) = ReceiveDataBuf;
		datapoint ++; 
		RXNE_Flag ++; /* 在100次循环后，若仍然没有得到$xxRMC这组数据，计数溢出，跳出循环 */
		
		if(datapoint >= 6)
		{
			if((*ReceiveSateBuf == '$') && (*(ReceiveSateBuf + 4) == 'M') && (*(ReceiveSateBuf + 5) == 'C'))
			{
				RXNE_Flag = 0;
				if(ReceiveDataBuf == '\n')
				{
					*(ReceiveSateBuf + datapoint - 1) = '\0';
					RXNE_Flag = 100 + 1; /* 已得到$xxRMC这组数据，手动设置计数溢出，跳出循环 */
					*RX_FLAG = 1;
				}
			}
			else
				datapoint = 0;
		}
	}
}

//! \brief     Usart_ReceiveGPS_BDS_Infor
//! \param[in] led
//! \param[out] None
uint8_t EveryInforConver(uint8_t *conver_str, uint8_t k, uint8_t *str)
{
	uint8_t m = 0;
	
	while(*(str + k + m + 1) != ',')	
	{
		*(conver_str + m) = *(str + k + m + 1);
		m ++;
	}
	*(conver_str + m) = '\0';	/* 如上，若上述判定不成立，将直接给首地址打入结束符，此时首地址为空，给后续判定提供依据 */
	k += (m + 1); 				/* k+m+1，是逗号所处的位置 */
	return k;
}

/*-----------------------------------------------------------------
//		j = 0;
//		while(*(str + k + j + 1) != ',')
//		{
//			Position_Infor->East_or_West[j] = *(str + k + j + 1);
//			j ++;
//		}
//		k += (j + 1);
-----------------------------------------------------------------*/
//! \brief     Usart_ReceiveGPS_BDS_Infor
//! \param[in] led
//! \param[out] None
void Usart_GetEveryInfor(GPS_BDS_Infortypedef * Position_Infor, uint8_t *str)
{
	uint8_t k = 6;
	if(*(str + 6) == ',')
	{
		k = EveryInforConver(Position_Infor->UTCTime, k, str);				/* UTC时间 */
		k = EveryInforConver(Position_Infor->UTCType, k, str);				/* UTC时间 */
		k = EveryInforConver(Position_Infor->Latitude, k, str);				/* 纬度 */
		k = EveryInforConver(Position_Infor->North_or_South, k, str);		/* 北纬/南纬 */	
		k = EveryInforConver(Position_Infor->Longitude, k, str);			/* 经度 */
		k = EveryInforConver(Position_Infor->East_or_West, k, str);			/* 东经/西经 */
	}
}

//! \brief     Usart_ReceiveGPS_BDS_Infor
//! \param[in] led
//! \param[out] None
void GetEveryConvered_Infor(GPS_BDS_Infortypedef *Position_Infor, uint8_t *la_lastdat, uint8_t *lo_lastdat)
{
	uint8_t int_LaCount, int_LoCount, float_LaCount, float_LoCount;
	uint8_t Lapoint_search, Lopoint_search;
	uint8_t realpoint, int_Count;
	int_LaCount = 0; float_LaCount = 0;
	int_LoCount = 0; float_LoCount = 0;
	/* 增加下述判定，是为了防止GPS失去信号后产生空信息，以致死循环；有信息时，一般都会满足下列的格式。若要避免死循环，最好添加计数溢出跳转功能 */
	if((*Position_Infor->Latitude >= '0') && (*Position_Infor->Latitude <= '9'))	
	{
		while(*(Position_Infor->Latitude + int_LaCount) != '.')	
		{
			int_LaCount ++;
			if(*(Position_Infor->Latitude + int_LaCount) == '\0')	/* 若没有小数，将会触碰到停止符，则立即退出整数判定 */
				break;
		}
		if(*(Position_Infor->Latitude + int_LaCount) == '.')	/* 保证有小数点存在，若不存在，下方循环不进入 */
		{
			while(*(Position_Infor->Latitude + int_LaCount + float_LaCount + 1) != '\0')	
			{
				float_LaCount ++;
			}
		}
	}
	
	if((*Position_Infor->Longitude >= '0') && (*Position_Infor->Longitude <= '9'))
	{
		while(*(Position_Infor->Longitude + int_LoCount) != '.')
		{ 
			int_LoCount ++;
			if(*(Position_Infor->Longitude + int_LoCount) == '\0')	/* 若没有小数，将会触碰到停止符，则立即退出整数判定 */
				break;
		}
		if(*(Position_Infor->Longitude + int_LoCount) == '.')	/* 保证有小数点存在，若不存在，下方循环不进入 */
		{
			while(*(Position_Infor->Longitude + int_LoCount + float_LoCount + 1) != '\0')
			{
				float_LoCount ++;
			}
		}
	}
	//获取纬度
	*(Position_Infor->NS_Latitude + 0) = *Position_Infor->North_or_South;
	*(Position_Infor->NS_Latitude + 1) = ' ';
	//整数部分
	switch(int_LaCount)
	{
		case 1:			/* 形如1.1234 */
			*(Position_Infor->NS_Latitude + int_LaCount + 1) = '0';
			*(Position_Infor->NS_Latitude + int_LaCount + 2) = '`';
			*(Position_Infor->NS_Latitude + int_LaCount + 3) = *(Position_Infor->Latitude + int_LaCount - 1);
			*(Position_Infor->NS_Latitude + int_LaCount + 4) = ' ' + 7;
			realpoint = int_LaCount + 4;
			break;
		case 2:			/* 形如12.1234 */
			*(Position_Infor->NS_Latitude + int_LaCount + 0) = '0';
			*(Position_Infor->NS_Latitude + int_LaCount + 1) = '`';
			*(Position_Infor->NS_Latitude + int_LaCount + 2) = *(Position_Infor->Latitude + int_LaCount - 2);
			*(Position_Infor->NS_Latitude + int_LaCount + 3) = *(Position_Infor->Latitude + int_LaCount - 1);
			*(Position_Infor->NS_Latitude + int_LaCount + 4) = ' ' + 7;
			realpoint = int_LaCount + 4;
			break;
		case 3:			/* 形如123.1234 */
			*(Position_Infor->NS_Latitude + int_LaCount - 1) = *(Position_Infor->Latitude + int_LaCount - 3);
			*(Position_Infor->NS_Latitude + int_LaCount + 0) = '`';
			*(Position_Infor->NS_Latitude + int_LaCount + 1) = *(Position_Infor->Latitude + int_LaCount - 2);
			*(Position_Infor->NS_Latitude + int_LaCount + 2) = *(Position_Infor->Latitude + int_LaCount - 1);		
			*(Position_Infor->NS_Latitude + int_LaCount + 3) = ' ' + 7;
			realpoint = int_LaCount + 3;
			break;
		case 4: case 5:	/* 形如1234.1234或12345.1234 */
			*(Position_Infor->NS_Latitude + int_LaCount + 0) = '`';
			*(Position_Infor->NS_Latitude + int_LaCount + 1) = *(Position_Infor->Latitude + int_LaCount - 2);
			*(Position_Infor->NS_Latitude + int_LaCount + 2) = *(Position_Infor->Latitude + int_LaCount - 1);	
			*(Position_Infor->NS_Latitude + int_LaCount + 3) = ' ' + 7;
			realpoint = int_LaCount + 3;
			int_Count = int_LaCount - 2;
			while(int_Count > 0)
			{
				*(Position_Infor->NS_Latitude + 1 + int_Count) = *(Position_Infor->Latitude + int_Count - 1);
				int_Count --;
			}
			break;
		default:		/* 不可能会有其它情况，因为经纬度最大只有180度 */
			break;
	}
	
	Lapoint_search = ASCII_BCD_Conver(Position_Infor->Latitude, int_LaCount, float_LaCount);
	if(Lapoint_search > '0')			/* 有进位 */
	{
		*(Position_Infor->NS_Latitude + realpoint + 1) = Lapoint_search;
		*(Position_Infor->NS_Latitude + realpoint + 2) = *(Position_Infor->Latitude + int_LaCount + 1);
		if(float_LaCount > 1)
		{
			*(Position_Infor->NS_Latitude + realpoint + 3) = '.';
			*(Position_Infor->NS_Latitude + realpoint + 3 + float_LaCount) = ' ' + 2;
			*(Position_Infor->NS_Latitude + realpoint + 3 + float_LaCount + 1) = '\0';
			*la_lastdat = realpoint + 3 + float_LaCount + 2;
		}
		else
		{
			*(Position_Infor->NS_Latitude + realpoint + 3 + float_LaCount - 1) = ' ' + 2;
			*(Position_Infor->NS_Latitude + realpoint + 3 + float_LaCount) = '\0';
			*la_lastdat = realpoint + 3 + float_LaCount + 1;
		}
		while(float_LaCount > 1)
		{
			*(Position_Infor->NS_Latitude + realpoint + 3 + float_LaCount - 1) = *(Position_Infor->Latitude + int_LaCount + float_LaCount);
			float_LaCount --;
		}
	}
	else
	{
		*(Position_Infor->NS_Latitude + realpoint + 1) = *(Position_Infor->Latitude + int_LaCount + 1);			/* 小数点下一位 */
		if(float_LaCount == 0)
		{
			*(Position_Infor->NS_Latitude + realpoint + 1) = '0';
			*(Position_Infor->NS_Latitude + realpoint + 2) = '.';
			*(Position_Infor->NS_Latitude + realpoint + 3) = '0';
			*(Position_Infor->NS_Latitude + realpoint + 4) = ' ' + 2;
			*(Position_Infor->NS_Latitude + realpoint + 5) = '\0';
			*la_lastdat = realpoint + 6;
		}
		else if(float_LaCount > 1)			/* 有两位小数及以上 */
		{
			*(Position_Infor->NS_Latitude + realpoint + 2) = '.';	
			*(Position_Infor->NS_Latitude + realpoint + 2 + float_LaCount) = ' ' + 2;					
			*(Position_Infor->NS_Latitude + realpoint + 2 + float_LaCount + 1) = '\0';					/* 最后一个位置打上停止符 */
			*la_lastdat = realpoint + 2 + float_LaCount + 2;
		}
		else
		{
			*(Position_Infor->NS_Latitude + realpoint + 2 + float_LaCount - 1) = ' ' + 2;
			*(Position_Infor->NS_Latitude + realpoint + 2 + float_LaCount) = '\0';
			*la_lastdat = realpoint + 2 + float_LaCount + 1;
		}
		while(float_LaCount > 1)
		{
			*(Position_Infor->NS_Latitude + realpoint + 2 + float_LaCount - 1) = *(Position_Infor->Latitude + int_LaCount + float_LaCount);
			float_LaCount --;
		}		
	}
	
	//获取经度
//	*Position_Infor->EW_Longitude = (flag + 1);
	*(Position_Infor->EW_Longitude) = *Position_Infor->East_or_West;
	*(Position_Infor->EW_Longitude + 1) = ' ';
	switch(int_LoCount)
	{
		case 1:			/* 形如1.1234 */
			//整数部分
			*(Position_Infor->EW_Longitude + int_LoCount + 1) = '0';
			*(Position_Infor->EW_Longitude + int_LoCount + 2) = '`';
			*(Position_Infor->EW_Longitude + int_LoCount + 3) = *(Position_Infor->Longitude + int_LoCount - 1);
			*(Position_Infor->EW_Longitude + int_LoCount + 4) = ' ' + 7;
			realpoint = int_LoCount + 4;
			break;
		case 2:			/* 形如12.1234 */
			*(Position_Infor->EW_Longitude + int_LoCount + 0) = '0';
			*(Position_Infor->EW_Longitude + int_LoCount + 1) = '`';
			*(Position_Infor->EW_Longitude + int_LoCount + 2) = *(Position_Infor->Longitude + int_LoCount - 2);
			*(Position_Infor->EW_Longitude + int_LoCount + 3) = *(Position_Infor->Longitude + int_LoCount - 1);
			*(Position_Infor->EW_Longitude + int_LoCount + 4) = ' ' + 7;
			realpoint = int_LoCount + 4;
			break;
		case 3:			/* 形如123.1234 */
			*(Position_Infor->EW_Longitude + int_LoCount - 1) = *(Position_Infor->Longitude + int_LoCount - 3);
			*(Position_Infor->EW_Longitude + int_LoCount + 0) = '`';
			*(Position_Infor->EW_Longitude + int_LoCount + 1) = *(Position_Infor->Longitude + int_LoCount - 2);
			*(Position_Infor->EW_Longitude + int_LoCount + 2) = *(Position_Infor->Longitude + int_LoCount - 1);		
			*(Position_Infor->EW_Longitude + int_LoCount + 3) = ' ' + 7;	
			realpoint = int_LoCount + 3;
			break;
		case 4: case 5:	/* 形如1234.1234或12345.1234 */
			*(Position_Infor->EW_Longitude + int_LoCount + 0) = '`';
			*(Position_Infor->EW_Longitude + int_LoCount + 1) = *(Position_Infor->Longitude + int_LoCount - 2);
			*(Position_Infor->EW_Longitude + int_LoCount + 2) = *(Position_Infor->Longitude + int_LoCount - 1);	
			*(Position_Infor->EW_Longitude + int_LoCount + 3) = ' ' + 7;	
			realpoint = int_LoCount + 3;
			int_Count =int_LoCount - 2;
			while(int_Count > 0)
			{
				*(Position_Infor->EW_Longitude + 1 + int_Count) = *(Position_Infor->Longitude + int_Count - 1);
				int_Count --;
			}
			break;
		default:		/* 不可能会有其它情况，因为经纬度最大只有180度 */
			break;
	}
	
	Lopoint_search = ASCII_BCD_Conver(Position_Infor->Longitude, int_LoCount, float_LoCount);
	if(Lopoint_search > '0')
	{
		*(Position_Infor->EW_Longitude + realpoint + 1) = Lopoint_search;
		*(Position_Infor->EW_Longitude + realpoint + 2) = *(Position_Infor->Longitude + int_LoCount + 1);
		if(float_LoCount > 1)
		{
			*(Position_Infor->EW_Longitude + realpoint + 3) = '.';
			*(Position_Infor->EW_Longitude + realpoint + 3 + float_LoCount) = ' ' + 2;
			*(Position_Infor->EW_Longitude + realpoint + 3 + float_LoCount + 1) = '\0';
			*lo_lastdat = realpoint + 3 + float_LoCount + 2;
		}
		else
		{
			*(Position_Infor->EW_Longitude + realpoint + 3 + float_LoCount - 1) = ' ' + 2;
			*(Position_Infor->EW_Longitude + realpoint + 3 + float_LoCount) = '\0';
			*lo_lastdat = realpoint + 3 + float_LoCount + 1;
		}
		while(float_LoCount > 1)
		{
			*(Position_Infor->EW_Longitude + realpoint + 3 + float_LoCount - 1) = *(Position_Infor->Longitude + int_LoCount + float_LoCount);
			float_LoCount --;
		}
	}
	else
	{
		*(Position_Infor->EW_Longitude + realpoint + 1) = *(Position_Infor->Longitude + int_LoCount + 1);
		if(float_LoCount == 0)
		{
			*(Position_Infor->EW_Longitude + realpoint + 1) = '0';
			*(Position_Infor->EW_Longitude + realpoint + 2) = '.';
			*(Position_Infor->EW_Longitude + realpoint + 3) = '0';
			*(Position_Infor->EW_Longitude + realpoint + 4) = ' ' + 2;
			*(Position_Infor->EW_Longitude + realpoint + 5) = '\0';
			*lo_lastdat = realpoint + 6;
		}
		else if(float_LoCount > 1)
		{
			*(Position_Infor->EW_Longitude + realpoint + 2) = '.';	
			*(Position_Infor->EW_Longitude + realpoint + 2 + float_LoCount) = ' ' + 2;
			*(Position_Infor->EW_Longitude + realpoint + 2 + float_LoCount + 1) = '\0';
			*lo_lastdat = realpoint + 2 + float_LoCount + 2;
		}
		else
		{
			*(Position_Infor->EW_Longitude + realpoint + 2 + float_LoCount - 1) = ' ' + 2;
			*(Position_Infor->EW_Longitude + realpoint + 2 + float_LoCount) = '\0';
			*lo_lastdat = realpoint + 2 + float_LoCount + 1;
		}
		while(float_LoCount > 1)
		{
			*(Position_Infor->EW_Longitude + realpoint + 2 + float_LoCount - 1) = *(Position_Infor->Longitude + int_LoCount + float_LoCount);
			float_LoCount --;
		}		
	}
}

// end of file
