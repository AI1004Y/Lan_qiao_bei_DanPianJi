#include <STC15F2K60S2.H>
#include <seg.h>
#include <key.h>
#include <stdio.h>
#include <iic.h>



unsigned char key_slow = 0;
unsigned char seg_slow = 0;
unsigned int data_slow = 0;
unsigned char led_slow = 0;

unsigned int uims = 0;

unsigned int HZ = 0;
unsigned int HZ_set = 9000;

unsigned char hump = 0;
unsigned char hump_set = 40;

unsigned char distant = 0;
unsigned char distant_set = 60;

idata unsigned char seg_char[10] = {0,0,0,0,0,0,0,0};
unsigned char seg_code[8] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
unsigned char seg_pos = 0;

unsigned char sys_state = 0;

unsigned int long_press = 0;

unsigned char relay_time = 0;




void T0_Init(void) 
{
  TMOD |= 5;                         	// 设置T0为16位计数方式
  TR0 = 1;                           	// 启动T0
}



void seg_proc(void)
{
	if(seg_slow < 200)
		return;
	
		seg_slow = 0;
	
	
	
	switch(sys_state)
	{
		case 0x00 : sprintf(seg_char,"F %6d",(unsigned int)HZ);
					break;
		case 0x01 : sprintf(seg_char,"F %7.1f",(float)HZ/1000);
					break;
		
		case 0x10 : 
					sprintf(seg_char,"H     %2d",(unsigned int)hump);
					break;
		case 0x20 : sprintf(seg_char,"A    %3d",(unsigned int)distant);
					break;
		case 0x21 : sprintf(seg_char,"A    %4.2f",(float)distant/100);
					break;
		case 0x30 : sprintf(seg_char,"P1   %4.1f",(float)HZ_set/1000);
					break;
		case 0x31 : sprintf(seg_char,"P2    %2d",(unsigned int)hump_set);
					break;
		case 0x32 : sprintf(seg_char,"P3    %3.1f",(float)distant_set/100);
					break;
		default : break;
	}
	seg_tran(seg_char,seg_code);
}
bit led_1 =0;
bit led_2 =0;
bit led_3 =0;
bit led_4 =0;
bit led_5 =0;
bit led_6 =0;
bit led_7 =0;
bit led_8 =0;
unsigned char led_bits = 0;
void led_proc()
{
	if(led_slow > 100)
	{
		led_slow = 0;
		
		switch(sys_state)
		{
			case 0x00 : led_1  = 1; led_2  = 0; led_3  = 0;break;
			case 0x01 : led_1  = 1; led_2  = 0; led_3  = 0;break;
			case 0x30 : led_1 ^= 1; led_2  = 0; led_3  = 0;break;
			
			case 0x10 : led_2  = 1; led_1  = 0; led_3  = 0;break;
			case 0x31 : led_2 ^= 1; led_1  = 0; led_3  = 0;break;
			
			case 0x20 : led_3  = 1; led_2  = 0; led_1  = 0;break;
			case 0x21 : led_3  = 1; led_2  = 0; led_1  = 0;break;
			case 0x32 : led_3 ^= 1; led_2  = 0; led_1  = 0;break;
		}
		led_bits = 0;
		led_bits |= (led_1 ? 0x01 : 0);
		led_bits |= (led_2 ? 0x02 : 0);
		led_bits |= (led_3 ? 0x04 : 0);
		led_bits |= (led_4 ? 0x08 : 0);
		led_bits |= (led_5 ? 0x10 : 0);
		led_bits |= (led_6 ? 0x20 : 0);
		led_bits |= (led_7 ? 0x40 : 0);
		led_bits |= (led_8 ? 0x80 : 0);
		led_ctrol(led_bits);
	}
    
	
}





void key_proc(void)
{
	unsigned char key_val, key_down, key_up;
	static unsigned char key_old=0;
	if(key_slow < 10)
		return;
	
		key_slow = 0;
	
	
	
	key_val = key_read();
	
	key_down = key_val & (key_old ^ key_val);
	key_up = ~key_val & (key_old ^ key_val);
	key_old = key_val; //逻辑消抖    

	if(key_up||key_down )
		long_press = 0;
	
	
	switch(key_up)
	{
		case 4 :
			sys_state &= 0xf0;
			sys_state = (sys_state+16)&0x30;
			break;
		case 5 :
			if((sys_state>>4)==3 )
			{
				if(++sys_state>0x32)
					sys_state = 0x30;
			}
			break;
		case 6 :
			if((sys_state>>4)==2 )
			{
				sys_state ^= 1;
				
			}
			else if(sys_state == 0x30)
			{
				if(HZ_set<12000)
				HZ_set += 500;
				else
				HZ_set = 1000;	
			}
			else if(sys_state == 0x31)
			{
				if(hump_set<60)
				hump_set += 10;
				else
				hump_set = 10;
			}
			else if(sys_state == 0x32)
			{
				if(distant_set<120)
				distant_set += 10;
				else
				distant_set = 10;
			}
			break;
		case 7 :
			if((sys_state>>4)==0 )
			{
				sys_state ^= 1;
				
			}
			
			else if(sys_state == 0x30)
			{
				if(HZ_set>1000)
					HZ_set -= 500;
				else
					HZ_set = 12000;
			}
			else if(sys_state == 0x31)
			{
				if(hump_set>10)
					hump_set -= 10;
				else
					hump_set = 60;
			}
			else if(sys_state == 0x32)
			{
				if(distant_set>10)
					distant_set -= 10;
				else 
					distant_set = 120;
			}
			break;
	}
	if(((sys_state>>4)==1) && (long_press > 1000) && (key_old == 7))
	{
		relay_time = 0;
		AT24C02_Write((unsigned char*) &relay_time,0,1);
		long_press = 0;
	}
}
/*
void Uart_SendChar(unsigned char c)
{
  SBUF = c;
  while (TI == 0);
  TI = 0;
}

void send_string(unsigned char *str)
{
    while (*str)            // 当 *str != '\0' 时循环
    {
        Uart_SendChar(*str++);
    }
}
*/

bit relay_on = 0;
void data_proc(void)
{
	if(data_slow < 250)
		return;
	
		data_slow = 0;
	
	hump = Ad_Read(0x03)*100/255;
	if(hump > hump_set)
		led_5 = 1;
	else
		led_5 = 0;
	
	distant = ultrasound_measure();
	if(distant > distant_set)
	{
		led_6 =1;
		if(relay_on == 0)
		{
			uln_ctrol(0x10);
			relay_on = 1;
			relay_time++;
			
			AT24C02_Write((unsigned char*) &relay_time,0,1);
		}
			
	}
	else
	{
		if(relay_on == 1)
		{
			uln_ctrol(0x00);
			relay_on = 0;
			relay_time++;
			AT24C02_Write((unsigned char*) &relay_time,0,1);
		}
		led_6 =0;
		
	}
	
	if(hump <= hump_set)//小于设定值输出1V
	Da_Write(51);
	else if(hump >= 80)//大于80值//输出5V
	Da_Write(255);
	else
	Da_Write(51+204*(hump-hump_set)/(80-hump_set));
	
	
}


/*
void UartInit(void)		//9600bps@12.000MHz
{
	SCON = 0x50;		//8位数据,可变波特率
	AUXR |= 0x01;		//串口1选择定时器2为波特率发生器
	AUXR |= 0x04;		//定时器2时钟为Fosc,即1T
	T2L = 0xC7;		//设定定时初值
	T2H = 0xFE;		//设定定时初值
	AUXR |= 0x10;		//启动定时器2
	//ES = 1;
}
*/


//定时器2，做脉冲发生
void Timer5Init(void)		//100微秒@12.000MHz
{
	AUXR &= 0xFB;		//定时器时钟12T模式
	T2L = 0x9C;		//设置定时初值
	T2H = 0xFF;		//设置定时初值
	AUXR |= 0x10;		//定时器2开始计时
	IE2 |= 2<<1;
}

unsigned char PWM_TIME = 0;
unsigned char PWM_state = 1;

void T2_server() interrupt 12
{
	if(++PWM_TIME == 10) PWM_TIME = 0;
	
	if(PWM_TIME <= PWM_state)
	{
		if(relay_on)
			uln_ctrol(0x10+0x20);
		else
			uln_ctrol(0x20);
	}
	else 
	{
		if(relay_on)
			uln_ctrol(0x10);
		else
			uln_ctrol(0x00);
	}
		
	
}

idata unsigned char send_char[8]={0};//调试用
void T1_server(void) interrupt 3
{
	if(++uims == 1000)
	{
		HZ = (TH0<<8)|TL0;
		TH0 = 0;
		TL0 = 0;
		uims = 0;
		if(HZ > HZ_set)
		{
			led_4 = 1;
			PWM_state = 7;
		}
			
		else
		{
			led_4 = 0;
			PWM_state = 1;
		}
			
		
	
	}
	
	key_slow++;
	seg_slow++;
	long_press++;
	data_slow++;
	led_slow++;
	
	
	
	seg_display(seg_code[seg_pos],seg_pos);
	seg_pos = ++seg_pos & 7;
}


void main()
{
	system_init();
	Timer1Init();		//1毫秒@12.000MHz
	T0_Init(); 
	//UartInit();
	Timer5Init();
	while(1)
	{
		seg_proc();
		key_proc();
		data_proc();
		led_proc();
	}
}