#ifndef __USER_LCD_H
#define __USER_LCD_H

// **************************************************************************
// the includes
#include <stdint.h>

// driver
#include "System.h"

#ifdef __cplusplus
extern "C" {
#endif

/*------- hardware description of the example module   -------------*/
// For example
// The module derived from GPIO
//#define   EXAMPLE_obj   myGpio          //here myGpio is defined in
#define    TFT_USE_SPI     	    1     //使用SPI给TFT发送数据
#define    USE_SPI_DMA    	    1	  //使用DMA与SPI结合给TFT发送数据
#define    USE_HORIZONTAL   	1     //使用横屏
#define    lcdlev_ILI9341       1

#if lcdlev_ILI9341
	#define X_PIXEL             240
	#define Y_PIXEL             320
#else
	#define X_PIXEL             128
	#define Y_PIXEL             128
#endif

#if USE_HORIZONTAL
	#define X_MAX_PIXEL	        Y_PIXEL 
	#define Y_MAX_PIXEL	      	X_PIXEL 
#else
	#define X_MAX_PIXEL	      	X_PIXEL /*128 */
	#define Y_MAX_PIXEL	        Y_PIXEL /*128 */
#endif

#if TFT_USE_SPI
	#define SPI_Type_x			SPI1
	#define SPI_SpeedSet 		SPI_BaudRatePrescaler_2
#endif

#if USE_SPI_DMA
	#define DMAx_Channel_x		DMA1_Channel3
	#define DMAx_Base_Addr		(uint32_t)&SPI1->DR
#endif

/*----------------------------------------------------*/
#define SPI_LCD_MOSI_PORT            GPIOA   
#define SPI_LCD_MOSI_PIN             GPIO_Pin_7                                    

#define SPI_LCD_MISO_PORT            GPIOA   
#define SPI_LCD_MISO_PIN             GPIO_Pin_6    

#define SPI_LCD_CLK_PORT             GPIOA   
#define SPI_LCD_CLK_PIN              GPIO_Pin_5  

#define LCD_DC_PORT        		     GPIOB   
#define LCD_DC_PIN          	     GPIO_Pin_7  

#define LCD_CS_PORT        		     GPIOB   
#define LCD_CS_PIN          	     GPIO_Pin_8 

#define LCD_LED_PORT        	     GPIOB   
#define LCD_LED_PIN          	     GPIO_Pin_12 

#define LCD_RST_PORT        		 GPIOC   
#define LCD_RST_PIN          	     GPIO_Pin_10  

/*----------------------------------------------------*/
#define LCD_SCK_PORT        		 GPIOC   
#define LCD_SCK_PIN          	     GPIO_Pin_8 

#define LCD_SDI_PORT        		 GPIOC   
#define LCD_SDI_PIN          	     GPIO_Pin_9  
/*----------------------------------------------------*/
//#define LCD_SDO_PORT        		 GPIOA   
//#define LCD_SDO_PIN          	     GPIO_Pin_8  

#define RED  			 0xf800
#define GREEN			 0x07e0
#define BLUE 			 0x001f
#define WHITE			 0xffff
#define BLACK			 0x0000
#define YELLOW  		 0xFFE0
#define GRAY0  		     0xEF7D   		//灰色0 3165 00110 001011 00101
#define GRAY1   		 0x8410      	//灰色1      00000 000000 00000
#define GRAY2  		     0x4208      	//灰色2 	 11111 111110 11111
 
#define BRED             0XF81F
#define GRED 			 YELLOW
#define GBLUE			 0X07FF
#define MAGENTA       	 0xF81F
#define CYAN          	 0x7FFF
#define BROWN 			 0XBC40 	//棕色
#define BRRED 			 0XFC07 	//棕红色
#define GRAY  			 0X8430 	//灰色

#define DARKBLUE      	 0X01CF		//深蓝色
#define LIGHTBLUE      	 0X7D7C		//浅蓝色  
#define GRAYBLUE       	 0X5458 	//灰蓝色
//以上三色为PANEL的颜色 
 
#define LIGHTGREEN     	 0X841F 	//浅绿色
//#define LIGHTGRAY        0XEF5B 	//浅灰色(PANNEL)
#define LGRAY 			 0XC618 	//浅灰色(PANNEL),窗体背景色

#define LGRAYBLUE        0XA651 	//浅灰蓝色(中间层颜色)
#define	LBBLUE           0X2B12		//浅棕蓝色(选择条目的反色)

//液晶控制口置1操作语句宏定义
#define	LCD_SCL_SET  	LCD_SCK_PORT->BSRR = LCD_SCK_PIN    
#define	LCD_SDA_SET  	LCD_SDI_PORT->BSRR = LCD_SDI_PIN   
#define	LCD_CS_SET  	LCD_CS_PORT->BSRR = LCD_CS_PIN  
  
#define	LCD_LED_SET  	LCD_LED_PORT->BSRR = LCD_LED_PIN   
#define	LCD_RS_SET  	LCD_DC_PORT->BSRR = LCD_DC_PIN 
#define	LCD_RST_SET  	LCD_RST_PORT->BSRR = LCD_RST_PIN 
//液晶控制口置0操作语句宏定义
#define	LCD_SCL_CLR  	LCD_SCK_PORT->BRR = LCD_SCK_PIN  
#define	LCD_SDA_CLR  	LCD_SDI_PORT->BRR = LCD_SDI_PIN 
#define	LCD_CS_CLR  	LCD_CS_PORT->BRR = LCD_CS_PIN 
    
#define	LCD_LED_CLR  	LCD_LED_PORT->BRR = LCD_LED_PIN 
#define	LCD_RST_CLR  	LCD_RST_PORT->BRR = LCD_RST_PIN
#define	LCD_RS_CLR  	LCD_DC_PORT->BRR = LCD_DC_PIN 

#define font_size12		12
#define font_size16		16
#define font_size24		24
#define font_size32		32

#define enter_mode		0
#define end_mode		1

#define pic_width40		40
#define pic_height40	40

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);
void SPI_WriteData(uint8_t Data);
void LCD_WriteIndex(uint8_t Index);
void LCD_WriteData(uint8_t Data);
void LCD_WriteData_16Bit(uint16_t Data);
void LCD_Reset(void);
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
//! \brief     SPI_LCD module initial
//! \param[in] None
//! \param[out] None
extern void User_LCD_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     SPI_LCD Pin configure
//! \param[in] None
//! \param[out] None
extern void User_LCD_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     SPI_LCD function configure
//! \param[in] None
//! \param[out] None
extern void User_LCD_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     SPI_LCD Event configure
//! \param[in] None
//! \param[out] None
extern void User_LCD_eventConfigure(void);
//
/*******************************************/


#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition
