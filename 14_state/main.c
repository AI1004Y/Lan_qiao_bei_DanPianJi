#include <STC15F2K60S2.H>
#include <seg.h>
#include <stdio.h>
#include <ds18b20.h>
//@12:30 - 16.25 17.20
//7h 18min -4 = 3h 18min + 1h = 4h

unsigned char seg_code[8] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
unsigned char seg_char[12] = {0};
unsigned char send_char[10] = {0};
unsigned char seg_pos = 0;
unsigned char seg_slow = 0;
idata unsigned char stove_arry[13] = {0,0,0,0};
unsigned char sys_state = 0;
unsigned int tempC = 0;
unsigned char temp_set = 30;
int distant = 0;
unsigned char distant_set = 40;
int distant_correct = 0;
short stove_out_count = 0;
unsigned int sound_speed = 340;
float dac_low = 1.0;

unsigned char key_slow = 0;
unsigned char key_old = 0;
unsigned int long_press = 0;
unsigned int data_slow = 0;
unsigned char led_slow = 0;
unsigned char led = 0;
unsigned int keep_long = 0;
unsigned int out_long = 0;
void Timer1Init(void);
void seg_proc(void);
void key_proc(void);
unsigned int wave(void);
void data_proc(void);
void led_proc(void);
bit relay_on = 0;
bit keep_flag = 0;
bit stove_flag = 0;
bit cando_flag = 0;

void UartInit(void)		//9600bps@12.000MHz
{
	SCON = 0x50;		//8位数据,可变波特率
	AUXR |= 0x01;		//串口1选择定时器2为波特率发生器
	AUXR |= 0x04;		//定时器2时钟为Fosc,即1T
	T2L = 0xC7;		//设定定时初值
	T2H = 0xFE;		//设定定时初值
	AUXR |= 0x10;		//启动定时器2
}
void UartSendByte(unsigned char dat)
{
    SBUF = dat;
    while (!TI);            // 等待发送完成标志置位
    TI = 0;                 // 清除发送完成标志
}
void UartSendString(char *str)
{
    while (*str)            // 遍历字符串直到结束符
    {
        UartSendByte(*str++);
    }
}
void main()
{
	close_all();
	Timer1Init();
	//UartInit();
	twice:;
	tempC =tempc_read();
	if(tempC/16 == 85)
		goto twice;
	
	while(1)
	{
		seg_proc();
		key_proc();
		data_proc();
		led_proc();
	}
}
void Timer1Init(void)		
{
	AUXR &= 0xBF;		
	TMOD &= 0x0F;		
	TL1 = 0x18;		
	TH1 = 0xFC;		
	TF1 = 0;		
	TR1 = 1;		
	EA = 1;
	ET1 = 1;
}

void t0_server(void) interrupt 3
{
	keep_long++;
	out_long++;
	data_slow++;
	led_slow++;
	key_slow++;
	seg_slow++;
	long_press++;
	seg_disp(seg_code[seg_pos],seg_pos);
	seg_pos = ++seg_pos&7;
}


bit led8 = 0;
void seg_proc(void)
{
	if(seg_slow < 100)
		return;
	
	seg_slow = 0;
	
	switch(sys_state)
	{
		case 0x00: sprintf(seg_char,"%4.1f-%4d",tempC/16.0,distant);break;
		case 0x01: sprintf(seg_char,"%4.1f-%5.2f",tempC/16.0,((float)distant)/100);break;
		
		case 0x10: sprintf(seg_char,"P1    %2u",(unsigned int)distant_set);break;
		case 0x11: sprintf(seg_char,"P2    %2u",(unsigned int)temp_set);break;
		
		case 0x20: sprintf(seg_char,"F1   %3d",distant_correct);break;
		case 0x21: sprintf(seg_char,"F2   %2u",sound_speed);break;
		case 0x22: sprintf(seg_char,"F3    %3.1f",dac_low);break;
		
	}
	seg_tran(seg_char,seg_code);
}

void adc_out(unsigned char out_distance,float out_dac_low)
{
	if(out_distance <= 10)
		{
			PCF8591_Dac(out_dac_low/5.0*255); 
		}
		else if (out_distance <= 90)
		{
			PCF8591_Dac((out_distance-10)/80.0*(5 - out_dac_low)*51+51*out_dac_low); 
		}
		else
		{
			PCF8591_Dac(255); 
		}
}

void key_proc(void)
{
	unsigned char key_down = 0,key_up = 0;;
	if(key_slow < 10)
		return;
	key_slow = 0;
	
	
	
	key_down = key_read();
	
	  if (key_down != key_old)        	
	  {
		key_up = key_old;           	
		key_old = key_down;
		
	  } 
	  else 
	  {
		key_up = 0; 
		key_down = 0;		  
	  }
	  
	  if(key_up||key_down )
		long_press = 0;
	
	    if((key_old == 20)&&(long_press > 2000))
	  {
		  sys_state = 0;
		  temp_set = 30;
		  distant_set = 40;
		  distant_correct = 0;
		  sound_speed = 340;
		  dac_low = 1.0;
		  long_press = 0;


	  }
	  if(keep_flag)
		  return;
	  if(key_down == 4)
	  {
		  sys_state &= 0xf0;
		  sys_state += 16;
		  if(sys_state > 0x20)
			  sys_state = 0;
	  }
	
	  if(key_down == 5)
	  {
		  if((sys_state>>4)==0)
		  {
			  sys_state ^= 1;
		  }  
		  else if((sys_state>>4)==1)
		  {
			  sys_state ^= 1;
		  }
		  else if((sys_state>>4)==2)
		  {
			  sys_state++;
			  if(sys_state>0x22)
				  sys_state = 0x20;
		  }
	  }
		  
	  if(key_down == 8)
	  {
		  if(sys_state==0x10)
		  {
			  if(distant_set<90)
			  distant_set += 10;
		  }  
		  else if(sys_state==0x11)
		  {
			  if(temp_set<80)
			  temp_set += 1;
		  }
		  else if(sys_state==0x20)
		  {
			  if(distant_correct < 90)
			  distant_correct += 5;
		  }
		  else if(sys_state==0x21)
		  {
			  if(sound_speed < 9990)
			  sound_speed += 10;
		  }
		   else if(sys_state==0x22)
		  {
			  if(dac_low < 2.0)
			  dac_low += 0.1;
		  }
		   else if((sys_state==0x00)||(sys_state==0x01))
		  {
			 if(keep_flag == 0)
			 {
				 keep_flag = 1;
				 keep_long = 0;
				 stove_out_count = 0;
			 }
		  }
	  }
	  if(key_down == 9)
	  {
		  if(sys_state==0x10)
		  {
			  if(distant_set > 10)
			  distant_set -= 10;
		  }  
		  else if(sys_state==0x11)
		  {
			  if(temp_set > 0)
			  temp_set -= 1;
		  }
		  else if(sys_state==0x20)
		  {
			  if(distant_correct > -90)
			  distant_correct -= 5;
		  }
		  else if(sys_state==0x21)
		  {
			  if(sound_speed > 10)
			  sound_speed -= 10;
		  }
		   else if(sys_state==0x22)
		  {
			  if(dac_low > 0.1)
			  dac_low -= 0.1;
		  }
		  else if((sys_state==0x00)||(sys_state==0x01))
		  {
			out_long = 0;
			cando_flag = 1;
			stove_out_count = 0;
		  }
	  }
  }
				
					
				
					
	
	  
	



void data_proc(void)
{
	if(data_slow < 100)
		return;
	data_slow = 0;
	
	tempC = tempc_read();

	distant = wave();
	distant = distant*sound_speed/340 + distant_correct;
	if(cando_flag)
	{
		if(stove_out_count == 0)
		{
			stove_out_count = 1;
			adc_out(stove_arry[0],dac_low);
			
		}
		else if(out_long > 500 && stove_out_count == 1)
		{
			stove_out_count = 2;
			adc_out(stove_arry[1],dac_low);
		
		}
		else if(out_long > 1000 && stove_out_count == 2)
		{
			stove_out_count = 3;
			adc_out(stove_arry[2],dac_low);
			
		}
		else if(out_long > 1500 && stove_out_count == 3)
		{
			stove_out_count = 4;
			adc_out(stove_arry[3],dac_low);
			
		}
		else if(out_long > 2000 && stove_out_count == 4)
		{
			stove_out_count = 5;
			adc_out(stove_arry[4],dac_low);
			
		}
		else if(out_long > 2500 && stove_out_count == 5)
		{
			stove_out_count = 6;
			adc_out(stove_arry[5],dac_low);
			
		}
		else if(out_long > 3000 && stove_out_count == 6)
		{
			stove_out_count = 7;
			adc_out(stove_arry[6],dac_low);
			
		}
		else if(out_long > 3500 && stove_out_count == 7)
		{
			stove_out_count = 8;
			adc_out(stove_arry[7],dac_low);
			
		}
		else if(out_long > 4000 && stove_out_count == 8)
		{
			stove_out_count = 9;
			adc_out(stove_arry[8],dac_low);
			
		}
		else if(out_long > 4500 && stove_out_count == 9)
		{
			stove_out_count = 10;
			adc_out(stove_arry[9],dac_low);
			
		}
		else if(out_long > 5000 && stove_out_count == 10)
		{
			stove_out_count = 11;
			adc_out(stove_arry[10],dac_low);
			
		}
		else if(out_long > 5500 && stove_out_count == 11)
		{
			stove_out_count = 12;
			adc_out(stove_arry[11],dac_low);
			cando_flag = 0;
			
		}
	}
	if(keep_flag == 1)
	{
		if( stove_out_count == 0)
		{
			stove_out_count = 1;
			stove_arry[0] = distant;
			
		}
		else if(keep_long > 500 && stove_out_count == 1)
		{
			stove_out_count = 2;
			stove_arry[1] = distant;
			
		}
		else if(keep_long > 1000 && stove_out_count == 2)
		{
			stove_out_count = 3;
			stove_arry[2] = distant;
			
		}
		else if(keep_long > 1500 && stove_out_count == 3)
		{
			stove_out_count = 4;
			stove_arry[3] = distant;
			
		}
		else if (keep_long > 2000 && stove_out_count == 4)
		{
			stove_out_count = 5;
			stove_arry[4] = distant;
			
		}
		else if (keep_long > 2500 && stove_out_count == 5)
		{
			stove_out_count = 6;
			stove_arry[5] = distant;
			
		}
		else if(keep_long > 3000 && stove_out_count == 6)
		{
			stove_out_count = 7;
			stove_arry[6] = distant;
			
		}
		else if(keep_long > 3500 && stove_out_count == 7)
		{
			stove_out_count = 8;
			stove_arry[7] = distant;
			
		}
		else if(keep_long > 4000 && stove_out_count == 8)
		{
			stove_out_count = 9;
			stove_arry[8] = distant;
			
		}
		else if (keep_long > 4500 && stove_out_count == 9)
		{
			stove_out_count = 10;
			stove_arry[9] = distant;
			
			
		}
		else if (keep_long > 5000 && stove_out_count == 10)
		{
			stove_out_count = 11;
			stove_arry[10] = distant;
		
		}
		else if (keep_long > 5500 && stove_out_count == 11)
		{
			stove_out_count = 12;
			stove_arry[11] = distant;
			
		}

	}
	
	if(keep_long > 6000)
	{
		keep_long = 0;
		keep_flag = 0;
		stove_flag = 1;
	}
	
	
	
	if((distant_set - 5) <= distant && (distant_set + 5) >= distant  && (tempC/16) <= temp_set)
	{
			if(relay_on == 0)
			{
				relay_on = 1;
				uln_ctrol(0x10);
			}
				
		
	}
	else
	{
		if(relay_on == 1)
			{
				relay_on = 0;
				uln_ctrol(0x00);
			}
	}
}

unsigned led_temp = 0;
void led_proc(void)
{
	if(led_slow < 100)
		return;
		led_slow = 0;
	
	if((sys_state>>4)==1)
	{
		led = 0;
		led |=0x80;
	}
	else
	{
		led &=0x7f;
	}
	
	if((sys_state>>4)==2)
	{
		
		led ^=1;
	}
	else
	{
		led &=0xfE;
	}
	
	if((sys_state>>4)==0)
	{
		if(distant > 255)
			led = 0xff;
		else
		{
			led = distant;
		}
	}

		
	led_ctrol (led);
	
}

sbit TX     = P1^0;
sbit RX     = P1^1;
unsigned int wave(void)
{
	unsigned char num = 10;
	//EA = 0;
	TX = 0;
	CL = 0xf4;
	CH = 0xff;
	CR = 1;

	while(num--)
	{
		while (!CF);
		TX ^= 1;
		CL = 0xf4;
		CH = 0xff;
		CF = 0;
	}
	CR = 0;

	CL = 0;
	CH = 0;
	CR = 1;
	while(RX && !CF);
	CR = 0;
	//EA = 1;
	return ((CH<<8)+CL)*0.017 ;

}