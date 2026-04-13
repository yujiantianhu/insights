#include <xc.h>
#include"DECLARE.h"

void Delay(unsigned int n)                                                      //时间延时函数,ms级
{
    unsigned int j;
    char k;
    for(j=0;j<n;j++)
    {
        for(k=108;k>0;k--)
            NOP();
    }
}
void Delay_21us(char n)
{
    while(n>0)
    {
        n--;
    }
}
void Delay_12us(void)
{
    NOP(); NOP(); NOP(); NOP();
}

