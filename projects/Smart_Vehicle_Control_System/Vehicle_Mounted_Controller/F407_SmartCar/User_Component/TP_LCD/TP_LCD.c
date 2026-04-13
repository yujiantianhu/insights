// **************************************************************************
// the includes
#include "TP_LCD.h"
#include "math.h"

// **************************************************************************
// the defines

// **************************************************************************
// the globals

// **************************************************************************
// the functions

//! \brief     User_System module initial
//! \param[in] None
//! \param[out] None
void Touch_LCD_initial(void)
{

}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     User_System Pin configure
//! \param[in] None
//! \param[out] None
void Touch_LCD_pinConfigure(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	/*!>General Mode */
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;

	/* Touch  */	
	GPIO_InitStructure.GPIO_Pin = TP_CLK_PIN;
	GPIO_Init(TP_CLK_PORT, &GPIO_InitStructure);	
	
	GPIO_InitStructure.GPIO_Pin = TP_CS_PIN;
	GPIO_Init(TP_CS_PORT, &GPIO_InitStructure);	
	
	GPIO_InitStructure.GPIO_Pin = TP_DIN_PIN;
	GPIO_Init(TP_DIN_PORT, &GPIO_InitStructure);	

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN ;  //输入
	
	GPIO_InitStructure.GPIO_Pin = TP_D0_PIN;
	GPIO_Init(TP_D0_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = TP_IRQ_PIN;
	GPIO_Init(TP_IRQ_PORT, &GPIO_InitStructure);
}

// (2.2) module function configure
//! \brief     User_System function configure
//! \param[in] None
//! \param[out] None
void Touch_LCD_functionConfigure(void)
{

}

// (2.3) module Event configure
//! \brief     User_System Event configure
//! \param[in] None
//! \param[out] None
void Touch_LCD_eventConfigure(void)
{

}
                      
// **************************************************************************
// the API functions
//! \brief     function
//! \param[in] None
//! \param[out] None

/* -------------------------------------------------------------------------------------------------------*
子程序本应包括存储芯片AT24C02写入读取，以及触摸芯片XPT2406的控制，但有时候我们又不希望引入存储芯片，因此，两
部分的程序应该有一个合理而显见的界限。在本次设计中，我们不打算引入AT24C02，但又为避免经常开机校正，故需要
我们在第一次校准后手动记下偏移量具体数值，然后初始化时直接将其赋值给初始偏移量。
*--------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------XPT2046----------------------------------------------------*/
//! \brief     T_LCD_Write_Data
//! \param[in] None
//! \param[out] None
void T_LCD_Write_Data(uint8_t data)
{
	uint8_t tp_i;
	for(tp_i = 8; tp_i > 0; tp_i --)
	{
		if(data & 0x80)
			TP_DIN_SET;
		else
			TP_DIN_CLR;
		data <<= 1;
		TP_CLK_CLR;
		delay_us(1);
		TP_CLK_SET;
	}
}

/* index有两种选择----------------------------------------------------------------
0x90：通道Y+的选择控制字
0xD0：通道X+的选择控制字
当横屏时，二者相反
下方读取的AD值为12位，即十进制4096
--------------------------------------------------------------------------------*/
//! \brief     Read_T_LCD_AD
//! \param[in] None
//! \param[out] None
uint16_t Read_T_LCD_AD(uint8_t index)
{
	uint16_t get_value;
	uint8_t tp_j;
	TP_CLK_CLR;
	TP_DIN_CLR;
	TP_CS_CLR;
	T_LCD_Write_Data(index);
	delay_us(4);
	TP_CLK_CLR;
	delay_us(1);
	TP_CLK_SET;
	delay_us(1);
	TP_CLK_CLR;
	
	for(tp_j = 12; tp_j > 0; tp_j --)
	{
		get_value <<= 1;
		TP_CLK_CLR;
		delay_us(1);   
		TP_CLK_SET;
		if(READ_TP_D0)
		{
			get_value |= 0x01;
		}
	}
	TP_CS_SET;
	
	return get_value;
}

/*  -------------------------------------------------------------------------
读取6次，去掉最大值和最小值，求平均数；Index决定了是读取x坐标还是y坐标
---------------------------------------------------------------------------*/
//! \brief     Read_T_LCD_Oneplox
//! \param[in] None
//! \param[out] None
uint16_t Read_T_LCD_Oneplox(uint8_t index)
{
	uint8_t read_i, read_j;
	uint16_t XYInfor[6], infor_max = 0, infor_min = 0, infor_sum = 0;
	for(read_i = 0; read_i < 6; read_i ++)
	{
		*(XYInfor + read_i) = Read_T_LCD_AD(index);
	}
	infor_min = *XYInfor;	/* 随机赋值，使infor_min具有可比性 */
	for(read_j = 0; read_j < 6; read_j ++)
	{
		if(*(XYInfor + read_j) > infor_max)
		{
			infor_max = *(XYInfor + read_j);
		}
		else if(*(XYInfor + read_j) < infor_min)
		{
			infor_min = *(XYInfor + read_j);
		}
		
		infor_sum += XYInfor[read_j];
	}
	
	infor_sum = infor_sum - infor_max - infor_min;
	infor_sum = (infor_sum >> 2);
	
	return infor_sum;
}

//! \brief     Read_T_LCD_Twoplox
//! \param[in] None
//! \param[out] None
void Read_T_LCD_Twoplox(uint16_t *xplox, uint16_t *yplox)
{
	/* 下述方式虽然简洁明了，但要连续读取多次x坐标后才能读取y坐标，不太好 */
//	*xplox = Read_T_LCD_Oneplox(XIndex);
//	*yplox = Read_T_LCD_Oneplox(YIndex);
	
	/* 下述方式则为同时读取x坐标和y坐标，此法与上述方式不可共存 */
	uint8_t read_i, read_j;
	uint16_t XInfor[6], xinfor_max = 0, xinfor_min = 0, xinfor_sum = 0;
	uint16_t YInfor[6], yinfor_max = 0, yinfor_min = 0, yinfor_sum = 0;
	for(read_i = 0; read_i < 6; read_i ++)
	{
		*(XInfor + read_i) = Read_T_LCD_AD(XIndex);
		delay_us(1);
		*(YInfor + read_i) = Read_T_LCD_AD(YIndex);
		delay_us(1);
	}
	xinfor_min = *XInfor;	/* 随机赋值，使infor_min具有可比性 */
	yinfor_min = *YInfor;
	for(read_j = 0; read_j < 6; read_j ++)
	{
		if(*(XInfor + read_j) > xinfor_max)
		{
			xinfor_max = *(XInfor + read_j);
		}
		else if(*(XInfor + read_j) < xinfor_min)
		{
			xinfor_min = *(XInfor + read_j);
		}
		
		if(*(YInfor + read_j) > yinfor_max)
		{
			yinfor_max = *(YInfor + read_j);
		}
		else if(*(YInfor + read_j) < yinfor_min)
		{
			yinfor_min = *(YInfor + read_j);
		}
		
		xinfor_sum += XInfor[read_j];
		yinfor_sum += YInfor[read_j];
	}
	
	xinfor_sum = xinfor_sum - xinfor_max - xinfor_min;
	yinfor_sum = yinfor_sum - yinfor_max - yinfor_min;
	*xplox = (xinfor_sum >> 2);
	*yplox = (yinfor_sum >> 2);	
}

/* ----------------------------------------------------------------------------------
为提高准确度，多读一次，要求两次读取到的数据在一个范围之内，这里取误差范围为50。
返回正确标志供后续查询
-----------------------------------------------------------------------------------*/
//! \brief     Read_T_LCD_Multiplox
//! \param[in] None
//! \param[out] None
uint8_t Read_T_LCD_Multiplox(uint16_t *xplox, uint16_t *yplox)
{
	uint16_t xplox1, yplox1, xplox2, yplox2;
	
	Read_T_LCD_Twoplox(&xplox1, &yplox1);
	Read_T_LCD_Twoplox(&xplox2, &yplox2);	
	if((abs(xplox1 - xplox2) < 50) && (abs(yplox1 - yplox2) < 50))
	{
		*xplox = ((xplox1 + xplox2) >> 1);
		*yplox = ((yplox1 + yplox2) >> 1);
		return 1;
	}
	else
	{
		return 0;
	}
	
	return 0;
}

/* 以下三段程序用于校正触摸屏，所读取为物理坐标，与正常使用的程序分开 */
/*-----------------------------------------------------------------------------------
画一个十字校正符号   
-----------------------------------------------------------------------------------*/
//! \brief     Read_T_LCD_Ajust_XY
//! \param[in] None
//! \param[out] None
void LCD_DrawTouchLine(uint16_t x_start,uint16_t y_start,uint16_t Color)
{
	LCD_DrawLine(x_start, y_start - 12, x_start, y_start + 13, Color);
	LCD_DrawLine(x_start - 12, y_start, x_start + 13, y_start, Color);
}

/* 该程序用于校准，必须是触屏按下时无反应，松开后返回真 */
//! \brief     Read_T_LCD_Ajust_XY
//! \param[in] None
//! \param[out] None
uint8_t Read_TP_Ajust_Coordinate(uint16_t *xplox, uint16_t *yplox, uint8_t *press_status)
{
	/* 本程序的变量，要么定义为全局变量，要么是静态变量，否则，很容易会因定义初始化而使变量置0 */
	static uint16_t xplox1, yplox1;
	static uint8_t tp_status = 0, tp_flag = 0;
	
	/* 触屏按下，T_IRQ引脚将置低电平，松开则置高电平 */
	if(READ_TP_IRQ)
	{
		Read_T_LCD_Multiplox(&xplox1, &yplox1);

		tp_flag = 1;
		*xplox = xplox1;
		*yplox = yplox1;
	}
	else
	{
		if(tp_flag)
		{
			tp_status = 1;
			tp_flag = 0;
		}	
		else
		{
			tp_status = 0;
		}
	}
	
	*press_status = tp_status;
	
	return tp_status;
}

//! \brief     Read_T_LCD_Ajust_XY
//! \param[in] None
//! \param[out] None
uint8_t Read_T_LCD_Ajust_XY(float *xfac, float *yfac, int16_t *xoff, int16_t *yoff, uint8_t *status)
{
	uint8_t ajust_t, Get_TP_Status;
	uint16_t xplox, yplox;
	uint16_t Pre_Xplox[4], Pre_Yplox[4];
	float facx, facy;
	int16_t offx, offy;
	uint16_t Two_Plox_Sum;
	int16_t Two_Plox_Dev;
	
	LCD_Clear(WHITE);
	LCD_DrawTouchLine(20, 20, RED);
	ajust_t = 0;
	while(ajust_t < 4)
	{
		Get_TP_Status = 0x00;
		Read_TP_Ajust_Coordinate(&xplox, &yplox, &Get_TP_Status);
		if(Get_TP_Status)
		{			
			*(Pre_Yplox + ajust_t) = yplox;
			*(Pre_Xplox + ajust_t) = xplox;
			ajust_t ++;
			
			switch(ajust_t)
			{
				case 1:
					LCD_DrawTouchLine(20, 20, WHITE);
					LCD_DrawTouchLine(X_MAX_PIXEL-20,20,RED);
					break;
				case 2:
					LCD_DrawTouchLine(X_MAX_PIXEL-20,20,WHITE);
					LCD_DrawTouchLine(20,Y_MAX_PIXEL-20,RED);
					break;
				case 3:
					LCD_DrawTouchLine(20,Y_MAX_PIXEL-20,WHITE);
					LCD_DrawTouchLine(X_MAX_PIXEL-20,Y_MAX_PIXEL-20,RED);
					break;
				default:break;
			}
		}
	}
	
	if(ajust_t == 4)
	{
		uint32_t x_temp, y_temp;
		uint16_t f_distance, s_distance;
		float fac;
		ajust_t = 0;
		*status = 0; 
		
		/* 求取水平距离,x1-x2,y1-y2;x3-x4,y3-y4 */
		x_temp = abs(Pre_Xplox[0] - Pre_Xplox[1]);
		y_temp = abs(Pre_Yplox[0] - Pre_Yplox[1]);
		x_temp *= x_temp;
		y_temp *= y_temp;
		f_distance = sqrt(x_temp + y_temp);
		
		x_temp = abs(Pre_Xplox[2] - Pre_Xplox[3]);
		y_temp = abs(Pre_Yplox[2] - Pre_Yplox[3]);
		x_temp *= x_temp;
		y_temp *= y_temp;
		s_distance = sqrt(x_temp + y_temp);		
		
		fac = (float)f_distance / s_distance;
		if((fac < 0.8f) || (fac > 1.05f))
			return 0;
		
		/* 求取垂直距离,x1-x3,y1-y3;x2-x4,y2-y4 */
		x_temp = abs(Pre_Xplox[0] - Pre_Xplox[2]);
		y_temp = abs(Pre_Yplox[0] - Pre_Yplox[2]);
		x_temp *= x_temp;
		y_temp *= y_temp;
		f_distance = sqrt(x_temp + y_temp);
		
		x_temp = abs(Pre_Xplox[1] - Pre_Xplox[3]);
		y_temp = abs(Pre_Yplox[1] - Pre_Yplox[3]);
		x_temp *= x_temp;
		y_temp *= y_temp;
		s_distance = sqrt(x_temp + y_temp);		
		
		fac = (float)f_distance / s_distance;
		if((fac < 0.8f) || (fac > 1.05f))
			return 0;		
		
		/* 求取对角线距离,x2-x3,y2-y3;x1-x4,y1-y4 */
		x_temp = abs(Pre_Xplox[1] - Pre_Xplox[2]);
		y_temp = abs(Pre_Yplox[1] - Pre_Yplox[2]);
		x_temp *= x_temp;
		y_temp *= y_temp;
		f_distance = sqrt(x_temp + y_temp);
		
		x_temp = abs(Pre_Xplox[0] - Pre_Xplox[3]);
		y_temp = abs(Pre_Yplox[0] - Pre_Yplox[3]);
		x_temp *= x_temp;
		y_temp *= y_temp;
		s_distance = sqrt(x_temp + y_temp);		
		
		fac = (float)f_distance / s_distance;
		if((fac < 0.8f) || (fac > 1.05f))
			return 0;
		
/* ----------------------------------------------------------------------------------------------------------------
注：自始至终，数组中存的都是触点电压的AD值
对于本程序，我需要特别说明。上面取点的程序，即校正坐标，都是为了取四个边角的坐标各异的点，是为了以下求取偏移量而设。
对于触摸屏来说，有X+,X-,Y+,Y-四个端口，当要读取触点的x方向的电压AD值时，将X+接电源，X-接地，此时Y+输出该值，根据电
阻分压原理，触点离X+电源越近，距离越小，电阻越小，采集到的电压值亦小，对应的x坐标值也小；y坐标同理，需将Y+接电源，
Y-接地，X+输出触点在y方向的电压值。由此可见，坐标大小（距离）与电压值成正比，电压值越小，则离电源越近，坐标越小；故
设二者关系为：
x = k * Vx + b;		在程序中，facx表示斜率k，offx表示截距b。
y = k * Vy + b;		在程序中，facy表示斜率k，offy表示截距b。
二者各取两个不同点，用两点式的方法求出斜率和截距。如下。
-----------------------------------------------------------------------------------------------------------------*/
		Two_Plox_Sum = Pre_Xplox[1] + Pre_Xplox[0];				/* Vx2 + Vx1 */
		Two_Plox_Dev = Pre_Xplox[1] - Pre_Xplox[0];				/* Vx2 - Vx1 */
		facx = (float)(X_MAX_PIXEL - 40) / Two_Plox_Dev;		/* 斜率k = (x2 - x1)/(Vx2 - Vx1), 路程差/电压AD值差 */
		offx = (X_MAX_PIXEL - (facx * Two_Plox_Sum)) / 2;		/* 截距b = ((x2 + x1) - k * (Vx2 + Vx1)) */
		
		Two_Plox_Sum = Pre_Yplox[2] + Pre_Yplox[0];				/* Vy3 + Vy1 */
		Two_Plox_Dev = Pre_Yplox[2] - Pre_Yplox[0];				/* Vy1 - Vy3 */
		facy = (float)(Y_MAX_PIXEL - 40) / Two_Plox_Dev;		/* 斜率k = (y2 - y1)/(Vy1 - Vy3), 路程差/电压AD值差 */
		offy = (Y_MAX_PIXEL - (facy * Two_Plox_Sum)) / 2;		/* 截距b = ((y2 + y1) - k * (Vy3 + Vy1)) */
		
		*xfac = facx;	*yfac = facy;
		*xoff = offx;	*yoff = offy;
		
		LCD_Clear(WHITE);
		*status = 1;
		
		return 1;
	}
	
	return 0;
}

/* ----------------------------------------------------------------------------------------------------------------
应用层和主程序实际调用函数时，只需调用下面两个程序即可.
*  --------------------------------------------------------------------------------------------------------------*/
//! \brief     TP_LCD_Ajust
//! \param[in] None
//! \param[out] None
void TP_LCD_Ajust(TP_LCD_Coordinate_Typedef *tp_value)
{	
	tp_value->ajust_status = 0;
	/* 直到校正成功为止 */
	while(!tp_value->ajust_status)
	{
		Read_T_LCD_Ajust_XY(&tp_value->x_fac, &tp_value->y_fac, &tp_value->x_off, &tp_value->y_off, &tp_value->ajust_status);
	}
}

/* 触屏无触摸，keystatus为0，有触摸，keystatus为1 */
//! \brief     Read_TP_LCD_KeyStatus
//! \param[in] None
//! \param[out] None
void Read_TP_LCD_KeyStatus(TP_LCD_Coordinate_Typedef *tp_value)
{
	uint16_t xplox1 = 0, yplox1 = 0;
	uint8_t right_flag;
	if(READ_TP_IRQ)
	{
		right_flag = Read_T_LCD_Multiplox(&xplox1, &yplox1);
		if(right_flag)
		{
			tp_value->keystatus = 1;
			xplox1 = xplox1 * tp_value->x_fac + tp_value->x_off;
			yplox1 = yplox1 * tp_value->y_fac + tp_value->y_off;	
			
			tp_value->new_xplox = xplox1;
			tp_value->new_yplox = yplox1;
		}
	}
	else
	{
		if(tp_value->keystatus)
			tp_value->keystatus = 0;
	}
}

// end of file
