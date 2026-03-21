#include <key.h>

//KEY
unsigned char key_read()
{
	unsigned int key_code=0;
	P44=0;P42=1;P35=1;P34=1;
	key_code=P3&0x0f;
	P44=1;P42=0;
	key_code=(key_code<<4)|(P3&0x0f);
	P42=1;P35=0;
	key_code=(key_code<<4)|(P3&0x0f);
	P35=1;P34=0;
	key_code=(key_code<<4)|(P3&0x0f);
	switch(~key_code)
	{
		case 0x8000: return 4;        	// S4
	    case 0x4000: return 5;        	// S5
	    case 0x2000: return 6;        	// S6
	    case 0x1000: return 7;        	// S7
	    case 0x0800: return 8;        	// S8
	    case 0x0400: return 9;        	// S9
	    case 0x0200: return 10;        	// S10
	    case 0x0100: return 11;        	// S11
	    case 0x0080: return 12;        	// S12
	    case 0x0040: return 13;        	// S13
	    case 0x0020: return 14;        	// S14
	    case 0x0010: return 15;        	// S15
	    case 0x0008: return 16;        	// S16
	    case 0x0004: return 17;        	// S17
	    case 0x0002: return 18;        	// S18
	    case 0x0001: return 19;        	// S19
	    case 0x0c00: return 20;        	// S8+9
	    default: return 0;
	}
}

//SEG
void seg_tran(unsigned char *seg_char,unsigned char *seg_code)
{
	unsigned char i,j=0,ucSeg_Code=0;
	for(i=0;i<8;i++,j++)
	{
		switch(seg_char[j])
		{
			case '0': ucSeg_Code=0xc0;break;//1100 0000 
			case '1': ucSeg_Code=0xf9;break;//1111 1001
			case '2': ucSeg_Code=0xa4;break;//1010 0100
			case '3': ucSeg_Code=0xb0;break;//1011 0000
			case '4': ucSeg_Code=0x99;break;//1001 1001
			case '5': ucSeg_Code=0x92;break;//1001 0010
			case '6': ucSeg_Code=0x82;break;//1000 0010
			case '7': ucSeg_Code=0xf8;break;//1111 1000
			case '8': ucSeg_Code=0x80;break;//1000 0000
			case '9': ucSeg_Code=0x90;break;//1001 0000
			case 'A': ucSeg_Code=0x88;break;//1000 1000
			case 'B': ucSeg_Code=0x83;break;//1000 0011 
			case 'C': ucSeg_Code=0xc6;break;//1100 0110
			case 'D': ucSeg_Code=0xa1;break;//1010 0001
			case 'E': ucSeg_Code=0x86;break;//1000 0110
			case 'F': ucSeg_Code=0x8e;break;//1000 1110
			case 'H': ucSeg_Code=0x89;break;//1000 1001
			case 'L': ucSeg_Code=0xc7;break;//1100 0111
			case 'N': ucSeg_Code=0xc8;break;//1100 1000
			case 'P': ucSeg_Code=0x8c;break;//1000 1100
			case 'U': ucSeg_Code=0xc1;break;//1100 0001
			case '-': ucSeg_Code=0xbf;break;//1011 1111
			default : ucSeg_Code=0xff;
		}
		if(seg_char[j+1]=='.')
		{
			ucSeg_Code &=0x7f;
			j++;
		}
		seg_code[i]=ucSeg_Code;
	}
}

void seg_disp(unsigned char *seg_code,unsigned char seg_pos)
{
	P2&=0x1f;
	
	P0=0xff;
	P2|=7<<5;
	P2&=0x1f;
	
	P0=1<<seg_pos;
	P2|=6<<5;
	P2&=0x1f;
	
	P0=seg_code[seg_pos];
	P2|=7<<5;
	P2&=0x1f;
	
}

 idata  unsigned char temp = 0x00;
 idata  unsigned char temp_old = 0xff;

void led_disp(unsigned char *ucLed)
{
	temp = (ucLed[0] << 0) | (ucLed[1] << 1) | (ucLed[2] << 2) | (ucLed[3] << 3) |
         (ucLed[4] << 4) | (ucLed[5] << 5) | (ucLed[6] << 6) | (ucLed[7] << 7);
	
	if(temp!=temp_old)
	{
		P2&=0x1f;
		
		P0=~temp;
		P2|=4<<5;
		P2&=0x1f;
		
		temp_old = temp;
	}
}


void relay(bit enable)
{
	P2&=0x1f;
	if(enable)
	P0=0x10;
	else
	P0=0;
	P2 |= 5<<5;
	P2&=0x1f;	
}