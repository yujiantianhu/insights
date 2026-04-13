#ifndef _TP_LCD_H
#define _TP_LCD_H

// **************************************************************************
// the includes

// driver
#include "System.h"
#include "User_LCD.h"

#ifdef __cplusplus
extern "C" {
#endif

/*------- hardware description of the example module   -------------*/
// For example
// The module derived from GPIO
//#define   EXAMPLE_obj   myGpio          //here myGpio is defined in
#define TP_CLK_PORT				GPIOB
#define TP_CLK_PIN				GPIO_Pin_13

#define TP_CS_PORT				GPIOB
#define TP_CS_PIN				GPIO_Pin_12

#define TP_DIN_PORT				GPIOB
#define TP_DIN_PIN				GPIO_Pin_15

#define TP_D0_PORT				GPIOB
#define TP_D0_PIN				GPIO_Pin_14

#define TP_IRQ_PORT				GPIOC
#define TP_IRQ_PIN				GPIO_Pin_5

#define TP_CLK_SET				TP_CLK_PORT->BSRRL = TP_CLK_PIN
#define TP_CS_SET				TP_CS_PORT->BSRRL = TP_CS_PIN
#define	TP_DIN_SET				TP_DIN_PORT->BSRRL = TP_DIN_PIN

#define TP_CLK_CLR				TP_CLK_PORT->BSRRH = TP_CLK_PIN
#define TP_CS_CLR				TP_CS_PORT->BSRRH = TP_CS_PIN
#define	TP_DIN_CLR				TP_DIN_PORT->BSRRH = TP_DIN_PIN

#define	READ_TP_D0				((TP_D0_PORT->IDR & TP_D0_PIN) != 0)
#define	READ_TP_IRQ				((TP_IRQ_PORT->IDR & TP_IRQ_PIN) == 0)

#if USE_HORIZONTAL
	#define XIndex				0x90
	#define YIndex				0xD0
#else
	#define XIndex				0xD0
	#define YIndex				0x90
#endif

/*------- Globals of the example module   -------------*/
// the globals

//! \brief Defines the Variable
typedef struct
{
	/* 以下六个为旧值 */
	uint16_t pre_xplox;
	uint16_t pre_yplox;	
	float pre_xfac;
	float pre_yfac;
	int16_t pre_xoff;
	int16_t pre_yoff;
	
	uint16_t new_xplox;
	uint16_t new_yplox;
	float x_fac;
	float y_fac;
	int16_t x_off;
	int16_t y_off;
	uint8_t keystatus;
	uint8_t ajust_status;
}TP_LCD_Coordinate_Typedef;

/*------- end of globals  -------------*/

/*------- Defines of the example module   -------------*/
// the defines

//! \brief Defines the constant
//#define EXAMPLE_DEF
#define TPLCD_Value_Initial		{ 0, 0,						     \
								  0.064892, -0.092942, -17, 340, \
								  0, 0, 						 \
								  0.064892, -0.092942, -17, 340, \
								  0, 0						     }
/* 上述宏定义，第九到第十二个值，是触摸屏经校正后得到的，若因有异情况致使偏移量失准而需重新校正，此四值需修改更新为新值 */
								  
/*------- end of defines  -------------*/

/*------- API description of the example module   -------------*/
// EXAMPLE API
// the function prototypes
//! \brief     EXAMPLE API
//! \param[in] None
//! \param[out] None
//extern void EXAMPLE_API(void);	
void T_LCD_Write_Data(uint8_t data);
uint16_t Read_T_LCD_AD(uint8_t index);
uint16_t Read_T_LCD_Oneplox(uint8_t index);
void Read_T_LCD_Twoplox(uint16_t *xplox, uint16_t *yplox);
uint8_t Read_T_LCD_Multiplox(uint16_t *xplox, uint16_t *yplox);
void LCD_DrawTouchLine(uint16_t x_start,uint16_t y_start,uint16_t Color);
uint8_t Read_TP_Ajust_Coordinate(uint16_t *xplox, uint16_t *yplox, uint8_t *press_status);
uint8_t Read_T_LCD_Ajust_XY(float *xfac, float *yfac, int16_t *xoff, int16_t *yoff, uint8_t *ajust_sta);

extern void TP_LCD_Ajust(TP_LCD_Coordinate_Typedef *tp_value);
extern void Read_TP_LCD_KeyStatus(TP_LCD_Coordinate_Typedef *tp_value);

// the function prototypes
//
// (1) module Initial
//! \brief     LED_GPIO module initial
//! \param[in] None
//! \param[out] None
extern void Touch_LCD_initial(void);
//
// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
extern void Touch_LCD_pinConfigure(void);
//
// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
extern void Touch_LCD_functionConfigure(void);
//
// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
extern void Touch_LCD_eventConfigure(void);
//
/*******************************************/

#ifdef __cplusplus
}
#endif // extern "C"

#endif  // end of definition

