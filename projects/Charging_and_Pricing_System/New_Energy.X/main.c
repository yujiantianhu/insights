/*
 * File:   main.c
 * Author: asus
 *
 * Created on 2019年4月4日, 下午10:40
 */

// PIC16F887 Configuration Bit Settings

// 'C' source line config statements

// CONFIG1
#pragma config FOSC = XT        // Oscillator Selection bits (XT oscillator: Crystal/resonator on RA6/OSC2/CLKOUT and RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config MCLRE = ON      // RE3/MCLR pin function select bit (RE3/MCLR pin function is digital input, MCLR internally tied to VDD)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = OFF      // Brown Out Reset Selection bits (BOR disabled)
#pragma config IESO = OFF       // Internal External Switchover bit (Internal/External Switchover mode is disabled)
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is disabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
#include"DECLARE.h"

//==============================================================================
void main(void)
{
    char k;
    PICIO_INITIAL();
    LCD_INITIAL();
    DISP_MENU(MENU2);
    DISP_C(LINE2);
    NOP();NOP();P2=0;
    Play_Music();
    DS1302_CSH();
    Delay(1000);
    
    while(1)
    {
        READ_TIME();
        GetPresentTime();
        if(SET_KEY==0)
        {
            DISP_PRESENTTIME();
        }
        else if(SET_KEY==1)
        {
            TIME_KEY++;
            if(TIME_KEY>=4)
                TIME_KEY=0;
            if(TIME_KEY==1)
            {
                if((vehicleA_key==0)&&(timer_counter[vehicleA]<full_time))
                {
                    second_counter[vehicleA]=SECOND_PLUS(second_store[vehicleA],hour_store[vehicleA]);
                    minute_counter[vehicleA]=MINUTE_PLUS(minute_store[vehicleA],hour_store[vehicleA]);
                    hour_counter[vehicleA]=HOUR_PLUS(hour_store[vehicleA]);
                    timer_counter[vehicleA]=TIME_COUNTER(second_counter[vehicleA],minute_counter[vehicleA],hour_counter[vehicleA]);
                    GetPresentTime();                                           //重新读取，判断时段
                    TIME_DEVICE(timer_counter[vehicleA],vehicleA);
                    present_cost[vehicleA]=Charging_Consumption(vehicleA);
                }
                else if(vehicleA_key==1)
                {
                    First_power_output=0;
                    clear_count(vehicleA);
                }
            }
            else if(TIME_KEY==2)
            {                    
                if((vehicleB_key==0)&&(timer_counter[vehicleB]<full_time))
                {
                    second_counter[vehicleB]=SECOND_PLUS(second_store[vehicleB],hour_store[vehicleB]);
                    minute_counter[vehicleB]=MINUTE_PLUS(minute_store[vehicleB],hour_store[vehicleB]);
                    hour_counter[vehicleB]=HOUR_PLUS(hour_store[vehicleB]);
                    timer_counter[vehicleB]=TIME_COUNTER(second_counter[vehicleB],minute_counter[vehicleB],hour_counter[vehicleB]);
                    GetPresentTime();                                           //重新读取，判断时段
                    TIME_DEVICE(timer_counter[vehicleB],vehicleB);
                    present_cost[vehicleB]=Charging_Consumption(vehicleB);
                }
                else if(vehicleB_key==1)
                {
                    Second_power_output=0;
                    clear_count(vehicleB);
                }
            }
            else if(TIME_KEY==3)
            {
                if((vehicleC_key==0)&&(timer_counter[vehicleC]<full_time))
                {
                    second_counter[vehicleC]=SECOND_PLUS(second_store[vehicleC],hour_store[vehicleC]);
                    minute_counter[vehicleC]=MINUTE_PLUS(minute_store[vehicleC],hour_store[vehicleC]);
                    hour_counter[vehicleC]=HOUR_PLUS(hour_store[vehicleC]);
                    timer_counter[vehicleC]=TIME_COUNTER(second_counter[vehicleC],minute_counter[vehicleC],hour_counter[vehicleC]);
                    GetPresentTime();                                           //重新读取，判断时段
                    TIME_DEVICE(timer_counter[vehicleC],vehicleC);
                    present_cost[vehicleC]=Charging_Consumption(vehicleC);
                }
                else if(vehicleC_key==1)
                {
                    Third_power_output=0;
                    clear_count(vehicleC);
                }
            }
            //==================================================================
            if(_KEY==0)
                DISP_ENERGY(vehicleA);
            else if(_KEY==1)
                DISP_ENERGY(vehicleB);
            else if(_KEY==2)
                DISP_ENERGY(vehicleC);
            //==================================================================
            k=Full_Check(vehicleC+1);
            Music_Play(k);
        }
        Delay(100);
    }
}

//==============================================================================
void __interrupt() isr(void)
{
    if(RBIF==1)
    {
        Delay(30);
        PORTB=PORTB;
        RBIF=0;
        if((set_key==0)&&(SET_KEY==1))
        {
            _KEY++;
            if(_KEY>=3)
                _KEY=0;
        }
        if((vehicleA_key==0)&&(First_power_output==0))
        {
            First_power_output=1;
            SET_KEY=1;
            READ_TIME();
            GetPresentTime();
            second_store[vehicleA]=Second;
            minute_store[vehicleA]=Minute;
            hour_store[vehicleA]=Hour;
        }
        if((vehicleB_key==0)&&(Second_power_output==0))
        {
            Second_power_output=1;
            SET_KEY=1;
            READ_TIME();
            GetPresentTime();
            second_store[vehicleB]=Second;
            minute_store[vehicleB]=Minute;
            hour_store[vehicleB]=Hour;
        }
        if((vehicleC_key==0)&&(Third_power_output==0))
        {
            Third_power_output=1;
            SET_KEY=1;
            READ_TIME();
            GetPresentTime();
            second_store[vehicleC]=Second;
            minute_store[vehicleC]=Minute;
            hour_store[vehicleC]=Hour; 
        }
    }
}