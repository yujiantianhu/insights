/*--------------------------------------------------------------------------*/
/* the includes */
#include "DS18B20.h"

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
void DS18B20_initial(void)
{
	GPIO_SetBits(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN);    //输出1	
}

// (2) module Configure
// (2.1) module Pin configure
//! \brief     LED_GPIO Pin configure
//! \param[in] None
//! \param[out] None
void DS18B20_pinConfigure(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	
	/*!< initial */
	/*set gpio pin */
	GPIO_InitStructure.GPIO_Pin = DS18B20_GPIO_PIN;	
	/*set io mode */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	/*speed */
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	/*pupd */
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	/*initial */
	GPIO_Init(DS18B20_GPIO_PORT, &GPIO_InitStructure);
}

// (2.2) module function configure
//! \brief     LED_GPIO function configure
//! \param[in] None
//! \param[out] None
void DS18B20_functionConfigure(void)
{

}

// (2.3) module Event configure
//! \brief     LED_GPIO Event configure
//! \param[in] None
//! \param[out] None
void DS18B20_eventConfigure(void)
{
	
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

//复位DS18B20
//! \brief     DS18B20_Reset
//! \param[in] None
//! \param[out] None
void DS18B20_Reset(void)	   
{                 
	DS18B20_IO_OUT();	    //SET PA0 OUTPUT
	DS18B20_DQ_CLR; 		//拉低DQ
    delay_us(750);    		//拉低750us
    DS18B20_DQ_SET; 		//DQ=1 
	delay_us(15);     		//15US
}

//等待DS18B20的回应
//返回1:未检测到DS18B20的存在
//返回0:存在
//! \brief     DS18B20_Check
//! \param[in] None
//! \param[out] None
uint8_t DS18B20_Check(void) 	   
{   
	uint8_t retry = 0;
	DS18B20_IO_IN();//SET PA0 INPUT	 
    while(Read_DS18B20_DQ_H && (retry < 200))
	{
		retry ++;
		delay_us(1);
	}	 
	if(retry >= 200)
		return 1;
	else
		retry = 0;
    while(Read_DS18B20_DQ_L && (retry < 240))
	{
		retry ++;
		delay_us(1);
	}
	if(retry >= 240)
		return 1;	    
	return 0;
}

//从DS18B20读取一个位
//返回值：1/0
//! \brief     User_System module initial
//! \param[in] None
//! \param[out] None
uint8_t DS18B20_Read_Bit(void) 			 // read one bit
{
    uint8_t data;
	DS18B20_IO_OUT();					//SET PA0 OUTPUT
    DS18B20_DQ_CLR; 
	delay_us(2);
    DS18B20_DQ_SET; 
	DS18B20_IO_IN();					//SET PA0 INPUT
	delay_us(12);
	if(Read_DS18B20_DQ_H)
		data = 1;
    else
		data = 0;	 
    delay_us(50);           
    return data;
}

//从DS18B20读取一个字节
//返回值：读到的数据
//! \brief     User_System module initial
//! \param[in] None
//! \param[out] None
uint8_t DS18B20_Read_Byte(void)    		// read one byte
{        
    uint8_t i,j,dat;
    dat = 0;
	for(i = 8; i > 0; i --) 
	{
        j = DS18B20_Read_Bit();
        dat = (j << 7) | (dat >> 1);
    }						    
    return dat;
}

//写一个字节到DS18B20
//dat：要写入的字节
//! \brief     DS18B20_Write_Byte
//! \param[in] None
//! \param[out] None
void DS18B20_Write_Byte(uint8_t dat)     
 {             
    uint8_t j;
	DS18B20_IO_OUT();					//SET PA0 OUTPUT;
    for (j = 8; j > 0; j --) 
	{
        if (dat & 0x01) 
        {
            DS18B20_DQ_CLR;				// Write 1
            delay_us(2);                            
            DS18B20_DQ_SET;
            delay_us(60);             
        }
        else 
        {
            DS18B20_DQ_CLR;				// Write 0
            delay_us(60);             
            DS18B20_DQ_SET;
            delay_us(2);                          
        }
		dat >>= 1;
    }
}
 
//开始温度转换
//! \brief     DS18B20_Start
//! \param[in] None
//! \param[out] None
void DS18B20_Start(void)				// ds1820 start convert
{   						               
    DS18B20_Reset();	   
	DS18B20_Check();	 
    DS18B20_Write_Byte(0xcc);			// skip rom
    DS18B20_Write_Byte(0x44);			// convert
} 

//初始化DS18B20的IO口 DQ 同时检测DS的存在
//返回1:不存在
//返回0:存在    
//! \brief     User_System module initial
//! \param[in] None
//! \param[out] None
uint8_t DS18B20_Init(void)
{
	DS18B20_Reset();

	return DS18B20_Check();
}  

//从ds18b20得到温度值
//精度：0.1C
//返回值：温度值 （-550~1250） 
//! \brief     User_System module initial
//! \param[in] None
//! \param[out] None
int16_t DS18B20_Get_Temp(void)
{
    uint8_t temp;
    uint8_t TL,TH;
	int16_t tem;
    DS18B20_Start();                    // ds1820 start convert
    DS18B20_Reset();
    DS18B20_Check();	 
    DS18B20_Write_Byte(0xcc);			// skip rom
    DS18B20_Write_Byte(0xbe);			// convert	    
    TL = DS18B20_Read_Byte(); 			// LSB   
    TH = DS18B20_Read_Byte(); 			// MSB  
	    	  
    if(TH > 7)
    {
        TH = ~TH;
        TL = ~TL; 
        temp = 0;						//温度为负  
    }
	else
		temp = 1;						//温度为正	  	  
    tem = TH; 							//获得高八位
    tem <<= 8;    
    tem += TL;							//获得低八位
	tem = (tem << 2 ) + (tem << 0);		//转换, 乘以步进值0.625，即先乘以5（即4+1），再除以8，故先左移2位和1位，再整体右移3位    
	tem	= tem >> 3;
//	tem	= (float)tem * 0.625;			/* 真是睿智，居然有人直接浮点运算，这不是故意拖慢运算器么！ */
	if(temp)
		return tem; 					//返回温度值
	else
		return -tem;    
} 

//! \brief     User_System module initial
//! \param[in] None
//! \param[out] None
void GetDS18B20Temperature(uint8_t *str, uint8_t *last_dat)
{
	int16_t temp;
	uint8_t tempBW, tempSW, Len, temp_size = 0;
	tempBW = 0; tempSW = 0;
	temp = DS18B20_Get_Temp();	
	if(temp < 0)
	{
		temp = -temp;
		*(str + temp_size) = '-';
		temp_size ++;
	}
	else
		*str = ' ';
	if(temp >= 100)
		Len = 3;
	else if(temp >= 10)
		Len = 2;
	else
		Len = 1;
	switch(Len)
	{
		case 1:							/* 当温度为0，或不存在温度传感器时，均属于此情况 */
			*(str + temp_size) = '0';
			*(str + temp_size + 1) = '.';
			*(str + temp_size + 2) = temp + '0';
			*(str + temp_size + 3) = ' ';
			*(str + temp_size + 4) = 'C';
			*(str + temp_size + 5) = '\0';
			*last_dat = temp_size + 6;
			break;
		case 2:
			while(temp >= 10)
			{
				temp -= 10;
				tempSW ++;
			}
			*(str + temp_size) = tempSW + '0';
			*(str + temp_size + 1) = '.';
			*(str + temp_size + 2) = temp + '0';
			*(str + temp_size + 3) = ' ';
			*(str + temp_size + 4) = 'C';
			*(str + temp_size + 5) = '\0';
			*last_dat = temp_size + 6;
			break;
		case 3:
			while(temp >= 100)
			{
				temp -= 100;
				tempBW ++;
			}
			while(temp >= 10)
			{
				temp -= 10;
				tempSW ++;
			}
			*(str + temp_size) = tempBW + '0';
			*(str + temp_size + 1) = tempSW + '0';
			*(str + temp_size + 2) = '.';
			*(str + temp_size + 3) = temp + '0';
			*(str + temp_size + 4) = ' ';
			*(str + temp_size + 5) = 'C';
			*(str + temp_size + 6) = '\0';
			*last_dat = temp_size + 7;
			break;
		default:break;
	}
}


// end of file
