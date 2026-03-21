#include <seg.h>

void p0_out(unsigned char ucdata,unsigned char ucaddress)
{
	P0 = 0x00;
	
	P2 &= 0x1f;
	P0  = ucdata;
	P2 |= ucaddress<<5;
	
	P2 &= 0x1f;
}


void led_ctrol(unsigned char ucled)
{
	p0_out(~ucled,4);
}

void beep_ctrol(unsigned char ucbeep)
{
	p0_out(ucbeep,5);
}

void close_all(void)
{
	led_ctrol(0);
	beep_ctrol(0);
}

void seg_tran(unsigned char* ucseg_char,unsigned char* tran_seg_code)
{
	unsigned char i=0,j=0,temp=0;
	for(i=0,j=0;i<8;i++,j++)
	{
		switch(ucseg_char[j])
		{
			case '0': temp = 0xc0; break;        	// 1 1 0 0 0 0 0 0
		  case '1': temp = 0xf9; break;        	// 1 1 1 1 1 0 0 1
	//    case '1': temp = 0xcf; break;        	// 1 1 0 0 1 1 1 1
		  case '2': temp = 0xa4; break;        	// 1 0 1 0 0 1 0 0
		  case '3': temp = 0xb0; break;        	// 1 0 1 1 0 0 0 0
	//    case '3': temp = 0x86; break;        	// 1 0 0 0 0 1 1 0
		  case '4': temp = 0x99; break;        	// 1 0 0 1 1 0 0 1
	//    case '4': temp = 0x8b; break;        	// 1 0 0 0 1 0 1 1
		  case '5': temp = 0x92; break;        	// 1 0 0 1 0 0 1 0
		  case '6': temp = 0x82; break;        	// 1 0 0 0 0 0 1 0
	//    case '6': temp = 0x90; break;        	// 1 0 0 1 0 0 0 0
		  case '7': temp = 0xf8; break;        	// 1 1 1 1 1 0 0 0
		  case '8': temp = 0x80; break;        	// 1 0 0 0 0 0 0 0
		  case '9': temp = 0x90; break;        	// 1 0 0 1 0 0 0 0
		  case 'A': temp = 0x88; break;        	// 1 0 0 0 1 0 0 0
		  case 'B': temp = 0x83; break;        	// 1 0 0 0 0 0 1 1
		  case 'C': temp = 0xc6; break;        	// 1 1 0 0 0 1 1 0
		  case 'D': temp = 0xA1; break;        	// 1 0 1 0 0 0 0 1
		  case 'E': temp = 0x86; break;        	// 1 0 0 0 0 1 1 0
		  case 'F': temp = 0x8E; break;        	// 1 0 0 0 1 1 1 0
		  case 'H': temp = 0x89; break;        	// 1 0 0 0 1 0 0 1
		  case 'L': temp = 0xC7; break;        	// 1 1 0 0 0 1 1 1
		  case 'N': temp = 0xC8; break;        	// 1 1 0 0 1 0 0 0
		  case 'P': temp = 0x8c; break;        	// 1 0 0 0 1 1 0 0
		  case 'U': temp = 0xC1; break;        	// 1 1 0 0 0 0 0 1
		  case '-': temp = 0xbf; break;        	// 1 0 1 1 1 1 1 1
		  default: temp = 0xff;    
		}
		if(ucseg_char[j+1] == '.')
		{
			temp &= 0x7f;
			j++;
		}
		tran_seg_code[i] = temp;
	}
}

void seg_disp(unsigned char ucseg_code,unsigned char ucseg_pos)
{
	p0_out(0xff,7);
	p0_out(1<<ucseg_pos,6);
	p0_out(ucseg_code,7);
}


unsigned char key_read(void)
{
	unsigned int key_code = 0;
	
	P44 = 0;P42 = 1;P35 = 1;P34 = 1;
	key_code = P3;
	P44 = 1;P42 = 0;
	key_code = (key_code<<4)|(P3&0x0f);
	P42 = 1;P35 = 0;
	key_code = (key_code<<4)|(P3&0x0f);
	P35 = 1;P34 = 0;
	key_code = (key_code<<4)|(P3&0x0f);
	
	switch(~key_code)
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
}
sbit TX     = P1^0;
sbit RX     = P1^1;
unsigned char Dist_Meas(void)
{
  unsigned char ucNum = 10;

  // TX引脚发送40KHz方波信号驱动超声波发送探头
  TX = 0;
  CL = 0xf4;                          // 设置PCA低8位定时值
  CH = 0xff;                          // 设置PCA高8位定时值
  CR = 1;                             // 启动PCA
  while (ucNum--)
  {
    while (!CF);                      // 等待PCA定时时间到
    TX ^= 1;                          // 翻转TX
    CL = 0xf4;                        // 重置PCA低8位定时值
    CH = 0xff;                        // 重置PCA高8位定时值
    CF = 0;
  }
  CR = 0;                             // 关闭PCA
  // 接收计时
  CL = 0;                             // 设置PCA低8位定时值
  CH = 0;                             // 设置PCA高8位定时值
  CR = 1;
  while(RX && !CF);                 	// 等待下降沿
  CR = 0;
  return ((CH<<8)+CL)*0.017;        	// 计算距离：340*100/1000000/2
}
