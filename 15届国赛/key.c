#include <STC15F2K60S2.H>

unsigned char key_read(void)
{
	/*
	unsigned int temp;
	P44 = 0; P42 = 1; P35 = 1; P34 = 1;
	temp = P3;
	
	P44 = 1; P42 = 0;
	temp = (temp<<4) | (P3&0x0f);
	
	P42 = 1; P35 = 0; 
	temp = (temp<<4) | (P3&0x0f);
	
	P35 = 1; P34 = 0;
	temp = (temp<<4) | (P3&0x0f);
	
	switch(~temp)
	  {
		case 0x8000: return 4;        		// S4
		case 0x4000: return 5;        		// S5
		case 0x2000: return 6;        		// S6
		case 0x1000: return 7;        		// S7
		case 0x0800: return 8;        		// S8
		case 0x0400: return 9;        		// S9
		case 0x0200: return 10;        		// S10
		case 0x0100: return 11;        		// S11
		case 0x0080: return 12;        		// S12
		case 0x0040: return 13;        		// S13
		case 0x0020: return 14;        		// S14
		case 0x0010: return 15;        		// S15
		case 0x0008: return 16;        		// S16
		case 0x0004: return 17;        		// S17
		case 0x0002: return 18;        		// S18
		case 0x0001: return 19;        		// S19
		case 0x0c00: return 20;        		// S8+S9
		default: return 0;
	  }
	  */
	// 独立按键程序代码，将J5调整为BTN模式（2-3脚短接）
	switch(~P3 & 0xf)
	  {
		case 0x8: return 4;            		// S4
		case 0x4: return 5;            		// S5
		case 0x2: return 6;            		// S6
		case 0x1: return 7;            		// S7
		default: return 0;
	  }
}

sbit TX = P1^0;
sbit RX = P1^1;

unsigned char ultrasound_measure(void)
{
	unsigned char num = 10;
	EA = 0;
	TX = 0;
	CL = 0xf4;
	CH = 0xff;
	CR = 1;
	while(num--)
	{
		while(!CF);
		TX ^= 1;
		
		CL = 0xf4;
		CH = 0xff;
		
		CF = 0;
	}
	EA = 1;
	CR = 0;
	
	CL = 0;
	CH = 0;
	CR = 1;
	
	while(RX && !CF);
	CR = 0;
	return ((CH<<8)+CL)*0.017; 
}


void Timer1Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0xBF;		//定时器时钟12T模式
	TMOD &= 0x0F;		//设置定时器模式
	TL1 = 0x18;		//设置定时初值
	TH1 = 0xFC;		//设置定时初值
	TF1 = 0;		//清除TF1标志
	TR1 = 1;		//定时器1开始计时
	
	EA = 1;
	ET1 = 1;
}


