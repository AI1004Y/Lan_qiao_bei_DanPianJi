#include <STC12C5A60S2.H>
#include <stdio.h>
#include <intrins.h>
sbit Tx = P1^0;
sbit Rx = P1^1;

sfr T2H = 0xd6;
sfr T2L = 0xd7;


unsigned char Wave_data;
//超声波驱动

void Delay12us()		//@12.000MHz
{
	unsigned char i;

	_nop_();
	_nop_();
	i = 33;
	while (--i);
}

void Delay500ms()		//@12.000MHz
{
	unsigned char i, j, k;

	_nop_();
	_nop_();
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


void UartInit(void)		//9600bps@12.000MHz
{
	SCON = 0x50;		//8位数据,可变波特率
	AUXR |= 0x01;		//串口1选择定时器2为波特率发生器
	AUXR |= 0x04;		//定时器2时钟为Fosc,即1T
	T2L = 0xC7;		//设定定时初值
	T2H = 0xFE;		//设定定时初值
	AUXR |= 0x10;		//启动定时器2
}

void Ut_Wave_Init()
{
	unsigned char i;
	for (i=0;i<8;i++)
	{
		Tx = 1;
		Delay12us();
		Tx = 0;
		Delay12us();
	}
}


unsigned char Ut_Wave_Data()
{
	unsigned int time ;
	TMOD &= 0x0f;//定时器1模式配置
	TH1 = TL1 = 0;
	Ut_Wave_Init();//发送超声波信号
	TR1 = 1;
	while ((Rx==1)&&(TF1==0));
	TR1 = 0;
	if(TF1 == 0)
	{
		time = TH1<<8|TL1;
		return (time * 0.017);//cm
	}
	else 
	{
		TF1=0;
		return 0;
	}
}


void main()
{
	UartInit();
	while(1)
	{
		Wave_data = Ut_Wave_Data();
		TI=1;
		printf("%dcm\n\r",(unsigned int)Wave_data);
		Delay500ms();
	}
}
