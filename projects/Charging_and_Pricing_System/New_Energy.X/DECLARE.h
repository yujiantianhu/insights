/* 
 * File:   DECLARE.h
 * Author: asus
 *
 * Created on 2019年4月5日, 下午12:15
 */

#ifndef DECLARE_H
#define	DECLARE_H

#ifdef	__cplusplus
extern "C" {
#endif
    
    //常用
    void __interrupt() isr(void);
    void Delay(unsigned int n);
    void BCD(unsigned int R1);
    void BCD_C(unsigned int R1);
    void Delay_21us(char n);
    void Delay_12us(void);
    char BCD_CONVER(char k);
    void BCD_CC(unsigned long R1);
    //LCD=======================================
    void LCD_INITIAL(void);
    void LCD_BUSY(void);
    char LCD_READ(void);
    void LCD_WRITE(char R1,char FLAG);
    void LCD_WRITE_4(char R1,char FLAG);
    void DISP_C(char line);
    void DISP_MENU(const char *A);
    void DISP_ENERGY(char R1);
    //DS1302====================================
    void DS1302_CSH(void);
    void GetPresentTime(void);
    void DISP_PRESENTTIME(void);
    void Write_ds1302(char data);
    void WRITE_DS1302(char addr,char data);
    char Read_ds1302(void);
    char READ_DS1302(char addr);
    void READ_TIME(void);
    void PICIO_INITIAL(void);
    char HOUR_PLUS(char R2);
    char MINUTE_PLUS(char R1,char R2);
    char SECOND_PLUS(char R1,char R2);
    unsigned int TIME_COUNTER(int R4,char R5,char R6);
    void TIME_DEVICE(int R1,char vehicle_type);
    void clear_count(char R1);
    unsigned long Charging_Consumption(char vehicle_type);
    //==========================================
    void Music_Play(char a);
    char Full_Check(char i);
    void Play_Music(void);
    //==========================================================================
    
    //define
    #define LCD_E  RD6
    #define LCD_RW RD5
    #define LCD_RS RD4
    #define COM    0
    #define DATA   1
    #define LINE1 0b10000000
    #define LINE2 0b11000000
    #define SCLK RC4
    #define IO RC5
    #define RST RC3
    #define full_time 10
    #define vehicleA 0
    #define vehicleB 1
    #define vehicleC 2
    #define set_key RB1
    #define vehicleA_key RB2
    #define vehicleB_key RB4
    #define vehicleC_key RB5
    //declare
    char SWW,WW,QW,BW,SW,GW;
    char Second,Minute,Hour,Day,Month;
    unsigned int Year;
    char SET_KEY,TIME_KEY,_KEY;
    char First_power_output,Second_power_output,Third_power_output;
    char timer_store;
    unsigned char P1=0;
    unsigned char P2=0;
    unsigned int x=0;
    //Array
    char DD[16]={0};
    char AA[16]={0};
    unsigned int timer_counter[3]={0};
    unsigned long present_cost[3]={0};
    char second_store[3]={0},minute_store[3]={0},hour_store[3]={0},second_counter[3]={0},minute_counter[3]={0},hour_counter[3]={0};
    unsigned int count[12]={0};
    const char MENU0[1][17]=
    {
        {"    /  /        "}
    };
    const char MENU1[1][17]=
    {
        {"       :  :     "}
    };
    const char MENU2[1][17]=
    {
        {"    Welcome!    "}
    };
    const char MENU3[1][17]=
    {
        {"       .        "}
    };
    const char MENU4[1][17]=
    {
        {"V     T=  :  :  "}
    };
    const char MENU5[1][17]=
    {
        {"V     Chared !  "}
    };
    //PR2
    unsigned const char CEF_PR2[12]={94,117,79,117,79,70,79,117,70,79,117,79};
    //占空比
    unsigned const char CEF_X[12]={190,239,160,239,160,142,160,239,142,160,239,160};
    //PR2
    unsigned const char OPEN_PR2[12]={79,89,141,126,94,106,178,158,106,117,188,158,31};
    //占空比
    unsigned const int OPEN_X[12]={160,179,284,253,190,213,358,318,213,239,379,318,64};
    //节拍
    unsigned const char OPEN_DY[13]={150,150,200,250,150,150,200,250,150,150,150,250,250};


#ifdef	__cplusplus
}
#endif

#endif	/* DECLARE_H */

