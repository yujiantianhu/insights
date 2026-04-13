/*--------------------------------------------------------------------------*/
/* the includes */
#include "User_LCD.h"
#include "font.h" 

/*--------------------------------------------------------------------------*/
/* the defines */

/*--------------------------------------------------------------------------*/
/* the globals */

/*--------------------------------------------------------------------------*/
/* the functions */

// (1) module Initial
//! \brief     FSMC_LCD module initial
//! \param[in] None
//! \param[out] None
void User_LCD_initial(void)
{ 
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
		//LCD_WriteData(0xE8);//横屏参数，E8，二进制11101000
		 //LCD_WriteIndex(0x28);
	#else
		 //LCD_WriteData(0x48);//竖屏参数，48，二进制01001000
		 //LCD_WriteData(0x08);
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

	delay_ms(120);
	LCD_WriteIndex(0x29);  	//Display on
	
	LCD_Clear(WHITE);
	LCD_LED_SET;
}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     FSMC_LCD Pin configure
//! \param[in] None
//! \param[out] None
void User_LCD_pinConfigure(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	
	/*!>General Mode */
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	
	/*!>General Purpose */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	/*!>BLK */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_BLK_PIN;
	GPIO_Init(FMSC_LCD_BLK_PORT, &GPIO_InitStructure);

	/*!>AF Purpose */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	/*!>CS */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_CS_PIN;
	GPIO_Init(FMSC_LCD_CS_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_CS_PORT, FMSC_LCD_CS_PinSource, FSMC_AF); 
	/*!>DC */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_DC_PIN;
	GPIO_Init(FMSC_LCD_DC_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_DC_PORT, FMSC_LCD_DC_PinSource, FSMC_AF);
	/*!>WR */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_WR_PIN;
	GPIO_Init(FMSC_LCD_WR_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_WR_PORT, FMSC_LCD_WR_PinSource, FSMC_AF);
	/*!>RD */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_RD_PIN;
	GPIO_Init(FMSC_LCD_RD_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_RD_PORT, FMSC_LCD_RD_PinSource, FSMC_AF);
	
	/*!>D0 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D0_PIN;
	GPIO_Init(FMSC_LCD_D0_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D0_PORT, FMSC_LCD_D0_PinSource, FSMC_AF);
	/*!>D1 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D1_PIN;
	GPIO_Init(FMSC_LCD_D1_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D1_PORT, FMSC_LCD_D1_PinSource, FSMC_AF);
	/*!>D2 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D2_PIN;
	GPIO_Init(FMSC_LCD_D2_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D2_PORT, FMSC_LCD_D2_PinSource, FSMC_AF);
	/*!>D3 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D3_PIN;
	GPIO_Init(FMSC_LCD_D3_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D3_PORT, FMSC_LCD_D3_PinSource, FSMC_AF);
	/*!>D4 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D4_PIN;
	GPIO_Init(FMSC_LCD_D4_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D4_PORT, FMSC_LCD_D4_PinSource, FSMC_AF);
	/*!>D5 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D5_PIN;
	GPIO_Init(FMSC_LCD_D5_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D5_PORT, FMSC_LCD_D5_PinSource, FSMC_AF);
	/*!>D6 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D6_PIN;
	GPIO_Init(FMSC_LCD_D6_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D6_PORT, FMSC_LCD_D6_PinSource, FSMC_AF);
	/*!>D7 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D7_PIN;
	GPIO_Init(FMSC_LCD_D7_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D7_PORT, FMSC_LCD_D7_PinSource, FSMC_AF);
	/*!>D8 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D8_PIN;
	GPIO_Init(FMSC_LCD_D8_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D8_PORT, FMSC_LCD_D8_PinSource, FSMC_AF);
	/*!>D9 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D9_PIN;
	GPIO_Init(FMSC_LCD_D9_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D9_PORT, FMSC_LCD_D9_PinSource, FSMC_AF);
	/*!>D10 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D10_PIN;
	GPIO_Init(FMSC_LCD_D10_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D10_PORT, FMSC_LCD_D10_PinSource, FSMC_AF);
	/*!>D11 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D11_PIN;
	GPIO_Init(FMSC_LCD_D11_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D11_PORT, FMSC_LCD_D11_PinSource, FSMC_AF);
	/*!>D12 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D12_PIN;
	GPIO_Init(FMSC_LCD_D12_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D12_PORT, FMSC_LCD_D12_PinSource, FSMC_AF);
	/*!>D13 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D13_PIN;
	GPIO_Init(FMSC_LCD_D13_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D13_PORT, FMSC_LCD_D13_PinSource, FSMC_AF);
	/*!>D14 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D14_PIN;
	GPIO_Init(FMSC_LCD_D14_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D14_PORT, FMSC_LCD_D14_PinSource, FSMC_AF);
	/*!>D15 */
	GPIO_InitStructure.GPIO_Pin = FMSC_LCD_D15_PIN;
	GPIO_Init(FMSC_LCD_D15_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(FMSC_LCD_D15_PORT, FMSC_LCD_D15_PinSource, FSMC_AF);
}

// (2.2) module function configure
//! \brief     FSMC_LCD function configure
//! \param[in] None
//! \param[out] None
void User_LCD_functionConfigure(void)
{
	FSMC_NORSRAMInitTypeDef 	   FSMC_NORSRAMInitStructure;
	FSMC_NORSRAMTimingInitTypeDef  readWriteTiming; 
	FSMC_NORSRAMTimingInitTypeDef  writeTiming;
	
	// 地址建立时间（ADDSET）为16个HCLK 1/168M=6ns*16=96ns	
	readWriteTiming.FSMC_AddressSetupTime = 0XF;
	// 地址保持时间（ADDHLD）模式A未用到		
	readWriteTiming.FSMC_AddressHoldTime = 0x00;	
	// 数据保存时间为60个HCLK	=6*60=360ns	
	readWriteTiming.FSMC_DataSetupTime = 60;			
	readWriteTiming.FSMC_BusTurnAroundDuration = 0x00;
	readWriteTiming.FSMC_CLKDivision = 0x00;
	readWriteTiming.FSMC_DataLatency = 0x00;
	// 模式A 
	readWriteTiming.FSMC_AccessMode = FSMC_AccessMode_A;	 
    
	// 地址建立时间（ADDSET）为9个HCLK =54ns 
	writeTiming.FSMC_AddressSetupTime =9;	 
	// 地址保持时间（ADDHLD）模式A未用到				
	writeTiming.FSMC_AddressHoldTime = 0x00;	
	// 数据保存时间为6ns*9个HCLK=54ns	
	writeTiming.FSMC_DataSetupTime = 8;		 
	writeTiming.FSMC_BusTurnAroundDuration = 0x00;
	writeTiming.FSMC_CLKDivision = 0x00;
	writeTiming.FSMC_DataLatency = 0x00;
	// 模式A 
	writeTiming.FSMC_AccessMode = FSMC_AccessMode_A;	 

	// 这里我们使用NE1 
	FSMC_NORSRAMInitStructure.FSMC_Bank = FSMC_Bank1_NORSRAMx;
	// 不复用数据地址
	FSMC_NORSRAMInitStructure.FSMC_DataAddressMux = FSMC_DataAddressMux_Disable; 
	// FSMC_MemoryType_SRAM;  //SRAM   
	FSMC_NORSRAMInitStructure.FSMC_MemoryType = FSMC_MemoryType_SRAM;
	// 存储器数据宽度为16bit   
	FSMC_NORSRAMInitStructure.FSMC_MemoryDataWidth = FSMC_MemoryDataWidth_16b;
	// FSMC_BurstAccessMode_Disable; 
	FSMC_NORSRAMInitStructure.FSMC_BurstAccessMode = FSMC_BurstAccessMode_Disable;
	FSMC_NORSRAMInitStructure.FSMC_WaitSignalPolarity = FSMC_WaitSignalPolarity_Low;
	FSMC_NORSRAMInitStructure.FSMC_AsynchronousWait = FSMC_AsynchronousWait_Disable; 
	FSMC_NORSRAMInitStructure.FSMC_WrapMode = FSMC_WrapMode_Disable;   
	FSMC_NORSRAMInitStructure.FSMC_WaitSignalActive = FSMC_WaitSignalActive_BeforeWaitState;  
	// 存储器写使能
	FSMC_NORSRAMInitStructure.FSMC_WriteOperation = FSMC_WriteOperation_Enable;
	FSMC_NORSRAMInitStructure.FSMC_WaitSignal = FSMC_WaitSignal_Disable;   
	// 读写使用不同的时序
	FSMC_NORSRAMInitStructure.FSMC_ExtendedMode = FSMC_ExtendedMode_Enable; 
	FSMC_NORSRAMInitStructure.FSMC_WriteBurst = FSMC_WriteBurst_Disable; 
	// 读写时序
	FSMC_NORSRAMInitStructure.FSMC_ReadWriteTimingStruct = &readWriteTiming;
	// 写时序
	FSMC_NORSRAMInitStructure.FSMC_WriteTimingStruct = &writeTiming;  

	// 初始化FSMC配置
	FSMC_NORSRAMInit(&FSMC_NORSRAMInitStructure);  

	// 使能BANK1 
	FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAMx, ENABLE);  
	
	/* 如果是9341,则设置WR时序为最快 */
	/* 重新配置写时序控制寄存器的时序 */   	 
	/* 地址建立时间（ADDSET）清零 */	 		
	FSMC_Bank1E->BWTR[6] &= ~(0XF << 0);
	/* 数据保存时间清零 */
	FSMC_Bank1E->BWTR[6] &= ~(0XF << 8);
	/* 地址建立时间（ADDSET）为3个HCLK =18ns */ 	 
	FSMC_Bank1E->BWTR[6] |= 3 << 0;		
	/* 数据保存时间为6ns*3个HCLK=18ns */
	FSMC_Bank1E->BWTR[6] |= 2 << 8; 	
}

// (2.3) module Event configure
//! \brief     FSMC_LCD Event configure
//! \param[in] None
//! \param[out] None
void User_LCD_eventConfigure(void)
{

}

// **************************************************************************
// the API functions
//! \brief     example
//! \param[in] led
//! \param[out] None
/*
void example(void)
{
}
*/

/*-------------------------------------------------------------------------------------
									Basic Driver
-------------------------------------------------------------------------------------*/
//! \brief     LCD_WriteIndex
//! \param[in] led
//! \param[out] None
void LCD_WriteIndex(uint16_t Index)
{
	LCD_Addr->LCD_REG = Index;
}

//! \brief     LCD_WriteData
//! \param[in] led
//! \param[out] None
void LCD_WriteData(uint16_t Data)
{
	LCD_Addr->LCD_RAM = Data;
}

//! \brief     LCD_WriteInfor
//! \param[in] led
//! \param[out] None
void LCD_WriteInfor(uint16_t Index, uint16_t Data)
{
	LCD_WriteIndex(Index);
	LCD_WriteData(Data);
}

//! \brief     LCD_SetXY_Windows
//! \param[in] None
//! \param[out] None
void LCD_SetXY_Windows(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end)
{
	LCD_WriteIndex(0x2A);
	LCD_WriteData(x_start >> 8);
	LCD_WriteData(x_start & 0xFF);
	LCD_WriteData((x_end - 1) >> 8);
	LCD_WriteData((x_end - 1) & 0xFF);
	
	LCD_WriteIndex(0x2B);
	LCD_WriteData(y_start >> 8);
	LCD_WriteData(y_start & 0xFF);
	LCD_WriteData((y_end - 1) >> 8);
	LCD_WriteData((y_end - 1) & 0xFF);
	
	LCD_WriteIndex(0x2c);
}

//! \brief     Draw a Point
//! \param[in] None
//! \param[out] None
void LCD_DrawPoint(uint16_t x,uint16_t y,uint16_t Data)
{
	LCD_SetXY_Windows(x,y,x+1,y+1);
	LCD_WriteData(Data);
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
			LCD_WriteData(Color);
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
			LCD_WriteData(Color);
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
				font_flag = (font_size >> 3);	/* 借用一下变量font_flag，可以少定义一个8位变量。中文字符三个字节 */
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
		
		LCD_WriteData((pic_high << 8) | pic_low);
	}
}

/*------------------------------------------------------------------------
float型是8位有效数字，如1234567.8, 1.2345678等，超出8位，则数据将会被和谐
------------------------------------------------------------------------*/
//! \brief     LCD_Numberprintf
//! \param[in] None
//! \param[out] None
void LCD_Numberprintf(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end,uint8_t font_size,uint16_t font_color,uint8_t mode,float num)
{
	uint8_t Num_Array[12] = {0}, integrater_array[12] = {0};
	uint8_t int_j = 0, int_k = 0, _sign = 0, _point_num = 0;
	uint32_t _integrater = 0;						/* 整数部分 */
	float _point = num;								/* 小数部分 */
	
	while(_point != (int)_point)
	{
		_point = _point * 10;
		_point_num ++;
	}
	
	if(num < 0.0f)
	{
		_sign = 1;
		num = -num;
	}
	_integrater = num;
	_point = num - _integrater * 1.0f;
	
	do
	{
		int_j = _integrater % 10;						/* 取个位，如1234 % 10 = 4 */
		_integrater = (_integrater - int_j) / 10;		/* 减少最低位，如（1234 - 4） / 10 = 123 */
		*(integrater_array + int_k) = int_j + '0';		/* 原数值逆序存放，如原数值为1234，则存为4321 */
		int_k ++;
	}while(_integrater > 0);							/* 当integrater_num = 0时跳出循环 */
	
	if(_sign)
	{
		*(integrater_array + int_k) = '-';
		int_k ++;
	}
	uint8_t int_t, int_i;
	int_t = int_k;
	for(int_i = 0; int_i < int_k; int_i ++)				/* 逆序转顺序，如4321，则转为1234 */
	{
		*(Num_Array + int_i) = *(integrater_array + int_t - 1);
		int_t --;
	}
	
	if(_point != 0.0f)
	{
		*(Num_Array + int_k) = '.';
		int_k ++;
		int_t = int_k - 1;
		while(_point != 0.0f)							/* 当_point = 0时跳出循环 */
		{
			int_j = _point * 10;						/* 取最高位，如0.1234 * 10 = 1.234；或0.0123 * 10 = 0.123 */
			_point = _point * 10 - int_j;				/* 减少最高位，如0.1234 * 10 - 1 = 0.234；或0.0123 * 10 - 0 = 0.123 */
			if((int_k - int_t) > _point_num)
			{
				if(int_j == 9) 
				{
					*(Num_Array + int_k - 1) += 1;
					break;
				}
				else if(int_j == 0)
				{
					break;
				}
			}
			else
				*(Num_Array + int_k) = int_j + '0';			/* 原数值顺序存放，如原数值0.1234，则存为1234 */
			int_k ++;
			if(int_k > 9)
				break;
		}
	}
	
	*(Num_Array + int_k) = '\0';

	LCD_Multiwordsprintf(x_start, y_start, x_end, y_end, font_size, font_color, mode, Num_Array);
}


// end of file
