#include <xc.h>
#include"DECLARE.h"

void LCD_INITIAL(void)
{
    Delay(20);
    LCD_WRITE_4(0b0011,COM);//命令控制，序号6,8位数据线
    Delay(1);
    LCD_WRITE_4(0b0011,COM);//命令控制，序号6,8位数据线
    Delay_21us(8);
    LCD_WRITE_4(0b0011,COM);//命令控制，序号6,8位数据线
    Delay_21us(8);
    LCD_WRITE_4(0b0010,COM);//命令控制，序号6,4位数据线
    LCD_BUSY();
    LCD_WRITE(0b00101000,COM);//命令控制，序号6,4位数据格式，2行（实际上4行），5 X 7点阵
    Delay_21us(8);
    LCD_WRITE(0b00001100,COM);//命令控制，序号4,打开显示，关闭光标和闪烁
    Delay_21us(8);
    LCD_WRITE(0b00000001,COM);//命令控制，序号1,清除显示
    Delay(2);
    LCD_WRITE(0b00000110,COM);//命令控制，序号3,输入模式，光标设为右移加一，关闭整体移动（即关闭显示移位）
}
void LCD_BUSY(void)
{
    unsigned char R1;
    while(1)
    {
        R1=LCD_READ();
        if((R1&0x80)==0)//最高位为忙标志位
            break;
    }
}
char LCD_READ(void)//读取PORTD电平状态，先读PORTD
{
    unsigned char R1;
    LCD_RS=0;
    LCD_RW=1;
    NOP();
    LCD_E=1;
    NOP();
    R1=0;
    R1=(PORTD<<4)&0b11110000;//PORTD低四位移至高四位，作为R1的高四位，并令之后的低四位为0
    LCD_E=0;
    NOP();
    LCD_E=1;
    NOP();
    R1=R1|(PORTD&0b00001111);//PORTD高四位置0，低四位赋给R1，作为R1的低四位
    LCD_E=0;
    NOP();
    LCD_RW=0;
    return(R1);
}
void LCD_WRITE(char R1,char FLAG)//将八位的R1拆成两段4位，并通过PORTD低四位先后发送到DB4~DB7
{
    char R2;
    LCD_BUSY();
    R2=R1&0b11110000;//低四位清0
    R2=R2>>4;//将高四位移到低四位
    LCD_WRITE_4(R2,FLAG);//将R2低四位通过PORTD发送到DB4~DB7（实则是发送R1的高四位）
    R2=R1&0b00001111;//将高四位清0，并取R1的低四位
    LCD_WRITE_4(R2,FLAG);//将R2低四位通过PORTD发送到DB4~DB7（实则是发送R1的低四位）
    Delay_21us(8);//延时8*10+21us
}
void LCD_WRITE_4(char R1,char FLAG)//将R1通过PORTD发送到DB4到DB7
{
    LCD_RW=0;//写
    NOP();
    LCD_RS=FLAG;//命令或者写数据，寄存器选择
    NOP();
    PORTD=PORTD&0b11110000;//RD低四位先清0
    NOP();
    LCD_E=1;//使能LCD
    NOP();
    PORTD=PORTD|R1;//将R1（R1为四位）送给PORTD的低四位，RD0到RD3
    NOP();
    LCD_E=0;//下降沿，数据送入有效
    NOP();
    LCD_RS=0;//更换为写命令模式
    NOP();
    PORTD=PORTD&0b11110000;//将刚刚送的低四位清空
}
void DISP_C(char line)
{
    char I;
    LCD_WRITE(line,COM);//设置DDRAM地址，即第几行；命令
    for(I=0;I<16;I++)
        LCD_WRITE(DD[I],DATA);//显示数据，即1行
}
void DISP_MENU(const char *A)
{
    char I,J;
    for(I=0;I<1;I++)
    {
        for(J=0;J<16;J++)
            DD[J]=*A++;
        A++;
    }
}
void DISP_PRESENTTIME(void)
{
        DISP_MENU(MENU0);
        BCD_C(Day);
        DD[9]=GW+0x30;
        DD[8]=SW+0x30;
        NOP();
        BCD_C(Month);
        DD[6]=GW+0x30;
        DD[5]=SW+0x30;
        NOP();
        BCD_C(Year);
        DD[3]=GW+0x30;
        DD[2]=SW+0x30;
        DD[1]=BW+0x30;
        DD[0]=QW+0x30; 
        DISP_C(LINE1);
        DISP_MENU(MENU1);        
        BCD_C(Second);
        DD[12]=GW+0x30;
        DD[11]=SW+0x30;
        NOP();
        BCD_C(Minute);
        DD[9]=GW+0x30;
        DD[8]=SW+0x30;
        NOP();
        BCD_C(Hour);       
        DD[6]=GW+0x30;
        DD[5]=SW+0x30;
        DISP_C(LINE2);
}
void DISP_ENERGY(char R1)
{
        DISP_MENU(MENU4); 
        BCD(second_counter[R1]);
        DD[15]=GW+0x30;
        DD[14]=SW+0x30;
        NOP();
        BCD(minute_counter[R1]);
        DD[12]=GW+0x30;
        DD[11]=SW+0x30;
        NOP();
        BCD(hour_counter[R1]);       
        DD[9]=GW+0x30;
        DD[8]=SW+0x30;
        NOP();
        if(timer_counter[R1]>=full_time)
            DISP_MENU(MENU5);
        DD[1]=R1+1+0x30;
        DISP_C(LINE1);
        DISP_MENU(MENU3);
        BCD_CC(present_cost[R1]);
        DD[11]=GW+0x30;
        DD[10]=SW+0x30;        
        DD[9]=BW+0x30;
        DD[8]=QW+0x30;
        DD[6]=WW+0x30;
        DD[5]=SWW+0x30;
        DD[3]=0x5C;
        DISP_C(LINE2);
}
