#include <STC12C5A60S2.H>


#define LED  4            //LED对应地址

void P0_Out(unsigned char ucDate,unsigned char ucAddress)
{
	P0  = ucDate ;         //P0口输出数据
	P2 |= ucAddress<<5;    //P2口高三位（27-25）打开对应锁存器地址
	P2 &= 0x1f;            //关闭锁存器
}


void Led_Display(unsigned char ucLed)
{
	P0_Out(~ucLed,LED);    //取反代表低电平点亮
}

#define ULN  5            //ULN对应地址
void Uln_Ctrl(unsigned char ucUln)
{
	P0_Out(ucUln,ULN);     //继电器第5位,蜂鸣器第6位  高电平有效
}

void Close_Peripheral(void)
{
	P2 &= 0x1f;            //锁存器复位关闭
	Led_Display(0);        //关闭LED
	Uln_Ctrl(0);           //关闭蜂鸣器与继电器
}

//pucSeg_Char-所显示的字符，pucSeg_Code-显示的数码管段码
void Seg_Tran(unsigned char  *pucSeg_Char,unsigned char *pucSeg_Code)
{
	unsigned char i,j=0,ucSeg_Code;
	for(i=0;i<8;i++,j++)//i对应遍历8位数码管，确定每位段码。j对应字符位
	{
		switch(pucSeg_Char[j])
		{
			case '0': ucSeg_Code=0xc0;break;//1100 0000 低电平点亮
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
			case 'B': ucSeg_Code=0x83;break;//1000 0011小写
			case 'C': ucSeg_Code=0xc6;break;//1100 0110
			case 'D': ucSeg_Code=0xa1;break;//1010 0001小写
			case 'E': ucSeg_Code=0x86;break;//1000 0110
			case 'F': ucSeg_Code=0x8e;break;//1000 1110
			case 'H': ucSeg_Code=0x89;break;//1000 1001
			case 'L': ucSeg_Code=0xc7;break;//1100 0111
			case 'N': ucSeg_Code=0xc8;break;//1100 1000
			case 'P': ucSeg_Code=0x8c;break;//1000 1100
			case 'U': ucSeg_Code=0xc1;break;//1100 0001
			case '-': ucSeg_Code=0xcb;break;//1011 1111
			default : ucSeg_Code=0xff;
			
		}
		if(pucSeg_Char[j+1]=='.')//如果显示字符下一位为.则将此位.点亮
		{
			ucSeg_Code &= 0x7f;//0111 1111
			j++;
		}
		pucSeg_Code[i] = ucSeg_Code;
	}
}

#define POS  6   //数码管位选
#define SEG  7   //数码管段选
void Seg_Display(unsigned char *pucSeg_Code,unsigned char ucSeg_Pos)
{
	P0_Out(0xff,SEG);//消除残影
	P0_Out(1<<ucSeg_Pos,POS);//位选
	P0_Out(pucSeg_Code[ucSeg_Pos],SEG);//段选
}


