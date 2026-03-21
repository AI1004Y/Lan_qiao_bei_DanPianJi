//@2026.3.5 20.22
#include <STC15F2K60S2.H>
#include <onewire.h>
#include <iic.h>
#include <ultrasound.h>
#include <key.h>
#include <stdio.h>
#include <math.h>
unsigned char Key_Val,Key_Down,Key_Old,Key_Up;
unsigned char key_dely=0;
unsigned char seg_slow=0;
unsigned char key_slow=0;
unsigned int wave_time=0;
unsigned char seg_pos=0;
unsigned char seg_char[9] = {0,0,0,0,0,0,0,0,0};
unsigned char seg_code[8] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
unsigned char blink=0;
unsigned char led_state[8] = {0,0,0,0,0,0,0,0};
unsigned char state=0x10;
float tempC=0.0;
unsigned char temp_set=30;
unsigned char light=0;
unsigned char distant=0;
unsigned char distant_old=0;
unsigned char distant_set=30;
unsigned char relay_time=0;
static bit relay_on = 0; 
unsigned int uims=0;
unsigned char danger_flag=0;//高四位接近，低四位高温
bit wave_flag=0;
bit wave_lock_flag=0;
bit jiejin_flag=0;
bit gaowen_flag=0;
unsigned char wave_state=0;//高四位旧状态，第四位当前状态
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

void T0_server() interrupt 1
{
	blink++;
	if(uims++ >= 1000)
	{
		uims=0;
		wave_flag=1;
	}
	
	if(wave_lock_flag)
	{
		wave_time++;
			
	}
	
	seg_slow++;
	key_slow++;
	
	seg_disp(seg_code,seg_pos);
	seg_pos = ++seg_pos&7;
}

void Uart_Init(void) // 9600bps@12.000MHz
{
  SCON = 0x50;  
  AUXR |= 0x01; 
  AUXR &= 0xFB; 
  T2L = 0xE6;  
  T2H = 0xFF;  
  AUXR |= 0x10; 
  ES = 1;       
  EA = 1;
}
void seg_proc()
{
	if(seg_slow<200)return;
	seg_slow = 0;
	tempC = rd_temp();if(tempC>temp_set)gaowen_flag=1;else gaowen_flag = 0;
					light = Ad_Read(1); 
					if(light >= 153) light = 1;
					else if (light >= 102) light = 2;
					else if (light >= 51) light = 3;
					else   light = 4;
	switch(state)
	{
		case 0x10:	
					
					sprintf(seg_char,"C%02d   N%d",(unsigned int)tempC,(unsigned int)light);break;//环境
		case 0x20:	
					sprintf(seg_char,"L%d   %03d",(unsigned int)(wave_state&0x0f),(unsigned int)distant);break;//运动
		case 0x30:	
					sprintf(seg_char,"PC    %2d",(unsigned int)temp_set);break;//参数
		case 0x31:	
					sprintf(seg_char,"PL    %2d",(unsigned int)distant_set);break;//参数
		case 0x40:	
					sprintf(seg_char,"NC  %4d",(unsigned int)relay_time);break;//统计
		default:break;
	}
	seg_tran(seg_char,seg_code);
}

void key_proc()
{
	
	if(key_slow<10) return;
	key_slow = 0;//减速
	
	Key_Val = key_read();//读取键值
	Key_Down = Key_Val & (Key_Old ^ Key_Val);//上升沿
	Key_Up = ~Key_Val & (Key_Old ^ Key_Val);//下降沿
	Key_Old = Key_Val;//辅助扫描变量
	
	if((state >> 4) == 4)
	{
		if(Key_Old == 20)
		{
			key_dely++;
			if(key_dely > 200)
			{
				key_dely=0;
				relay_time=0;
			}
		}
			
	}
	
	if(Key_Up==4)
	{
		state &= 0xfe;
		state += (1<<4);
		if(state > 0x40)
			state = 0x10;	
	}
	if((state >> 4) == 3)
	{
		switch(Key_Up)
		{
			case 5: if(state==0x30) state=0x31;
					else if(state==0x31) state=0x30;	
					break;
			
			case 8: if(state==0x30)
					{
						if(temp_set<80)
							temp_set++;
					
					}
					else if(state==0x31)
					{
						if(distant_set<80)
							distant_set+=5;
					}
					break;
			
			case 9: if(state==0x30)
					{
						if(temp_set>20)
							temp_set--;
					
					}
					else if(state==0x31)
					{
						if(distant_set>20)
							distant_set-=5;
					}
					break;
		}
		
	}
	
	
		
	
}

void wave_date_proc()
{
	if(wave_flag == 0)
		return;
	wave_flag=0;
	//距离更新
	distant_old = distant;
	distant = Wave_Data();
	if(distant <distant_set) 
		jiejin_flag = 1;
	else
		jiejin_flag = 0;
	//锁定计时
	if(wave_lock_flag)
	{
		if(wave_time > 3000)
		{
			wave_lock_flag = 0;
		}
		return;//锁定期间不操作
	}
		
	
	wave_state &= 0xf0;// 保存旧状态（高4位），清除低4位准备更新
	
	
	if(abs(distant-distant_old) < 5)
	{
		wave_state |= 0x01;//L1
	}
	else if(abs(distant-distant_old) < 10)
	{
		wave_state |= 0x02;//L2
	}
	else 
	{
		wave_state |= 0x03;//L3
	}
	
	//判断状态是否改变
	if((wave_state>>4)!=(wave_state&0x0f))
	{
		wave_state &= 0x0f; //更新旧状态
		wave_state |= (wave_state<<4);
		wave_lock_flag=1;
		wave_time = 0;
	}
	
	
	
}

void led_peoc()
{
	if(blink<100)
		return;
	blink = 0;
	
	if((state>>4)==3)
		return;
	if(jiejin_flag)
	{
		switch(light)
		{
			case 1 : led_state[0]=1; led_state[1]=0; led_state[2]=0; led_state[3]=0; break;
			case 2 : led_state[0]=1; led_state[1]=1; led_state[2]=0; led_state[3]=0; break;
			case 3 : led_state[0]=1; led_state[1]=1; led_state[2]=1; led_state[3]=0; break;
			case 4 : led_state[0]=1; led_state[1]=1; led_state[2]=1; led_state[3]=1; break;
			default : break;
		}
		if(gaowen_flag)
		{
			if(!relay_on)
			{
				relay(1);
				relay_on = 1;
				relay_time++;
			}				
			
		}
		else
		{
            if(relay_on)  // 高温条件解除，关闭继电器
            {
                relay(0);
                relay_on = 0;
            }
        }
			
	}
	else
	{
		led_state[0]=0; led_state[1]=0; led_state[2]=0; led_state[3]=0; relay(0);
		if(relay_on)
        {
            relay(0);
            relay_on = 0;
        }
	}
	
	if((wave_state&0x0f)==1)
	{
		led_state[7] = 0;
	}
	else if((wave_state&0x0f)==2)
	{
		led_state[7] = 1;
	}
	if((wave_state&0x0f)==3)
	{
		led_state[7] = ~led_state[7];
	}
	led_disp(led_state);
	
}

void main()
{
	P0=0xff;
	P2&=0x1f;
	P2|=0x80;
	P2&=0x1f;
	
	P0=0x00;
	P2&=0x1f;
	P2|=0xa0;
	P2&=0x1f;
	
	
	Uart_Init();
	Timer0Init();
	twice:;
	tempC=rd_temp();
	if(tempC==85.0) goto twice;
	while(1)
	{
		seg_proc();
		key_proc();
		wave_date_proc();
		led_peoc();
	}
}