/* 头文件声明 */
#include <STC15F2K60S2.H>
#include <led.h>
#include <seg.h>
#include <key.h>
#include <uart.h>
#include <string.h>
#include <ds1302.h>
#include <stdio.h>
/* 变量声明区 */
unsigned char Key_Val,Key_Down,Key_Old,Key_Up;
unsigned char Key_Slow_Down;
unsigned char Seg_Char[9];
unsigned char Seg_Code[8]={0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
unsigned char Seg_Pos=0;
idata unsigned char Seg_Slow_Down;
idata unsigned char ucLed[8]={0,0,0,0,0,0,0,0};
idata unsigned char Uart_Recv[10];
idata unsigned char Uart_Recv_Index;
unsigned char setRtc[3]={0x23,0x59,0x55};
unsigned char getRtc[3]={0x23,0x59,0x55};
unsigned char Rtc[3]={0x00,0x00,0x00};
unsigned char state=0;
unsigned char mycode[4]={'-','-','-','-'};
unsigned char out_code[4]={'-','-','-','-'};
bit flag=0;
int time=0;
/* 串口数据 */
pdata unsigned char Uart_Buf[10] = {0}; // ′??ú?óê??o3???
idata unsigned char Uart_Rx_Index;      // ′??ú?óê??÷òy
idata unsigned char Uart_Recv_Tick;     // ′??ú?óê?ê±??±ê??
idata unsigned char Uart_Rx_Flag;


/* 键盘处理 */
void Key_Proc()
{
	
	if(Key_Slow_Down<10) return;
	Key_Slow_Down = 0;//减速
	
	Key_Val = Key_Read();//读取键值
	Key_Down = Key_Val & (Key_Old ^ Key_Val);//上升沿
	Key_Up = ~Key_Val & (Key_Old ^ Key_Val);//下降沿
	Key_Old = Key_Val;//辅助扫描变量
	
	if(Key_Down==4)
	{
		state++;
		if(state>2)
			state=0;
		
	}
	
	if(state==1)
	{
		//密码清零
		if(Key_Up==6)
		{
			mycode[0]='-';
			mycode[1]='-';
			mycode[2]='-';
			mycode[3]='-';
			
		}
		if (Key_Up==5)
		{
			if (out_code[0] == '7' && out_code[1] == '2' && out_code[2] == '5' && out_code[3] == '9') 
				{
					Relay(0);ucLed[6]=1;ucLed[7]=0;DS1302_GetRtc(Rtc);
				} 
			else 
				{
					Beep(1);ucLed[7]=1;ucLed[6]=0;
				}
			flag=1;
			
		}
		
		/*密码输入*/
		if(Key_Up != 0 && Key_Up != 4 && Key_Up != 5 && Key_Up != 6 && Key_Up != 7)
		{
			if(mycode[0]=='-')
			{
				mycode[0]=Key_Up;
				
			}
			else if(mycode[1]=='-')
			{
				mycode[1]=mycode[0];
				mycode[0]=Key_Up;		
			}
			else if(mycode[2]=='-')
			{
				mycode[2]=mycode[1];
				mycode[1]=mycode[0];
				mycode[0]=Key_Up;		
			}
			else if(mycode[3]=='-')
			{
				mycode[3]=mycode[2];
				mycode[2]=mycode[1];
				mycode[1]=mycode[0];
				mycode[0]=Key_Up;	
				
			}
		}
		
	
	}
	

}

/* 数码管处理 */
void Seg_Proc()
{
	unsigned char i=0;
	if(Seg_Slow_Down<200) return;
	Seg_Slow_Down = 0;//减速
	
	switch(state)
	{
		case 0:	ucLed[0]=1;ucLed[1]=0;ucLed[2]=0;
				DS1302_GetRtc(getRtc);
				sprintf(Seg_Char,"%02x-%02x-%02x",(int)getRtc[0],(int)getRtc[1],(int)getRtc[2]);
				break;
		case 1: ucLed[0]=0;ucLed[1]=1;ucLed[2]=0;
				for(i=0;i<4;i++)
				{
					switch(mycode[i])
					{
						case 9 : out_code[i]='1';break;
						case 12: out_code[i]='0';break;
						
						case 13: out_code[i]='2';break;
						case 17: out_code[i]='3';break;
						case 10: out_code[i]='4';break;
						case 14: out_code[i]='5';break;
						case 18: out_code[i]='6';break;
						case 11: out_code[i]='7';break;
						case 15: out_code[i]='8';break;
						case 19: out_code[i]='9';break;
						default:out_code[i]='-';
					}
				}
				sprintf(Seg_Char,"P   %c%c%c%c",out_code[3],out_code[2],out_code[1],out_code[0]);
				break;
		case 2: ucLed[0]=0;ucLed[1]=0;ucLed[2]=1;
				sprintf(Seg_Char,"A %02x%02x%02x",(int)Rtc[0],(int)Rtc[1],(int)Rtc[2]);
				break;
		
	}
	Seg_Tran(Seg_Char,Seg_Code);
}

/* 显示处理 */
void Led_Proc()
{
	Led_Disp(ucLed);
	if(flag==0)
	{
		
		ucLed[6]=0;
		ucLed[7]=0;
		Relay(1);
		Beep(0);
	}
}

/* 串口处理 */
void Uart_Proc()
{
  if (Uart_Rx_Index == 0) return; //无数据，直接返回
  if (Uart_Recv_Tick >= 10)
  { // 超时清空
    Uart_Recv_Tick = 0;
    Uart_Rx_Flag = 0;
		
    memset(Uart_Buf, 0, Uart_Rx_Index); //清空
    Uart_Rx_Index = 0;
  }
}

/* 定时器0初始化 */

void Timer0Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0x7F;		//定时器时钟12T模式
	TMOD &= 0xF0;		//设置定时器模式
	TL0 = 0x18;		//设置定时初值
	TH0 = 0xFC;		//设置定时初值
	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时
	ET0 = 1;
	EA = 1;
}

/* T0中断服务 */
void Timer0Server() interrupt 1
{  
	Key_Slow_Down ++;
	Seg_Slow_Down ++;
	if(flag)
	{
		time++;
		if(time>3000)
		{
			flag=0;
			time=0;
			mycode[0]='-';
			mycode[1]='-';
			mycode[2]='-';
			mycode[3]='-';
			state=0;
		}
	}
	
	Seg_Disp(Seg_Code,Seg_Pos);
	Seg_Pos = ++Seg_Pos & 7 ;//位选从0-7循环
	
}

/* 串口中断服务 */
void Uart1Server() interrupt 4
{
	if(RI == 1) //接受数据
	{
		Uart_Recv[Uart_Recv_Index] = SBUF;
		Uart_Recv_Index++;
		RI = 0;
	}
}

/* Main */
void main()
{
	System_Init();
	Uart_Init();
	Timer0Init();
	DS1302_SetRtc(setRtc);
	
	while (1)
	{
		Key_Proc();
		Seg_Proc();
		Led_Proc();
		Uart_Proc();
	}
}