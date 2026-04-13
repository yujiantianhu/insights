/*?!----------------------------------------------------------------------------------------
程序制作人：杨雨俊
									版权所有，盗版必究
-----------------------------------------------------------------------------------------**/

/*--------------------------------------------------------------------------*/
/* the includes */
#include "User_LCD.h"
#include "font.h"
#include "picture.h"
#if TFT_USE_SPI
	#if USE_SPI_DMA
		#include "DMA.h"
	#endif
#endif

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */

/*--------------------------------------------------------------------------*/
/* the functions */

// (1) module Initial
//! \brief     SPI_LCD module initial
//! \param[in] None
//! \param[out] None
void User_LCD_initial(void)
{
	LCD_Reset(); //Reset before LCD Init.

#if !lcdlev_ILI9341
	//LCD Init For 1.44Inch LCD Panel with ST7735R.
	LCD_WriteIndex(0x11);//Sleep exit 
	delay_ms (120);
		
	//ST7735R Frame Rate
	LCD_WriteIndex(0xB1); //Frame Rate Control (In Normal Mode / Full Colors)
	LCD_WriteData(0x01); 
	LCD_WriteData(0x2C); 
	LCD_WriteData(0x2D); 

	LCD_WriteIndex(0xB2); //Frame Rate Control (In Idle Mode / 8-Colors)
	LCD_WriteData(0x01); 
	LCD_WriteData(0x2C); 
	LCD_WriteData(0x2D); 

	LCD_WriteIndex(0xB3); //Frame Rate Control (In Partial Mode / Full Colors)
	LCD_WriteData(0x01); 
	LCD_WriteData(0x2C); 
	LCD_WriteData(0x2D); 
	LCD_WriteData(0x01); 
	LCD_WriteData(0x2C); 
	LCD_WriteData(0x2D); 
	
	LCD_WriteIndex(0xB4); //Display Inversion Control
	LCD_WriteData(0x07); 
	
	//ST7735R Power Sequence
	LCD_WriteIndex(0xC0); //Power Control 1
	LCD_WriteData(0xA2); 
	LCD_WriteData(0x02); 
	LCD_WriteData(0x84); 
	LCD_WriteIndex(0xC1); 
	LCD_WriteData(0xC5); 

	LCD_WriteIndex(0xC2); //Power Control 2
	LCD_WriteData(0x0A); 
	LCD_WriteData(0x00); 

	LCD_WriteIndex(0xC3); //Power Control 3 (In Normal Mode / Full Colors)
	LCD_WriteData(0x8A); 
	LCD_WriteData(0x2A); 
	LCD_WriteIndex(0xC4); 
	LCD_WriteData(0x8A); 
	LCD_WriteData(0xEE); 
	
	LCD_WriteIndex(0xC5); //VCOM 
	LCD_WriteData(0x0E); 
	
	LCD_WriteIndex(0x36); //MX, MY, RGB mode, it means that is Memory Data Access Control
	LCD_WriteData(0xC8); 
	
	//ST7735R Gamma Sequence
	LCD_WriteIndex(0xe0); //Positive Gamma Set
	LCD_WriteData(0x0f); 
	LCD_WriteData(0x1a); 
	LCD_WriteData(0x0f); 
	LCD_WriteData(0x18); 
	LCD_WriteData(0x2f); 
	LCD_WriteData(0x28); 
	LCD_WriteData(0x20); 
	LCD_WriteData(0x22); 
	LCD_WriteData(0x1f); 
	LCD_WriteData(0x1b); 
	LCD_WriteData(0x23); 
	LCD_WriteData(0x37); 
	LCD_WriteData(0x00); 	
	LCD_WriteData(0x07); 
	LCD_WriteData(0x02); 
	LCD_WriteData(0x10); 

	LCD_WriteIndex(0xe1); //Negative Gamma Set
	LCD_WriteData(0x0f); 
	LCD_WriteData(0x1b); 
	LCD_WriteData(0x0f); 
	LCD_WriteData(0x17); 
	LCD_WriteData(0x33); 
	LCD_WriteData(0x2c); 
	LCD_WriteData(0x29); 
	LCD_WriteData(0x2e); 
	LCD_WriteData(0x30); 
	LCD_WriteData(0x30); 
	LCD_WriteData(0x39); 
	LCD_WriteData(0x3f); 
	LCD_WriteData(0x00); 
	LCD_WriteData(0x07); 
	LCD_WriteData(0x03); 
	LCD_WriteData(0x10);  
	
	LCD_WriteIndex(0x2a); //Column Address Set
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x7f);

	LCD_WriteIndex(0x2b); //Row Address Set
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x00);
	LCD_WriteData(0x9f);
	
	LCD_WriteIndex(0xF0); //Enable test command  
	Lcd_WriteData(0x01); 
	LCD_WriteIndex(0xF6); //Disable ram power save mode 
	LCD_WriteData(0x00); 
	
	LCD_WriteIndex(0x3A); //65k mode 
	LCD_WriteData(0x05); 
	
	LCD_WriteIndex(0x29);//Display on	 
		
#elif lcdlev_ILI9341
	//2.2inch TM2.2-G2.2 Init 20171020 
	LCD_WriteIndex(0x11);  //Sleep out 退出睡眠
	LCD_WriteData(0x00); 

	LCD_WriteIndex(0xCF);  //Power Control B 电源控制B
	LCD_WriteData(0X00); 
	LCD_WriteData(0XC1); 
	LCD_WriteData(0X30);

	LCD_WriteIndex(0xED);  //Power on sequence control 启动序列控制
	LCD_WriteData(0X64); 
	LCD_WriteData(0X03); 
	LCD_WriteData(0X12);
	LCD_WriteData(0X81);

	LCD_WriteIndex(0xE8);  //Driver timing control A 驱动定时控制A
	LCD_WriteData(0X85); 
	LCD_WriteData(0X11); 
	LCD_WriteData(0X78);

	LCD_WriteIndex(0xF6);  //Interface Control 接口控制
	LCD_WriteData(0X01); 
	LCD_WriteData(0X30); 
	LCD_WriteData(0X00);

	LCD_WriteIndex(0xCB);  //Power Control A 电源控制A
	LCD_WriteData(0X39); 
	LCD_WriteData(0X2C); 
	LCD_WriteData(0X00);
	LCD_WriteData(0X34);
	LCD_WriteData(0X05);

	LCD_WriteIndex(0xF7);  //Pump ratio control 泵速比控制
	LCD_WriteData(0X20); 

	LCD_WriteIndex(0xEA);   //Driver timing control B 驱动时序控制B
	LCD_WriteData(0X00); 
	LCD_WriteData(0X00); 

	LCD_WriteIndex(0xC0);   //Power Control 1 电源控制1
	LCD_WriteData(0X20); 

	LCD_WriteIndex(0xC1);   //Power Control 2 电源控制2
	LCD_WriteData(0X11); 

	LCD_WriteIndex(0xC5);   //VCOM Control 1
	LCD_WriteData(0X31); 
	LCD_WriteData(0X3C); 

	LCD_WriteIndex(0xC7);   //VCOM Control 2
	LCD_WriteData(0XA9); 

	LCD_WriteIndex(0x3A);   //Pixel Format Set 像素采集设置
	LCD_WriteData(0X55); 
	
	LCD_WriteIndex(0x36);   //Memory Access Control  内存访问控制，意思就是确定写像素点的起始坐标和终止坐标
	#if USE_HORIZONTAL
		LCD_WriteData(0xE8);//横屏参数，E8，二进制11101000
		 //LCD_WriteIndex(0x28);
	#else
		 //LCD_WriteData(0x48);//竖屏参数，48，二进制01001000
		 LCD_WriteData(0x88);
	#endif

	LCD_WriteIndex(0xB1);   //Frame Control (In Normal Mode) 帧控制
	LCD_WriteData(0X00); 
	LCD_WriteData(0X18); 

	LCD_WriteIndex(0xB4);   //Display Inversion Control 显示反转控制
	LCD_WriteData(0X00); 
	LCD_WriteData(0X00); 

	LCD_WriteIndex(0xF2);   //
	LCD_WriteData(0X00); 

	LCD_WriteIndex(0x26);   //Gamma Set 伽马设置
	LCD_WriteData(0X01); 

	LCD_WriteIndex(0xE0);   //Positive Gamma Correction 正伽马更正
	LCD_WriteData(0X0F); 
	LCD_WriteData(0X17); 
	LCD_WriteData(0X14); 
	LCD_WriteData(0X09); 
	LCD_WriteData(0X0C); 
	LCD_WriteData(0X06); 
	LCD_WriteData(0X43); 
	LCD_WriteData(0X75); 
	LCD_WriteData(0X36); 
	LCD_WriteData(0X08); 
	LCD_WriteData(0X13); 
	LCD_WriteData(0X05); 
	LCD_WriteData(0X10); 
	LCD_WriteData(0X0B); 
	LCD_WriteData(0X08); 

	LCD_WriteIndex(0xE1);   //Negative Gamma Correction 负伽马校正
	LCD_WriteData(0X00); 
	LCD_WriteData(0X1F); 
	LCD_WriteData(0X23); 
	LCD_WriteData(0X03); 
	LCD_WriteData(0X0E); 
	LCD_WriteData(0X04); 
	LCD_WriteData(0X39); 
	LCD_WriteData(0X25); 
	LCD_WriteData(0X4D); 
	LCD_WriteData(0X06); 
	LCD_WriteData(0X0D); 
	LCD_WriteData(0X0B); 
	LCD_WriteData(0X33); 
	LCD_WriteData(0X37); 
	LCD_WriteData(0X0F); 

	LCD_WriteIndex(0x29);  	//Display on
#endif
	
	LCD_Clear(GRAY0);
	LCD_LED_SET;
}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     SPI_LCD Pin configure
//! \param[in] None
//! \param[out] None
void User_LCD_pinConfigure(void)
{
	//液晶IO初始化配置
	GPIO_InitTypeDef  GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	
	GPIO_InitStructure.GPIO_Pin = LCD_RST_PIN;
	GPIO_Init(LCD_RST_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = LCD_LED_PIN;				
	GPIO_Init(LCD_LED_PORT, &GPIO_InitStructure);					

	GPIO_InitStructure.GPIO_Pin = LCD_CS_PIN;	    		
	GPIO_Init(LCD_CS_PORT, &GPIO_InitStructure);	  				
	
	GPIO_InitStructure.GPIO_Pin = LCD_DC_PIN;	    		
	GPIO_Init(LCD_DC_PORT, &GPIO_InitStructure);	
		
#if TFT_USE_SPI
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; 
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_InitStructure.GPIO_Pin = SPI_LCD_MOSI_PIN;
	GPIO_Init(SPI_LCD_MOSI_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = SPI_LCD_MISO_PIN;
	GPIO_Init(SPI_LCD_MISO_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = SPI_LCD_CLK_PIN;
	GPIO_Init(SPI_LCD_CLK_PORT, &GPIO_InitStructure);
	
#else
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	
	GPIO_InitStructure.GPIO_Pin = LCD_SCK_PIN;
	GPIO_Init(LCD_SCK_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = LCD_SDI_PIN;
	GPIO_Init(LCD_SDI_PORT, &GPIO_InitStructure);	
	
#endif	
}

// (2.2) module function configure
//! \brief     SPI_LCD function configure
//! \param[in] None
//! \param[out] None
void User_LCD_functionConfigure(void)
{
#if TFT_USE_SPI
	SPI_InitTypeDef  SPI_InitStructure;
	
	//设置SPI单向或者双向的数据模式:SPI设置为双线双向全双工
	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex; 
	//设置SPI工作模式:设置为主SPI
	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;	
	//设置SPI的数据大小:SPI发送接收8位帧结构	
	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
	//选择了串行时钟的稳态:时钟悬空高	
	SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;		
	//数据捕获于第二个时钟沿
	SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;
	//NSS信号由硬件（NSS管脚）还是软件（使用SSI位）管理:内部NSS信号有SSI位控制	
	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;	
	//指定数据传输从MSB位还是LSB位开始:数据传输从MSB位开始	
	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;	
	//CRC值计算的多项式
	SPI_InitStructure.SPI_CRCPolynomial = 7;	
	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_SpeedSet ;
	//根据SPI_InitStruct中指定的参数初始化外设SPIx寄存器
	SPI_Init(SPI_Type_x, &SPI_InitStructure);  
 
	SPI_Cmd(SPI_Type_x, ENABLE); //使能SPI外设
#endif	

#if USE_SPI_DMA
	DMA_InitTypeDef DMA_InitStructure;
	
	//将DMA的通道1寄存器重设为缺省值
	DMA_DeInit(DMAx_Channel_x);  
	//DMA1_MEM_LEN=cndtr;
	//DMA外设ADC基地址
	DMA_InitStructure.DMA_PeripheralBaseAddr = DMAx_Base_Addr; 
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
	DMA_Init(DMAx_Channel_x, &DMA_InitStructure);  
#endif
}

// (2.3) module Event configure
//! \brief     SPI_LCD Event configure
//! \param[in] None
//! \param[out] None
void User_LCD_eventConfigure(void)
{
#if USE_SPI_DMA
	SPI_I2S_DMACmd(SPI_Type_x, SPI_I2S_DMAReq_Tx | SPI_I2S_DMAReq_Rx, ENABLE);
	DMA_ITConfig(DMAx_Channel_x, DMA_IT_TC, ENABLE);
	DMA_ITConfig(DMAx_Channel_x, DMA_IT_TE, ENABLE);
#endif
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

//! \brief     SPI_WriteData
//! \param[in] led
//! \param[out] None
void SPI_WriteData(uint8_t Data)
{
	uint8_t i = 0;
	for(i = 8;i > 0;i --)
	{
		if(Data & 0x80)	
			LCD_SDA_SET; 
		else 
			LCD_SDA_CLR;

		LCD_SCL_CLR;       
		LCD_SCL_SET;
		Data <<= 1; 
	}
}

/* --------------------------------------------------------------------------------------------------------------------
* 下列两个写数据/命令的子函数事实上可以合二为一，因为它们存在的差别只有一个，即DC线置高或置低，故也可以按照如下写法：
void LCD_WriteData(uint8_t Data, uint8_t Index)
{
	static uint8_t dat = 0x01;
	LCD_CS_CLR;
	if(Index == dat)
		LCD_RS_SET;
	else
		LCD_RS_CLR;
#if TFT_USE_SPI
	#if USE_SPI_DMA
		uint8_t SendBuf[1];
		*SendBuf = Index;
		MYDMA_Enable(DMAx_Channel_x, (uint32_t)SendBuf, 1);
	#else
		SPI_I2S_SendData(SPI_Type_x, Index);
		while(SPI_I2S_GetFlagStatus(SPI_Type_x, SPI_I2S_FLAG_TXE) == RESET);
	#endif
#else
	SPI_WriteData(Index);
#endif
	LCD_CS_SET;
}
但这却又意味着会出现一个实际数据未定的变量Dat,而且在引用该子函数时也很容易让人搞不懂Index应该取什么值，故而，此法暂时
便荒废掉了。
------------------------------------------------------------------------------------------------------------------- */
//! \brief     LCD_WriteIndex
//! \param[in] None
//! \param[out] None
void LCD_WriteIndex(uint8_t Index)
{
	LCD_CS_CLR;
	LCD_RS_CLR;
#if TFT_USE_SPI
	#if USE_SPI_DMA
		uint8_t SendBuf[1];
		*SendBuf = Index;
		MYDMA_Enable(DMAx_Channel_x, (uint32_t)SendBuf, 1);
	#else
		SPI_I2S_SendData(SPI_Type_x, Index);
		while(SPI_I2S_GetFlagStatus(SPI_Type_x, SPI_I2S_FLAG_TXE) == RESET);
	#endif
#else
	SPI_WriteData(Index);
#endif
	LCD_CS_SET;
}

//! \brief     LCD_WriteData
//! \param[in] None
//! \param[out] None
void LCD_WriteData(uint8_t Data)
{
	LCD_CS_CLR;
	LCD_RS_SET;
#if TFT_USE_SPI
	#if USE_SPI_DMA
		uint8_t SendBuf[1];
		*SendBuf = Data;
		MYDMA_Enable(DMAx_Channel_x, (uint32_t)SendBuf, 1);
	#else
		SPI_I2S_SendData(SPI_Type_x, Data);
		while(SPI_I2S_GetFlagStatus(SPI_Type_x, SPI_I2S_FLAG_TXE) == RESET);
	#endif
#else
	SPI_WriteData(Data);
#endif
	LCD_CS_SET; 
}

//! \brief     LCD_WriteData_16Bit
//! \param[in] None
//! \param[out] None
void LCD_WriteData_16Bit(uint16_t Data)
{
	LCD_CS_CLR;
	LCD_RS_SET;
#if TFT_USE_SPI
	#if USE_SPI_DMA
		uint8_t SendBuf[2];
		*SendBuf = Data>>8;
		*(SendBuf + 1) = (uint8_t)Data;
		MYDMA_Enable(DMAx_Channel_x, (uint32_t)SendBuf, 1);	
		MYDMA_Enable(DMAx_Channel_x, (uint32_t)&SendBuf[1], 1);
	#else
		SPI_I2S_SendData(SPI_Type_x, Data>>8);
		while(SPI_I2S_GetFlagStatus(SPI_Type_x, SPI_I2S_FLAG_TXE) == RESET);
		SPI_I2S_SendData(SPI_Type_x, Data);
		while(SPI_I2S_GetFlagStatus(SPI_Type_x, SPI_I2S_FLAG_TXE) == RESET);
	#endif
#else
	 SPI_WriteData(Data >> 8); 	//写入高8位数据
	 SPI_WriteData(Data); 		//写入低8位数据
#endif
   LCD_CS_SET; 
}

//! \brief     LCD_Reset
//! \param[in] None
//! \param[out] None
void LCD_Reset(void)
{
	LCD_RST_CLR;
	delay_ms(100);
	LCD_RST_SET;
	delay_ms(100);
}

//! \brief     LCD_SetXY_Windows
//! \param[in] None
//! \param[out] None
void LCD_SetXY_Windows(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end)
{
#if !lcdlev_ILI9341
	LCD_WriteIndex(0x2a);
	LCD_WriteData(0x00);
	LCD_WriteData(x_start+2);
	LCD_WriteData(0x00);
	LCD_WriteData(x_end+2);

	LCD_WriteIndex(0x2b);
	LCD_WriteData(0x00);
	LCD_WriteData(y_start+1);
	LCD_WriteData(0x00);
	LCD_WriteData(y_end+1);
	
	LCD_WriteIndex(0x2c);
#elif lcdlev_ILI9341
	LCD_WriteIndex(0x2A);
	LCD_WriteData_16Bit(x_start);
	LCD_WriteData_16Bit(x_end);
	
	LCD_WriteIndex(0x2B);
	LCD_WriteData_16Bit(y_start);
	LCD_WriteData_16Bit(y_end);
	
	LCD_WriteIndex(0x2c);
#endif

}

//! \brief     Draw a Point
//! \param[in] None
//! \param[out] None
void LCD_DrawPoint(uint16_t x,uint16_t y,uint16_t Data)
{
	LCD_SetXY_Windows(x,y,x+1,y+1);
	LCD_WriteData_16Bit(Data);
}    

//! \brief     Clear all Windows
//! \param[in] None
//! \param[out] None
void LCD_Clear(uint16_t Color)               
{	
    uint16_t x_len, y_len;	
	LCD_SetXY_Windows(0,0,X_MAX_PIXEL-1,Y_MAX_PIXEL-1);
	for(x_len = 0;x_len < X_MAX_PIXEL;x_len ++)
	{
		for(y_len = 0;y_len < Y_MAX_PIXEL;y_len ++)
		{	
			LCD_WriteData_16Bit(Color);
		}   
	}
}

/* -------------------------------------------------------------------------------------
写这个程序时务必注意一点，它应该与写字符的方式保持一致，形参的定义，有两种方法，说明如下。
法一：
x0：写点的起始x坐标
y0：写点的起始y坐标
x1：写点的终止x坐标
y1：写点的终止y坐标
这种方法写点比较有分寸，知道哪里开始，哪里停止，如果已经明确了写点的边界，那我们直接将各
个边界的值打入即可；对于一块已经规划好了的屏幕来说，边界绝对是心中了然的。
法二：
x0：写点的起始x坐标
y0：写点的起始y坐标
width：写点的x方向长度
height：写点的y方向长度
此法比较麻烦，长度需要人工计算，不提倡
------------------------------------------------------------------------------------- */
//! \brief     Clear one Windows
//! \param[in] None
//! \param[out] None
void LCD_ClearWindows(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end,uint16_t Color)
{
    uint16_t x_len, y_len;	
	uint16_t width, height;
	width = x_end - x_start;
	height = y_end - y_start;
	LCD_SetXY_Windows(x_start, y_start, x_end - 1, y_end - 1);
	for(x_len = 0;x_len < width;x_len ++)
	{
		for(y_len = 0;y_len < height;y_len ++)
		{	
			LCD_WriteData_16Bit(Color);
		}   
	}	
}

/* ----------------------------------------------------------------------------------------------------------------------------------------------
	画取直线，宏观来看有两种情况，正向画线和反向画线。所谓正向画线，即起始坐标小于终止坐标，反向画线则相反我们一般假定从左往右为正，从上往下为正，
之所以如此认为，是因为显示屏的原点一般都在其转角处，为了使我们容易理解，选取左上方的角作为原点，当然这是可以修改的，但修改了原点之后，坐标的
增减却始终保持一致，因为，我们完全可以改变看显示屏的方向，以达到我们的目的。闲话少谈，继续：
例如起始坐标（2,6），终止坐标（10,15），那么x和y坐标都有增加，二者均为增量式画线；
例如起始坐标（2,6），终止坐标（10,3），那么x坐标增加，y坐标减少，则正反向都存在。
缩小来看，实际上有三种情况，平行线、垂直线、斜线，三者里面，各自包含正向画线和反向画线，所以，我们最好是将反向画线视为正向画线（可以颠倒起始
和终止坐标），平行线和垂直线比较好画，可拟定两个for循环，但实际上因为一个变量已固定，故而只有for循环在走；斜线则比较麻烦一些，相当于先构建一
个矩形窗口，将矩形的某条对角线连起来，再逐一打印对角线。为此衍生出两种画线算法，如下：
	*1.DDA算法，又称数字微分分析法，它是从直线段的起点像素出发，依据直线的微分方程确定描述直线各个像素点。计算时先求出直线斜率k，k一般三种情况，
大于1，等于1，小于1但大于0。斜率解析式常表示为：y=kx+b，则增量dy=k*dx，若k>1，则x每变化1个单位，y将变化k，由于k>1，易导致y变化较大，使得直线断续，
故，应将k>1转换为k<1的情况。即，当|y_end - y_start| > |x_end - x_start|时，k应取dx/dy。DDA算法程序例如：
void LCD_DrawLine(int x_start,y_start,x_end,y_end)
{
	int k,kx,ky,i,x,y,dx,dy;
	if(x_end >= x_start)
		kx = x_end - x_start;
	else
		kx = x_start - x_end;	//取x增量长度，正数
	if(y_end >= y_start)
		ky = y_end - y_start;
	else
		ky = y_start - y_end;	//取y增量长度，正数
		
	if(kx < ky)
		k = ky;
	else
		k = kx;				    //取距离长的一方作为
	
	dx = (x_end - x_start) / k; //若kx大于ky，则dx=1，x轴作为标准轴，x每增一个单位，y增加斜率个单位（斜率<1，以保证直线密集且连续）；若ky大于kx，则dx=kx/ky=斜率
	dy = (y_end - y_start) / k; //原理同上一条，这两条式子，必有一个等于1，一个等于斜率值，由于dx、dy均为整型，故运算时只保留整数部分
	x = x_start;	
	y = y_start;
	for(i = 0; i < k; i ++)
	{
		LCD_DrawPoint(x, y, RED);
		x += dx;
		y += dy;
	}
}
该算法可能由于计算取整的积累，会使得线段和理想的线段有所偏差。
	*2.Breshenham算法，根据直线的斜率确定或选择x或y方向作为计长方向，在这个方向上每次递增一个单位，另一个单位通过比较来确定是否增加一个单位。
与DDA类似，将距离长的一方取为基本轴，但另一方不会增加浮点数类型的长度，而是加0或加1，并引入偏差量e。假设x>y，则x每增加一个单位，y应增加k个单
位长度（k为斜率，且小于或等于1），则dy=k*dx，使e=d-0.5，其中d=d+k（dx为1时，k=dy）。若e<0，即d<0.5，则根据四舍五入原理，d小于半个单位长度，
则不需要自增；反之，e>=0，y方向应增加一个单位长度。为避免浮点数运算，取2e=2d-1（即e=(dy<<1)-1），则2e=2e+2k，但k事实上斜率求解需要除法，进一
步简化，两边同乘dx，得2dx*e=2dx*d-dx，2dx*e=2dx*e+2dx*k=2dx*e+2dy，令e=2dx*e,则e=2dx*d-dx，e=e+2dy，当e>=0时，即d>=0.5时，y增加1，此时因d仍
大于0.5，若之后依然小于1，必会再次满足e>=0的条件而使y再次增1，但实际上d还未到达真正的1，以致误判；故，在y自增1后，应使e-1，同乘2dx后表示为
e=e-2dx，即d=-0.5，当直线真正过1时，d从-0.5增到0，相当于回到原点，再次做相同拟合。算法说明完毕--。
e初始值：e=-dx	（若取e=2dy-dx，即k=dy/dx，即dy=dx*k，即d初值取d=k，此时应先做判断e是否大于0，再做e自增）
e每次增量：e=e+2dy
e>0时：e=e-2dx
本段代码采用Breshenham算法。
-------------------------------------------------------------------------------------------------------------------------------------------*/
//! \brief     LCD_DrawLine
//! \param[in] None
//! \param[out] None
void LCD_DrawLine(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end,uint16_t Color)
{
	uint8_t max_or_min;
	int16_t x_distance,y_distance,distance_err,t,distance_max,distance_min;
	int8_t x_inc,y_inc;
	x_distance = x_end - x_start;
	y_distance = y_end - y_start;
	
	if(x_distance >= 0)
		x_inc = 1;
	else
	{
		x_inc = -1;
		x_distance = -x_distance;	/* 负变正，距离不应该是负数 */
	}
	
	if(y_distance >= 0)
		y_inc = 1;
	else
	{
		y_inc = -1;
		y_distance = -y_distance;	/* 负变正，距离不应该是负数 */
	}
	
	if(x_distance >= y_distance)
	{
		distance_max = x_distance;
		distance_min = y_distance;
		max_or_min = 1;
	}
	else
	{
		distance_max = y_distance;
		distance_min = x_distance;
		max_or_min = 0;
	}
	
	distance_err = -distance_max;	/* 先赋初值 */
	for(t = 0; t <= distance_max; t ++)
	{
		LCD_DrawPoint(x_start, y_start, Color);
		
		if(max_or_min)
			x_start += x_inc;
		else
			y_start += y_inc;
		
		distance_err += (distance_min << 1);	/* 当distance_err初值取-distance_max时，该语句必须置于判断其是否大于0之前 */
		if(distance_err >= 0)
		{
			distance_err -= (distance_max << 1);
			if(max_or_min)
				y_start += y_inc;
			else
				x_start += x_inc;
		}
	}
}

//! \brief     LCD_DrawRectangle
//! \param[in] None
//! \param[out] None
void LCD_DrawRectangle(uint16_t x_start, uint16_t y_start, uint16_t x_end, uint16_t y_end,uint16_t Color)
{
	LCD_DrawLine(x_start,y_start,x_end,y_start,Color);
	LCD_DrawLine(x_start,y_start,x_start,y_end,Color);
	LCD_DrawLine(x_start,y_end,x_end,y_end,Color);
	LCD_DrawLine(x_end,y_start,x_end,y_end,Color);
}

/* 下述程序仅限于背景为非白色，因为这样可以构造白色棱角光 */
/* 绘制凸起的按钮，即从视觉上看，左边和上边颜色较浅，右边和下边颜色较深，且附带阴影（阴影效果，可绘制两条距离极近的颜色极像的实线） */
//! \brief     LCD_DrawButtonUp
//! \param[in] None
//! \param[out] None
void LCD_DrawButtonUp(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end)
{	
	/* 浅色边 */
	LCD_DrawLine(x_start, y_start, x_end, y_start, WHITE); 
	LCD_DrawLine(x_start, y_start, x_start, y_end, WHITE);
	LCD_DrawLine(x_start+1,y_start+1, x_end, y_start+1, GRAY0);  
	LCD_DrawLine(x_start+1,y_start+1, x_start+1, y_end, GRAY0); 

	/* 深色边 */
	LCD_DrawLine(x_start+1, y_end-1, x_end,y_end-1, GRAY1); 
	LCD_DrawLine(x_start, y_end, x_end, y_end, GRAY2);  
	LCD_DrawLine(x_end-1, y_start+1, x_end-1, y_end, GRAY1);  
	LCD_DrawLine(x_end, y_start,x_end, y_end, GRAY2); 
}

/* 下述程序仅限于背景为非白色，因为这样可以构造白色棱角光 */
/* 绘制凹陷的按钮，即从视觉上看，左边和上边颜色较深，且附带阴影（阴影效果，可绘制两条距离极近的颜色极像的实线），右边和下边颜色较浅 */
//! \brief     LCD_DrawButtonDown
//! \param[in] None
//! \param[out] None
void LCD_DrawButtonDown(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end)
{
	/* 深色边 */
	LCD_DrawLine(x_start, y_start, x_end, y_start, GRAY2);  
	LCD_DrawLine(x_start+1,y_start+1, x_end, y_start+1, GRAY1);  
	LCD_DrawLine(x_start, y_start, x_start, y_end, GRAY2); 
	LCD_DrawLine(x_start+1,y_start+1, x_start+1, y_end, GRAY1);  
	
	/* 浅色边 */
	LCD_DrawLine(x_start, y_end, x_end, y_end, WHITE); 
	LCD_DrawLine(x_end, y_start, x_end, y_end, WHITE);  
	LCD_DrawLine(x_start+1, y_end-1, x_end,y_end-1, GRAY0); 
	LCD_DrawLine(x_end-1, y_start+1, x_end-1, y_end, GRAY0);  
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------
//关于字符和字符串的打印，目前见到的主要是两种方法，第一种如下：
void Gui_DrawFont_GBK16(uint16_t x, uint16_t y, uint16_t fc, uint16_t bc, uint8_t *s)
{
    unsigned char i,j;
    unsigned short k,x0;
    x0=x;

	//只要字符串的字符还不是'\0'('\0'实际上就是数字0)，则一直执行循环
    while(*s)
    {
        if((*s) < 128)//若字符串数组存放的该地址数值并非汉字,形式如0x01=1，因为按照国际码标准，西方字符（即非汉字）每个字节最高位都为0，即小于128
        {
            k=*s;
            if (k==13)//当输入控制字符“回车”时，实现回车功能，一般不会出现这种情况，所以本条语句没什么用
            {
                x=x0;
                y+=16;//换行
            }
            else
            {
                if (k>32)//ASCII字符从空格键开始才有打印的可能，32就是空格键的十进制数值；小于32的在国际标准上属于控制命令，本来就无法显示
                    k-=32;//我们的字库已按十进制大小全部排列好，空格是第一行，用0表示；所以，不要乱改Font.h中字库的位置！
                else
                    k=0;

                for(i=0;i<16;i++)//纵坐标做外循环，是因为取模的时候本身就是一行一行来取，所以这里也要一行一行地来打印
				{
                    for(j=0;j<8;j++)
                    {

                        //下面这段程序之所以k乘16，是因为一个字符等于16个十六进制，按照Font.h的字库顺序来找到相应位置的开头
                        //以字符1为例，此时k=48-32=16，若i=0，则对应Font.h中asc16[]中的16×16=第256个元素，也就是1的第一个十六进制模值；
                        //之后，一行一行试探该行是否有带颜色的像素点，若有，写入颜色数据，若无，则跳过if，直到16行均检查完毕，此时1已打印
                        if(asc16[k*16+i]&(0x80>>j))
                            Gui_DrawPoint(x+j,y+i,fc);
                        //下面这段else的程序是为了形成背景颜色，也就是bc的颜色值，但显示的效果实在影响美感，爱要不要
                        else
                        {
                            if (fc!=bc)
                                Gui_DrawPoint(x+j,y+i,bc);
                        }
                    }
				}
                x+=8;//8×16的字符，当然是每8个横坐标放一个字了！
            }
            s++;
        }
        //不要以为下面这段程序还是8×16的字库，它其实是16×16的，也就是256个像素点，32个字节，32个十六进制数
		//------------------------------------------------------------------------------------------------
		// 不必觉得下面这些if语句很奇怪，因为它是由结构体变量瓜分了hz16[]，观察字库时我们发现，hz16[]前面
		// 会带着一个字符串，还是汉字的。我们知道，一个汉字等于十六进制的两个字节，也就是两个char型的大小。
		// 也就是说，hz16[]每一行都是由这两个字节和这个汉字所对应的32个字节模值构成，在结构体定义下，这两
		// 个字节的值赋给Index[0]和Index[1]，其余32个字节赋给Msk[0]到Msk[31]。所以下面的第一个if语句是为
		// 了判断*s是不是字库里存在的汉字
		//------------------------------------------------------------------------------------------------
        else//一个汉字等于两个字节，按照国际码标准，汉字的每个字节最高位都为1，即其每个字节都必然大于127
        {
            for (k=0;k<hz16_num;k++)
            {
				if ((hz16[k].Index[0]==*(s))&&(hz16[k].Index[1]==*(s+1)))
				{
                    for(i=0;i<16;i++)
                    {
                        for(j=0;j<8;j++)//左边一半汉字的模，对应字库hz16[]中的第偶数个十六进制
                        {
                            if(hz16[k].Msk[i*2]&(0x80>>j))
                                Gui_DrawPoint(x+j,y+i,fc);
                            else
                            {
                                if (fc!=bc)
                                    Gui_DrawPoint(x+j,y+i,bc);
                            }
                        }
                        for(j=0;j<8;j++)//右边一半汉字的模，对应字库hz16[]中的第奇数个十六进制
                        {
                            if(hz16[k].Msk[i*2+1]&(0x80>>j))
                                Gui_DrawPoint(x+j+8,y+i,fc);
                            else
                            {
                                if (fc!=bc)
                                    Gui_DrawPoint(x+j+8,y+i,bc);
                            }
                        }
                    }
                }
              }
            s+=2;x+=16;
        }

    }
}
//第二种---------------------------------------------------------------------------------------------------------------------------
//在指定位置显示一个字符
//x,y:起始坐标
//num:要显示的字符:" "--->"~"
//size:字体大小 12/16/24
//mode:叠加方式(1)还是非叠加方式(0)
//! \brief     LCD_RD_DATA
//! \param[in] None
//! \param[out] None
void LCD_ShowChar(u16 x,u16 y,u8 num,u8 size,u8 mode)
{  							  
    u8 temp,t1,t;
	u16 y0=y;
	u8 csize=(size/8+((size%8)?1:0))*(size/2);		//得到字体一个字符对应点阵集所占的字节数	
	//设置窗口		   
	num=num-' ';//得到偏移后的值
	for(t=0;t<csize;t++)
	{   
		if(size==12)
			temp=asc2_1206[num][t]; 	 	//调用1206字体
		else if(size==16)
			temp=asc2_1608[num][t];	//调用1608字体
		else if(size==24)
			temp=asc2_2412[num][t];	//调用2412字体
		else return;								//没有的字库
		for(t1=0;t1<8;t1++)
		{			    
			if(temp&0x80)
				LCD_Fast_DrawPoint(x,y,POINT_COLOR);
			//else if(mode==0)LCD_Fast_DrawPoint(x,y,BACK_COLOR);
			temp<<=1;
			y++;
			if(y>=lcddev.height)
				return;		//超区域了
			if((y-y0)==size)
			{
				y=y0;
				x++;
				if(x>=lcddev.width)
					return;	//超区域了
				break;
			}
		}  	 
	}  	    	   	 	  
}   
//显示字符串
//x,y:起点坐标
//width,height:区域大小  
//size:字体大小	
//! \brief     LCD_RD_DATA
//! \param[in] None
//! \param[out] None
void LCD_ShowString(u16 x,u16 y,u16 width,u16 height,u8 size,u8 *p)
{         
	u8 x0=x;
	width+=x;
	height+=y;
    while((*p<='~')&&(*p>=' '))//判断是不是非法字符!
    {       
        if(x>=width)
		{
			x=x0;
			y+=size;
		}
        if(y>=height)
			break;//退出
        LCD_ShowChar(x,y,*p,size,0);
        x+=(size>>1);
        p++;
    }  
}
---------------------------------------------------------------------------------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------------------------------------------------
*********************************************************************************************************************
这里介绍一下字符取模的原理。以8×16为例，8行16列，所以共有8×16=128个像素点；以同一行的每8个像素点为一组，构成一个字节。
则128个像素点就有128÷8=16个字节来表示。这就是为什么Font.h中asc16[]数组中每个字符会有16个十六进制数表示的原因。
这里的十六进制是通过另一个方法产生的。在取模时，我们将有颜色的像素点标记为1，没有颜色的像素点标记为0，而这些有颜色的
像素点连在一起就是我们要打印的这个字符的形状。前面说过，8个像素点为一组，那每个像素点就各对应字节的一位，加入第一行第
三个和第八个像素点（从左往右数）有颜色，则对应的十六进制就是0x21（二进制0b0010 0001）。那按照第一行、第二行……的顺序排
列下来，就是一个字符的取模。在Font.h中，asc16[]数组里一个十六进制表示一行像素点（即8个点），16个十六进制表示16行。
*********************************************************************************************************************
----------------------------------------------------------------------------------------------------------------------*/
//! \brief     LCD_Multiwordsprintf
//! \param[in] None
//! \param[out] None
void LCD_Multiwordsprintf(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end,uint8_t font_size,uint16_t font_color,uint8_t mode,uint8_t *str)
{
	uint8_t str_font,font_number,font_word;
	uint8_t font_t,font_j,font_i,font_flag;
	uint16_t x_plox = x_start,y_plox = y_start;
	uint16_t font_line;
	while(*str != '\0')
	{
		font_word = *str;

		if(x_plox >= x_end)		
		{
			if(!mode)					/* 超出界限开启换行 */
			{
				x_plox = x_start;
				y_start += font_size;
				y_plox = y_start;
			}
			else						/* 超出界限结束打印 */
				break;
		}
		
		/* 打印西方字符 */
		if((font_word >= ' ') && (font_word <= '~'))
		{
			font_number = font_word - ' ';
			for(font_t = 0; font_t < font_size; font_t ++)
			{
				if(font_size == 12)
				{
					return;
				}
				else if(font_size == 16)
				{
					font_line = ((uint16_t)font_number << 4);
					str_font = asc16[font_line + font_t];
				}
				else
					return;
				
				for(font_j = 0; font_j < 8; font_j ++)
				{
					if(str_font & 0x80)
						LCD_DrawPoint(x_plox + font_j, y_plox + font_t, font_color);
					str_font <<= 1;
				}
			}
			str ++; 
			x_plox += (font_size >> 1);
		}
		
		/* 打印中国汉字 */
		else if(font_word & 0x80)
		{
			font_flag = 0; 
			for(font_number = 0; font_number < hz_num; font_number ++)
			{
				if(font_size == 16)
				{
					if((*HZ16[font_number] == *(str)) && (*(HZ16[font_number] + 1) == *(str + 1)))
					{
						font_line = ((uint16_t)font_number << 5);
						font_flag = 1;
						break;
					}
				}
				else if(font_size == 24)
				{
					if((*HZ24[font_number] == *(str)) && (*(HZ24[font_number] + 1) == *(str + 1)))
					{
						font_line = ((uint16_t)font_number << 6) + ((uint16_t)font_number << 3);
						font_flag = 1;
						break;
					}
				}
				else
					return;				
			}
			
			if(font_flag)
			{
				font_flag = (font_size >> 3);	/* 借用一下变量font_flag，可以少定义一个8位变量 */
				for(font_t = 0; font_t < font_size; font_t ++)
				{
					for(font_i = 0; font_i < font_flag; font_i ++)
					{
						if(font_size == 16)
						{
							str_font = hz16[font_line + (font_t << 1) + font_i];
						}
						else if(font_size == 24)
						{
							str_font = hz24[font_line + (font_t << 1) + (font_t << 0) + font_i];
						}
						
						for(font_j = 0; font_j < 8; font_j ++)
						{
							if(str_font & 0x80)
								LCD_DrawPoint(x_plox + font_j + (font_i << 3), y_plox + font_t, font_color);
							str_font <<= 1;
						}
					}
				}
				str += 2;
				x_plox += font_size;
			}
		}
		
		/* 若不是结束符，可进入本循环；若也不是西方字符、更不是中文字符，如数字0到9，视为无效，直接跳过。若不在acii表内，直接退出循环 */
		else
		{
			if((font_word > '\0') && (font_word < ' '))
				str ++; 
			else
				break;
		}
	}
}

//! \brief     LCD_Oneimageprintf
//! \param[in] None
//! \param[out] None
void LCD_Oneimageprintf(uint16_t x_start, uint16_t y_start, uint16_t width, uint16_t height, uint8_t *pic)
{	
	uint16_t pic_j;
	uint8_t pic_high, pic_low;

	LCD_SetXY_Windows(x_start, y_start, x_start + width - 1, y_start + height - 1);
	
	for(pic_j = 0; pic_j < width * height; pic_j ++)
	{
		pic_low = *(pic + (pic_j << 1));
		pic_high = *(pic + (pic_j << 1) + 1);
		
		LCD_WriteData_16Bit((pic_high << 8) | pic_low);
	}
}


// end of file
