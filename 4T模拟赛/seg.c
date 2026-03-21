#include <seg.h>

void Seg_Tran(unsigned char *Seg_Char,unsigned char *Seg_Code)
{
	unsigned char i,j=0,ucSeg_Code=0;
	for(i=0;i<8;i++,j++)
	{
		switch(Seg_Char[j])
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
		if(Seg_Char[j+1]=='.')//
		{
			ucSeg_Code &= 0x7f;//0111 1111
			j++;
		}
		Seg_Code[i] = ucSeg_Code;
	}
}
// POS  6   
// SEG  7   
void Seg_Disp(unsigned char *Seg_Code,unsigned char Seg_Pos)
{
	P0  = 0xff ;         
	P2 |= 7 << 5;    
	P2 &= 0x1f; 
	
	P0  = 1 << Seg_Pos ;         
	P2 |= 6 <<5;    
	P2 &= 0x1f;
	
	P0  = Seg_Code[Seg_Pos] ;         
	P2 |= 7 <<5;    
	P2 &= 0x1f;
}
