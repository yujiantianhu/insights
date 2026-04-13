#ifndef __USER_LCD_H
#define __USER_LCD_H

// **************************************************************************
// the includes

// driver
#include "System.h"

#ifdef __cplusplus
extern "C" {
#endif

/*------- hardware description of the example module   -------------*/
// For example
// The module derived from GPIO
//#define   EXAMPLE_obj   myGpio          //here myGpio is defined in
#define    USE_HORIZONTAL   	0     //1:使用横屏 0:使用竖屏

#define	 	X_PIXEL             240
#define 	Y_PIXEL             320

#if USE_HORIZONTAL
	#define X_MAX_PIXEL	        Y_PIXEL 
	#define Y_MAX_PIXEL	      	X_PIXEL 
#else
	#define X_MAX_PIXEL	      	X_PIXEL 
	#define Y_MAX_PIXEL	        Y_PIXEL 
#endif
   
/* LCD地址结构体 */
typedef struct
{
	uint16_t LCD_REG;
	uint16_t LCD_RAM;
} LCD_BASE_TypeDef;

/* 使用NOR/SRAM的 Bank1.sector1,地址位HADDR[27,26]=00   A18作为数据命令区分线 */
/* 注意设置时STM32内部会右移一位对齐! */			    
#define LCD_BASE_Addr        ((uint32_t)(0x60000000 | 0x00007FFFE))
#define LCD_Addr    	     ((LCD_BASE_TypeDef *) LCD_BASE_Addr)

/*-------------------------------------------------------------------------------------------------
2^26 =0X0400 0000 = 64MB,每个 BANK 有4*64MB = 256MB
64MB:FSMC_Bank1_NORSRAM1:0X6000 0000 ~ 0X63FF FFFF
64MB:FSMC_Bank1_NORSRAM2:0X6400 0000 ~ 0X67FF FFFF
64MB:FSMC_Bank1_NORSRAM3:0X6800 0000 ~ 0X6BFF FFFF
64MB:FSMC_Bank1_NORSRAM4:0X6C00 0000 ~ 0X6FFF FFFF

选择BANK1-BORSRAM3 连接 TFT，地址范围为0X6800 0000 ~ 0X6BFF FFFF
FSMC_A0 接LCD的DC(寄存器/数据选择)脚
寄存器基地址 = 0X6C00 0000
RAM基地址 = 0X6D00 0000 = 0X6C00 0000+2^0*2 = 0X6800 0000 + 0X2 = 0X6800 0002
当选择不同的地址线时，地址要重新计算  
-------------------------------------------------------------------------------------------------*/

/*----------------------- ILI9341 显示屏的 FSMC 参数定义 ----------------------------------------*/
/* FSMC_Bank1_NORSRAM用于LCD命令操作的地址 */
#define      FSMC_Addr_LCD_CMD        	   ((uint32_t)0x68000000)

/* FSMC_Bank1_NORSRAM用于LCD数据操作的地址 */     
#define      FSMC_Addr_LCD_DATA        	   ((uint32_t)0x68000002)

/* 由片选引脚决定的NOR/SRAM块 */
#define      FSMC_Bank1_NORSRAMx           FSMC_Bank1_NORSRAM1

/*----------------------- ILI9341 显示屏8080通讯引脚定义 ----------------------------------------*/
/* 控制信号线 */
#define      FSMC_AF                        GPIO_AF_FSMC
/* 片选，选择NOR/SRAM块 */
#define      FMSC_LCD_CS_PORT               GPIOD
#define      FMSC_LCD_CS_PIN                GPIO_Pin_7
#define      FMSC_LCD_CS_PinSource          GPIO_PinSource7

/* DC引脚，使用FSMC的地址信号控制，本引脚决定了访问LCD时使用的地址 */
/* PD13为FSMC_A18 */

#define      FMSC_LCD_DC_PORT               GPIOD
#define      FMSC_LCD_DC_PIN                GPIO_Pin_13
#define      FMSC_LCD_DC_PinSource          GPIO_PinSource13

/* 写使能 */
#define      FMSC_LCD_WR_PORT               GPIOD
#define      FMSC_LCD_WR_PIN                GPIO_Pin_5
#define      FMSC_LCD_WR_PinSource          GPIO_PinSource5

/* 读使能 */
#define      FMSC_LCD_RD_PORT               GPIOD
#define      FMSC_LCD_RD_PIN                GPIO_Pin_4
#define      FMSC_LCD_RD_PinSource          GPIO_PinSource4

/* 复位引脚 */
//#define      FMSC_LCD_RST_PORT              GPIOF
//#define      FMSC_LCD_RST_PIN               GPIO_Pin_11

/* 背光引脚 */
#define      FMSC_LCD_BLK_PORT              GPIOB
#define      FMSC_LCD_BLK_PIN               GPIO_Pin_1

/* 数据信号线 */
#define      FMSC_LCD_D0_PORT               GPIOD
#define      FMSC_LCD_D0_PIN                GPIO_Pin_14
#define      FMSC_LCD_D0_PinSource          GPIO_PinSource14
  
#define      FMSC_LCD_D1_PORT               GPIOD
#define      FMSC_LCD_D1_PIN                GPIO_Pin_15
#define      FMSC_LCD_D1_PinSource          GPIO_PinSource15
  
#define      FMSC_LCD_D2_PORT               GPIOD
#define      FMSC_LCD_D2_PIN                GPIO_Pin_0
#define      FMSC_LCD_D2_PinSource          GPIO_PinSource0

#define      FMSC_LCD_D3_PORT               GPIOD
#define      FMSC_LCD_D3_PIN                GPIO_Pin_1
#define      FMSC_LCD_D3_PinSource          GPIO_PinSource1
 
#define      FMSC_LCD_D4_PORT               GPIOE
#define      FMSC_LCD_D4_PIN                GPIO_Pin_7
#define      FMSC_LCD_D4_PinSource          GPIO_PinSource7
 
#define      FMSC_LCD_D5_PORT               GPIOE
#define      FMSC_LCD_D5_PIN                GPIO_Pin_8
#define      FMSC_LCD_D5_PinSource          GPIO_PinSource8
  
#define      FMSC_LCD_D6_PORT               GPIOE
#define      FMSC_LCD_D6_PIN                GPIO_Pin_9
#define      FMSC_LCD_D6_PinSource          GPIO_PinSource9

#define      FMSC_LCD_D7_PORT               GPIOE
#define      FMSC_LCD_D7_PIN                GPIO_Pin_10
#define      FMSC_LCD_D7_PinSource          GPIO_PinSource10

#define      FMSC_LCD_D8_PORT               GPIOE
#define      FMSC_LCD_D8_PIN                GPIO_Pin_11
#define      FMSC_LCD_D8_PinSource          GPIO_PinSource11
 
#define      FMSC_LCD_D9_PORT               GPIOE
#define      FMSC_LCD_D9_PIN                GPIO_Pin_12
#define      FMSC_LCD_D9_PinSource          GPIO_PinSource12
  
#define      FMSC_LCD_D10_PORT              GPIOE
#define      FMSC_LCD_D10_PIN               GPIO_Pin_13
#define      FMSC_LCD_D10_PinSource         GPIO_PinSource13
 
#define      FMSC_LCD_D11_PORT              GPIOE
#define      FMSC_LCD_D11_PIN               GPIO_Pin_14
#define      FMSC_LCD_D11_PinSource         GPIO_PinSource14

#define      FMSC_LCD_D12_PORT              GPIOE
#define      FMSC_LCD_D12_PIN               GPIO_Pin_15
#define      FMSC_LCD_D12_PinSource         GPIO_PinSource15
 
#define      FMSC_LCD_D13_PORT              GPIOD
#define      FMSC_LCD_D13_PIN               GPIO_Pin_8
#define      FMSC_LCD_D13_PinSource         GPIO_PinSource8

#define      FMSC_LCD_D14_PORT              GPIOD
#define      FMSC_LCD_D14_PIN               GPIO_Pin_9
#define      FMSC_LCD_D14_PinSource         GPIO_PinSource9
  
#define      FMSC_LCD_D15_PORT              GPIOD
#define      FMSC_LCD_D15_PIN               GPIO_Pin_10
#define      FMSC_LCD_D15_PinSource         GPIO_PinSource10

#define		LCD_LED_SET  	FMSC_LCD_BLK_PORT->BSRRL = FMSC_LCD_BLK_PIN  
#define		LCD_LED_CLR  	FMSC_LCD_BLK_PORT->BSRRH = FMSC_LCD_BLK_PIN 

//画笔颜色
#define 	WHITE         	 0xFFFF
#define 	BLACK         	 0x0000	  
#define 	BLUE         	 0x001F  
#define 	BRED             0XF81F
#define 	GRED 			 0XFFE0
#define 	GBLUE			 0X07FF
#define 	RED           	 0xF800
#define 	MAGENTA       	 0xF81F
#define 	GREEN         	 0x07E0
#define 	CYAN          	 0x7FFF
#define 	YELLOW        	 0xFFE0
#define 	BROWN 			 0XBC40 	//棕色
#define 	BRRED 			 0XFC07 	//棕红色
#define 	GRAY  			 0X8430 	//灰色
//GUI颜色

#define 	GRAY0  		     0xEF7D   	//灰色0 3165 00110 001011 00101
#define	 	GRAY1   		 0x8410     //灰色1      00000 000000 00000
#define 	GRAY2  		     0x4208     //灰色2 	 11111 111110 11111

#define 	DARKBLUE      	 0X01CF		//深蓝色
#define 	LIGHTBLUE      	 0X7D7C		//浅蓝色  
#define 	GRAYBLUE       	 0X5458 	//灰蓝色
//以上三色为PANEL的颜色 
 
#define 	LIGHTGREEN     	 0X841F 	//浅绿色
//#define	 LIGHTGRAY        0XEF5B 	//浅灰色(PANNEL)
#define 	LGRAY 			 0XC618 	//浅灰色(PANNEL),窗体背景色

#define 	LGRAYBLUE        0XA651 	//浅灰蓝色(中间层颜色)
#define		LBBLUE           0X2B12		//浅棕蓝色(选择条目的反色)

#define 	font_size12		 12
#define 	font_size16		 16
#define 	font_size24		 24
#define 	font_size32		 32

#define	 	enter_mode		 0
#define 	end_mode		 1

#define 	pic_width40		 40
#define 	pic_height40	 40
	    	
/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
/*!> Basic Driver */
void LCD_WriteIndex(uint16_t Index);
void LCD_WriteData(uint16_t Data);
void LCD_WriteInfor(uint16_t Index, uint16_t Data);
void LCD_SetXY_Windows(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end);
void LCD_DrawPoint(uint16_t x,uint16_t y,uint16_t Data);
void LCD_Clear(uint16_t Color);
void LCD_ClearWindows(uint16_t x0,uint16_t y0,uint16_t x1,uint16_t y1,uint16_t Color);

void LCD_DrawLine(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end,uint16_t Color);
void LCD_DrawRectangle(uint16_t x_start, uint16_t y_start, uint16_t x_end, uint16_t y_end,uint16_t Color);
void LCD_DrawButtonUp(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end);
void LCD_DrawButtonDown(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end);
void LCD_Multiwordsprintf(uint16_t x_start, uint16_t y_start, uint16_t x_end, uint16_t y_end,uint8_t font_size,uint16_t font_color,uint8_t mode,uint8_t *str);
void LCD_Oneimageprintf(uint16_t x_start, uint16_t y_start, uint16_t width, uint16_t height, uint8_t *pic);
void LCD_Numberprintf(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end,uint8_t font_size,uint16_t font_color,uint8_t mode,float num);

/*------- Globals of the example module   -------------*/
// the globals

//! \brief Defines the Variable

/*------- end of globals  -------------*/

/*------- Defines of the example module   -------------*/
// the defines

//! \brief Defines the constant
//#define EXAMPLE_DEF

/*------- end of defines  -------------*/

// the function prototypes
//
// (1) module Initial
//! \brief     FSMC_LCD module initial
//! \param[in] None
//! \param[out] None
extern void User_LCD_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     FSMC_LCD Pin configure
//! \param[in] None
//! \param[out] None
extern void User_LCD_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     FSMC_LCD function configure
//! \param[in] None
//! \param[out] None
extern void User_LCD_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     FSMC_LCD Event configure
//! \param[in] None
//! \param[out] None
extern void User_LCD_eventConfigure(void);
//
/*******************************************/


#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition

