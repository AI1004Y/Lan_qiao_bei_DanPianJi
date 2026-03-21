#include <STC12C5A60S2.H>
#include <ds1302.h>
#include <stdio.h>
//串口
sfr T2L = 0xd7;
sfr T2H = 0xd6;

unsigned char second;

void Delay500ms()		//@12.000MHz
{
	unsigned char i, j, k;

	
	i = 23;
	j = 205;
	k = 120;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}


void Uart_Init(void)//9600bps@12.000MHz
{
	SCON = 0x50;		//8位数据,可变波特率
	AUXR |= 0x01;		//串口1选择定时器2为波特率发生器
	AUXR |= 0x04;		//定时器2时钟为Fosc,即1T
	T2L = 0xC7;		//设定定时初值
	T2H = 0xFE;		//设定定时初值
	AUXR |= 0x10;		//启动定时器2
}


void main()
{
	Uart_Init();//串口初始化
	Write_Ds1302_Byte(0x80,0x03);
	while(1)
	{
		second=Read_Ds1302_Byte (0x81);
		
		TI=1;
		printf("%02x s\n\r",(int)second);
		Delay500ms();
	}
}