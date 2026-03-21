#include <STC15F2K60S2.H>
#include <intrins.h>
#include <stdio.h>
#include <ds1302.h>
#include <key.h>
#include <seg.h>
sbit TX     = P1^0;
sbit RX     = P1^1;
unsigned char seg_slow = 0;
unsigned char key_slow = 0;
unsigned char data_slow = 0;
unsigned char seg_code[8] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
unsigned char seg_char[12] = {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '};
unsigned char seg_pos = 0;
unsigned char sys_state = 0;
unsigned char distance = 0;
unsigned char RTC_time[3] = {0x00,0x00,0x00};
unsigned char RTC_set[3] = {0x23,0x59,0x50};
unsigned char A1_time[3] = {0x00,0x00,0x00};
unsigned char A2_time[3] = {0x00,0x00,0x00};
unsigned char A3_time[3] = {0x00,0x00,0x00};
unsigned char led = 0;
bit trriger_flag = 0;
bit A1_flag = 0;
bit A2_flag = 0;
bit A3_flag = 0;
bit alarm_flag = 1;
void Timer1Init(void);
void T1_server(void) interrupt 3
{
	seg_slow++;
	key_slow++;
	data_slow++;
	Seg_Disp(seg_code[seg_pos], seg_pos);
	seg_pos = ++seg_pos & 7;

	
}
void seg_proc(void);
void key_proc(void);
unsigned char Dist_Meas(void);
void data_proc(void);


void main()
{
	Close_Peripheral();
	Timer1Init();
	DS1302_SetRtc(RTC_set);
	while(1)
	{
		seg_proc();
		key_proc();
		data_proc();
	}
}

void Timer1Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0xBF;		//定时器时钟12T模式
	TMOD &= 0x0F;		//设置定时器模式
	TL1 = 0x18;		//设置定时初值
	TH1 = 0xFC;		//设置定时初值
	TF1 = 0;		//清除TF1标志
	TR1 = 1;		//定时器1开始计时
	EA = 1;		//开总中断
	ET1 = 1;		//开定时器1中断
}

void seg_proc(void)
{
	if(seg_slow <= 200)
		return;
	seg_slow = 0;
	switch (sys_state)
	{
		case 0x00:	sprintf(seg_char, "L    %03d", (unsigned int)distance);
					break;
		case 0x10:	DS1302_GetRtc(RTC_time);
					sprintf(seg_char, "%02x-%02x-%02x", (unsigned int)RTC_time[0], (unsigned int)RTC_time[1], (unsigned int)RTC_time[2]);
					break;	
		case 0x20:	if(A1_flag)
					sprintf(seg_char, "A1%02x%02x%02x", (unsigned int)A1_time[0], (unsigned int)A1_time[1], (unsigned int)A1_time[2]);
					else
					sprintf(seg_char, "A1------");
					break;	
		case 0x21:	if(A2_flag)
					sprintf(seg_char, "A2%02x%02x%02x", (unsigned int)A2_time[0], (unsigned int)A2_time[1], (unsigned int)A2_time[2]);
					else
					sprintf(seg_char, "A2------");
					break;	
		case 0x22:	if(A3_flag)
					sprintf(seg_char, "A3%02x%02x%02x", (unsigned int)A3_time[0], (unsigned int)A3_time[1], (unsigned int)A3_time[2]);
					else
					sprintf(seg_char, "A3------");
					break;
		default:
			break;
	}

	Seg_Tran(seg_char, seg_code);
}

unsigned char key_old = 0;
void key_proc(void)
{
	unsigned char key_down = 0;
	if(key_slow < 10)
		return;
	key_slow = 0;
	
	key_down = Key_Read();

	if(key_down != key_old)
	{
		key_old = key_down;
	}
	else
	{
		key_down = 0;
	}
	
	if(key_down == 4)
	{
		sys_state &= 0xf0;
		sys_state += 16;
		if(sys_state > 0x20)
			sys_state = 0x00;
	}

	if(key_down ==5)
	{
		if((sys_state&0xf0) == 0x20)
		{
			sys_state += 1;
			if(sys_state > 0x22)
				sys_state = 0x20;
		}
	}

	if(key_down == 8)
	{
		if((sys_state&0xf0) == 0x20)
		{
			A1_flag = 0;
			A2_flag = 0;	
			A3_flag = 0;
			A1_time[0] = 0x00;A1_time[1] = 0x00;A1_time[2] = 0x00;
			A2_time[0] = 0x00;A2_time[1] = 0x00;A2_time[2] = 0x00;
			A3_time[0] = 0x00;A3_time[1] = 0x00;A3_time[2] = 0x00;
		}
	}

	if(key_down == 9)
	{
		if(alarm_flag)
			alarm_flag = 0;
	}
}

unsigned char Dist_Meas(void)
{
  unsigned char ucNum = 10;

  // TX引脚发送40KHz方波信号驱动超声波发送探头
  TX = 0;
  CL = 0xf4;                          	// 设置PCA低8位定时值
  CH = 0xff;                          	// 设置PCA高8位定时值
  CR = 1;                             	// 启动PCA
  while (ucNum--)
  {
    while (!CF);                      	// 等待PCA定时时间到
    TX ^= 1;                           	// 翻转TX
    CL = 0xf4;                        	// 重置PCA低8位定时值
    CH = 0xff;                        	// 重置PCA高8位定时值
    CF = 0;
  }
  CR = 0;                             	// 关闭PCA
  // 接收计时
  CL = 0;                              	// 设置PCA低8位定时值
  CH = 0;                             	// 设置PCA高8位定时值
  CR = 1;
  while(RX && !CF);                 	// 等待下降沿
  CR = 0;
  return ((CH<<8)+CL)*0.017;        	// 计算距离：340*100/1000000/2
}


void data_proc(void)
{
	if(data_slow < 100)
		return;
	data_slow = 0;
	distance = Dist_Meas();
	if(distance < 30)
	{
		
		if(alarm_flag)
		{
			Uln_Ctrl(0x40);
		}
		else
		{
			Uln_Ctrl(0x00);
		}
		if(trriger_flag == 0)
		{
			
			
			if(A1_flag == 0)
			{
				DS1302_GetRtc(A1_time);
				A1_flag = 1;
			}
			else if(A2_flag == 0)
			{
				A2_time[0] = A1_time[0];A2_time[1] = A1_time[1];A2_time[2] = A1_time[2];
				DS1302_GetRtc(A1_time);
				A2_flag = 1;
			}
			else if(A3_flag == 0)
			{
				A3_time[0] = A2_time[0];A3_time[1] = A2_time[1];A3_time[2] = A2_time[2];
				A2_time[0] = A1_time[0];A2_time[1] = A1_time[1];A2_time[2] = A1_time[2];
				DS1302_GetRtc(A1_time);
				A3_flag = 1;
			}
			else
			{
				A3_time[0] = A2_time[0];A3_time[1] = A2_time[1];A3_time[2] = A2_time[2];
				A2_time[0] = A1_time[0];A2_time[1] = A1_time[1];A2_time[2] = A1_time[2];
				DS1302_GetRtc(A1_time);
			}
			trriger_flag = 1;
		}
		
	}
	else
	{
		trriger_flag = 0;
		alarm_flag = 1;
		Uln_Ctrl(0x00);
	}

	

	if(sys_state == 0x00)
	{
		led = 0x01;
	}
	else if (sys_state == 0x10)
	{
		led = 0x02;
	}
	else
	{
		led = 0x04;
	}
	Led_Disp(led);

}