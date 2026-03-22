#include <STC15F2K60S2.H>

void p0_out(unsigned char ucdata , unsigned char ucaddress) 
{
	P2 &= 0x1f;
	
	P0  = ucdata;
	P2 |= ucaddress << 5;
	P2 &= 0x1f;
	
}


void led_ctrol(unsigned char ucled)
{
	
	p0_out( ~ucled,4);
	
}


void uln_ctrol(unsigned char uculn)
{
	
	
	p0_out(uculn,5);
	
}

void system_init(void)
{
	P2 &= 0x1f;
	led_ctrol(0);
	uln_ctrol(0);
}


void seg_tran(unsigned char *seg_char,unsigned char *seg_code)
{
	unsigned char i=0,j=0,temp=0;
	
	for(i=0,j=0;i<8;i++,j++)
	{
		switch(seg_char[j])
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
			  default: temp = 0xff;                	// 1 1 1 1 1 1 1 1
		}
		if(seg_char[j+1] == '.')
		{
			temp &= 0x7f;
			j++;
		}
		seg_code[i] = temp;
	}
	
}

void seg_display(unsigned char seg_code,unsigned char seg_pos)
{
	p0_out(0xff,7);
	p0_out(1<<seg_pos,6);
	p0_out(seg_code,7);
}