#include <xc.h>
#include"DECLARE.h"

void PICIO_INITIAL(void)
{
    ANSEL=0x00;
    ANSELH=0x00;
    TRISA=0xD0;
    TRISD=0x00;
    TRISB=0xFF;
    TRISC=0x00;
    PORTC=0x00;
    //RB口中断使能==============================================================
    INTCON=0xA8;
    IOCB=0x36;
    PORTB=PORTB;
    RBIF=0;
}
void DS1302_CSH(void)//初始化
{
    WRITE_DS1302(0x8E,0x00);//写保护
    WRITE_DS1302(0x80,0x00);//秒
    WRITE_DS1302(0x82,0x59);//分
    WRITE_DS1302(0x84,0x10);//时
    WRITE_DS1302(0x86,0x11);//日
    WRITE_DS1302(0x88,0x04);//月
    WRITE_DS1302(0x8C,0x19);//年
}
void Write_ds1302(char data)
{
    char i;
    TRISC5=0;//写，设置IO为输出
    SCLK=0;//为上升沿发送数据做准备
    NOP();NOP();
    for(i=0;i<8;i++)
    {
        IO=data&0x01;//由于IO只有一个比特，只能读取data最低位，用8个比特表示一个八位二进制
        NOP();NOP();
        SCLK=1;//上升沿，将data最低位发出
        NOP();NOP();
        SCLK=0;
        data>>=1;//数据通过最低位发出，故将其他位移至最低位
    }
}
void WRITE_DS1302(char addr,char data)
{
    RST=0;
    SCLK=0;//方便RST置1功能
    RST=1;//置1使能读写时钟，且该位为1的前提是SCLK要为低电平
    NOP();NOP();
    Write_ds1302(addr);//发送地址，写命令，且指定寄存器（时、分、秒等）
    Write_ds1302(data);//发送数据，对指定的寄存器写入数据
    SCLK=1;                                                                     
    RST=0;
}
char Read_ds1302(void)
{
    char i,data;
    TRISC5=1;//读，设置为IO为输入
    NOP();NOP();
    for(i=0;i<8;i++)
    {
        data>>=1;//i=0时data为0x00，此语句无效；i>0时，因所读数据由最低位开始，故要存在低位
        if(IO==1)
            data|=0x80;//取所有数据存在最高位，通过上一句的右移将高位存到低位
        SCLK=1;                                                                        
        NOP();NOP();
        SCLK=0;
        NOP();NOP();
    }
    return data;
}
char READ_DS1302(char addr)
{
    char data;
    RST=0;
    SCLK=0;
    RST=1;
    Write_ds1302(addr);
    data=Read_ds1302();
    SCLK=1;
    RST=0;
    return data;
}
void READ_TIME(void)
{
    AA[0]=READ_DS1302(0x81);//秒
    AA[1]=READ_DS1302(0x83);//分
    AA[2]=READ_DS1302(0x85);//时
    AA[4]=READ_DS1302(0x87);//日
    AA[5]=READ_DS1302(0x89);//月
    AA[6]=READ_DS1302(0x8D);//年
}
void GetPresentTime(void)
{
    Second=AA[0];
    Minute=AA[1];
    Hour=AA[2];
    Day=AA[4];
    Month=AA[5];
    if(Year==0x0000)
        Year=0x2000;
    Year=(Year&0xFF00)|AA[6];
}
unsigned int TIME_COUNTER(int R4,char R5,char R6)//转化为秒
{
    char R1,R2;int R3=0;
    R1=R6;R2=R5;R3=R4;
    while(R1>0)
    {
        R1--;
        R2+=60;
    }
    while(R2>0)
    {
        R2--;
        R3+=60;
    }
    return R3;
}
char SECOND_PLUS(char R1,char R2)//秒相减
{
    char R3;
    Second=BCD_CONVER(Second);
    Minute=BCD_CONVER(Minute);
    Hour=BCD_CONVER(Hour);
    timer_store=BCD_CONVER(R1);
    if(Second>=timer_store)
    {
        R3=Second-timer_store;
    }
    else
    {
        R3=Second+60-timer_store;
        if(Minute>=1)
        {
            Minute--;
        }
        else
        {
            Minute=Minute+59;
            timer_store=BCD_CONVER(R2);
            if(Hour<timer_store)
            {
                Hour=Hour+23;
            }
            else
            {
                Hour--;
            }
        }
    }
    return R3;
}
char MINUTE_PLUS(char R1,char R2)//分相减
{
    char R3;
    timer_store=BCD_CONVER(R1);
    if(Minute>=timer_store)
    {
        R3=Minute-timer_store;
    }
    else
    {
        R3=Minute+60-timer_store;
        timer_store=BCD_CONVER(R2);
        if(Hour<timer_store)
        {
            Hour=Hour+23;
        }
        else
        {
            Hour--;
        }
    }
    return R3;
}
char HOUR_PLUS(char R2)//小时相减
{
    char R3;
    timer_store=BCD_CONVER(R2);
    if(Hour>=timer_store)
    {
        R3=Hour-timer_store;
    }
    else
    {
        R3=Hour+24-timer_store;
    }
    return R3;
}
void TIME_DEVICE(int R1,char vehicle_type)
{
    Hour=BCD_CONVER(Hour);
    unsigned int LI0,LI1,LI2,LI3;
    LI3=count[(vehicle_type<<2)+3];//尖段
    LI2=count[(vehicle_type<<2)+2];//峰段
    LI1=count[(vehicle_type<<2)+1];//谷段
    LI0=count[(vehicle_type<<2)+0];//平段
    NOP();NOP();
    if((Month==0x07)||(Month==0x08))
    {
        if((Hour==7)||(Hour==8)||(Hour==9))//平段
            LI0=R1-LI1;
        else if(Hour==10)//峰段
            LI2=R1-LI0;
        else if((Hour==11)||(Hour==12))//尖段
            LI3=R1-LI2-LI0;
        else if((Hour==13)||(Hour==14))//峰段
            LI2=R1-LI3;
        else if(Hour==15)//平段
            LI0=R1-LI2;
        else if(Hour==16)//尖段
        {
            LI3=R1-LI0-LI2;
            if((Minute==0x59)&&(Second==0x59))
                LI1=LI0;
        }
        else if((Hour==18)||(Hour==19)||(Hour==20))//峰段
            LI2=R1-LI3-LI0;
        else if((Hour==21)||(Hour==22))//平段
            LI0=R1-LI2;
        else if((Hour==23)||((Hour>=0)&&(Hour<7)))//谷段
            LI1=R1-LI0; 
        else if(Hour==17)//平段
            LI0=R1-LI3-LI1;
    }
    else
    {
        if((Hour>=7)&&(Hour<10))//平段
            LI0=R1-LI1;
        else if((Hour>=10)&&(Hour<15))//峰段
            LI2=R1-LI0;
        else if((Hour>=15)&&(Hour<18))//平段
            LI0=R1-LI2;  
        else if((Hour>=18)&&(Hour<21))//峰段
            LI2=R1-LI0;
        else if((Hour>=21)&&(Hour<23))//平段
            LI0=R1-LI2;
        else if((Hour==23)||((Hour>=0)&&(Hour<7)))//谷段
            LI1=R1-LI0;
    }
    count[(vehicle_type<<2)+0]=LI0;//在平段消耗的时间（秒）
    count[(vehicle_type<<2)+1]=LI1;//在谷段消耗的时间（秒）
    count[(vehicle_type<<2)+2]=LI2;//在峰段消耗的时间（秒）
    count[(vehicle_type<<2)+3]=LI3;//在尖段消耗的时间（秒）
}
void clear_count(char R1)
{
    count[(R1<<2)+0]=0;//平段
    count[(R1<<2)+1]=0;//谷段
    count[(R1<<2)+2]=0;//峰段
    count[(R1<<2)+3]=0;//尖段
    timer_counter[R1]=0;
}
unsigned long Charging_Consumption(char vehicle_type)
{
    unsigned long R2;unsigned long LI3,LI2,LI1,LI0;
    LI3=count[(vehicle_type<<2)+3];//尖段
    LI2=count[(vehicle_type<<2)+2];//峰段
    LI1=count[(vehicle_type<<2)+1];//谷段
    LI0=count[(vehicle_type<<2)+0];//平段
    if((Month==0x07)||(Month==0x08))
    {
        if(Hour==17)
        {
            R2=(LI0<<3)+(LI0<<2)+(LI0<<1);
            R2+=(LI1<<3)+(LI1<<2)+(LI1<<1);
            R2+=(LI3<<4)+(LI3<<3)+LI3;
        }
        else
        {
            R2=(LI3<<4)+(LI3<<3)+LI3;
            R2+=(LI2<<4)+(LI2<<2)+(LI2<<1)+LI2;
            R2+=(LI1<<2)+(LI1<<1);
            R2+=(LI0<<3)+(LI0<<2)+(LI0<<1);
        }
    }
    else
    {
        R2=(LI2<<4)+(LI2<<2)+(LI2<<1)+LI2;
        R2+=(LI1<<2)+(LI1<<1);
        R2+=(LI0<<3)+(LI0<<2)+(LI0<<1);
    }
    return R2;
}
char Full_Check(char i)//检查是否充满电
{
    char j,k;
    for(j=i;j>0;j--)
    {
        if((*(timer_counter+j-1))>=full_time)
        {
            k=1;//只要有一个满电，返回1
            break;
        }
        else
            k=0;
    }
    return k;
}
