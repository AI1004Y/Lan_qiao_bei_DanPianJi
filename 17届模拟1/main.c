#include <STC15F2K60S2.H>
#include <ds1302.h>
#include <seg.h>
#include <stdio.h>



unsigned char RTC[3] = {0x23,0x59,0x50};

unsigned char RTC1[3] = {0,0,0};
unsigned char RTC2[3] = {0,0,0};
unsigned char RTC3[3] = {0,0,0};
bit RTC_flag  = 0;
bit RTC_flag1 = 0;
bit RTC_flag2 = 0;
bit RTC_flag3 = 0;
bit alarm_flag = 1;
unsigned char sys_state = 0;
unsigned char seg_char[9] = {0};
unsigned char seg_code[8] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
unsigned char seg_pos = 0;
unsigned char distant = 0;
unsigned char data_slow = 0;
unsigned char seg_slow = 0;
unsigned char key_slow = 0;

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



void T1_proc(void) interrupt 3
{
	seg_slow++;
	key_slow++;
	data_slow++;
	
	seg_disp(seg_code[seg_pos],seg_pos);
	seg_pos = ++seg_pos&7;
	
}

bit led1=0;
bit led2=0;
bit led3=0;
void seg_proc(void)
{
	if(seg_slow <200)
		return;
	seg_slow = 0;
	
	switch(sys_state)
	{
		case 0x00 : sprintf(seg_char,"L    %03u",(unsigned int)distant);
					led1=1;led2=0;led3=0;
					break;
		
		case 0x10 : ds1302_read(RTC);
					led1=0;led2=1;led3=0;
					sprintf(seg_char,"%02x-%02x-%02x",(unsigned int)RTC[0],(unsigned int)RTC[1],(unsigned int)RTC[2]);
					break;
		
		case 0x20 : if(RTC_flag1 == 1)
						sprintf(seg_char,"A1%02x%02x%02x",(unsigned int)RTC1[0],(unsigned int)RTC1[1],(unsigned int)RTC1[2]);
					else
						sprintf(seg_char,"A1------");
					led1=0;led2=0;led3=1;
					break;
					
		case 0x21 : if(RTC_flag2 == 1)
						sprintf(seg_char,"A2%02x%02x%02x",(unsigned int)RTC2[0],(unsigned int)RTC2[1],(unsigned int)RTC2[2]);
					else
						sprintf(seg_char,"A2------");
					led1=0;led2=0;led3=1;
					break;
		case 0x22 : if(RTC_flag3 == 1)
						sprintf(seg_char,"A3%02x%02x%02x",(unsigned int)RTC3[0],(unsigned int)RTC3[1],(unsigned int)RTC3[2]);
					else
						sprintf(seg_char,"A3------");
					led1=0;led2=0;led3=1;
					break;
	}
	seg_tran(seg_char,seg_code);
}


void key_proc(void)
{
	unsigned char key_down,key_up;
	static unsigned char key_old;
	if(key_slow < 10)
		return;
	key_slow = 0;
	
	key_down = key_read();
	
	if(key_down != key_old)
	{
		key_up = key_old;
		key_old = key_down;
	}
	else
	{
		key_down = 0;
		key_up = 0;
	}
	
	if(key_down == 4)
	{
		sys_state &= 0xf0;
		sys_state += 0x10;
		if(sys_state > 0x20)
			sys_state = 0;
	}
	
	if((key_down == 5)&&((sys_state>>4)==2))
	{
		if(key_down == 5                                                   )
		if(++sys_state > 0x22)
			sys_state = 0x20;
	}
	
	if((key_down == 8)&&((sys_state>>4)==2))
	{
		RTC_flag1=0;
		RTC_flag2=0;
		RTC_flag3=0;
	}
	if((key_down == 9)&&(alarm_flag == 1))
	{
		alarm_flag = 0;
	}
	
}
unsigned char led = 0;
void data_proc(void)
{
	if(data_slow < 150)
		return;
	data_slow = 0;
	
	distant = Dist_Meas();

	if(distant < 30)
	{
		
			if(alarm_flag)
				beep_ctrol(0x40);
			else
				beep_ctrol(0x00);
		
		if(RTC_flag == 0)
		{
			RTC_flag = 1;
			if(RTC_flag1 == 0)
			{
				RTC_flag1 = 1;
				ds1302_read(RTC1);
			}
			else if(RTC_flag2 == 0)
			{
				RTC_flag2 = 1;
				RTC2[0] = RTC1[0]; 
				RTC2[1] = RTC1[1];
				RTC2[2] = RTC1[2];
				ds1302_read(RTC1);
			}
			else if(RTC_flag3 == 0)
			{
				RTC_flag3 = 1;
				RTC3[0] = RTC2[0];
				RTC3[1] = RTC2[1];
				RTC3[2] = RTC2[2];     
				RTC2[0] = RTC1[0]; 
				RTC2[1] = RTC1[1];
				RTC2[2] = RTC1[2];
				ds1302_read(RTC1);
			}
			else if(RTC_flag1&RTC_flag2&RTC_flag3)
			{
				RTC3[0] = RTC2[0];
				RTC3[1] = RTC2[1];
				RTC3[2] = RTC2[2];     
				RTC2[0] = RTC1[0]; 
				RTC2[1] = RTC1[1];
				RTC2[2] = RTC1[2];
				ds1302_read(RTC1);
			}
			
			
		}
	}
	else
	{
		beep_ctrol(0x00);
			alarm_flag = 1;
		
		if(RTC_flag == 1)
		{
			RTC_flag = 0;
		}
	}
	
	
	led = 0;
	if(led1)
		led+=1;
	if(led2)
		led+=2;
	if(led3)
		led+=4;
	led_ctrol(led);
}

void main()
{
	close_all();
	Timer1Init();
	ds1302_set(RTC);
	
	while(1)
	{
		seg_proc();
		key_proc();
		data_proc();
	}
}