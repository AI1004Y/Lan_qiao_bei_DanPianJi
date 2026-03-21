#include <STC12C5A60S2.H>
#include <stdio.h>
#include <intrins.h>
#include <seg.h>
sbit Tx = P1^0;
sbit Rx = P1^1;

sfr T2H = 0xd6;
sfr T2L = 0xd7;

unsigned int uims=0;
unsigned char uiSeg_Dly=0;                    //设定不同函数延时
unsigned char  ucSeg_Dly=0;
unsigned char  ucKey_Dly=0;
unsigned char  ucLed_Dly=0;
unsigned char ucSeg_Pos=0;
unsigned char pucSeg_Code[]={0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
unsigned char pucSeg_char[]={0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};
float distant=0;
float distant_max=5.0;
bit flag=0;
void T0_Init()
{
	
	AUXR &= 0x7F;		//定时器时钟12T模式
	TMOD &= 0xF0;		//设置定时器模式
	TL0 = 0x18;		//设置定时初值
	TH0 = 0xFC;		//设置定时初值
	TF0 = 0;		//清除TF0标志
	
	ET0 = 1;                // 使能定时器0中断
    EA  = 1;                // 使能总中断

    TR0 = 1;                // 启动定时器

}

unsigned char Key_Read(void)
{
	unsigned int uiKey_Code;
	P44=0;P42=1;P35=1;P34=1;//扫描第一列
	uiKey_Code=P3 & 0x0f;
	P44=1;P42=0;//2
	uiKey_Code = (uiKey_Code<<4)|(P3&0x0f);
	P42=1;P35=0;//3
	uiKey_Code = (uiKey_Code<<4)|(P3&0x0f);
	P35=1;P34=0;
	uiKey_Code = (uiKey_Code<<4)|(P3&0x0f);
	switch(~uiKey_Code)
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

	// 0111=8 1011=9 8+9=0011 ~=1100 c

	/***************独立按键*****************
	switch(~P3 & 0xf)
  {
    case 0x8: return 4;            	// S4
    case 0x4: return 5;            	// S5
    case 0x2: return 6;            	// S6
    case 0x1: return 7;            	// S7
    default: return 0;
  }
*********************************************/
}



unsigned char Wave_data;
//超声波驱动

void Delay12us()		//@12.000MHz
{
	unsigned char i;

	_nop_();
	_nop_();
	i = 33;
	while (--i);
}


void Ut_Wave_Init()
{
	unsigned char i;
	for (i=0;i<8;i++)
	{
		Tx = 1;
		Delay12us();
		Tx = 0;
		Delay12us();
	}
}


unsigned char  Ut_Wave_Data()
{
	unsigned int time ;
	TMOD &= 0x0f;//定时器1模式配置
	TH1 = TL1 = 0;
	Ut_Wave_Init();//发送超声波信号
	TR1 = 1;
	while ((Rx==1)&&(TF1==0));
	TR1 = 0;
	if(TF1 == 0)
	{
		time = TH1<<8|TL1;
		return (time * 0.017);//cm
	}
	else 
	{
		TF1=0;
		return 0;
	}
}

void T0_Process(void) interrupt 1
{
  TH0 = 0xFC;             // 重装初值
  TL0 = 0x18;

                         // 重新开始计时

  if (++uims == 1000)             // 设定一个计时时间
  {
    uims = 0;
    
   
	  
	
	  
  }
  if(ucSeg_Dly>2)//延时
  {
	ucSeg_Dly = 0 ;
	Seg_Display(pucSeg_Code,ucSeg_Pos);
	ucSeg_Pos = ++ucSeg_Pos & 7 ;//位选从0-7循环
  }

  
	
  
	


  uiSeg_Dly++;                    //设定不同函数延时
  ucSeg_Dly++;
  ucKey_Dly++;
  ucLed_Dly++;
}

void UartInit(void)		//9600bps@12.000MHz
{
	SCON = 0x50;		//8位数据,可变波特率
	AUXR |= 0x01;		//串口1选择定时器2为波特率发生器
	AUXR |= 0x04;		//定时器2时钟为Fosc,即1T
	T2L = 0xC7;		//设定定时初值
	T2H = 0xFE;		//设定定时初值
	AUXR |= 0x10;		//启动定时器2
}

void Key_Proc(void)
{
  unsigned char ucKey_Val, ucKey_Dn, ucKey_Up;
  static unsigned char ucKey_Old;
  if (ucKey_Dly < 10)    //延时消抖         
    return;                       
  ucKey_Dly = 0;

  ucKey_Val = Key_Read();         
  ucKey_Dn = ucKey_Val & (ucKey_Old ^ ucKey_Val);
  ucKey_Up = ~ucKey_Val & (ucKey_Old ^ ucKey_Val);
  ucKey_Old = ucKey_Val; //逻辑消抖    
	if(distant>distant_max){flag=1;}else{flag=0;}
	distant=Ut_Wave_Data()*0.01f+0.01;
	
  
  switch (ucKey_Dn)
  {
    case 4:                       
      break;
    case 5:                       
      break;
    case 8:                             
      break;
    case 9:  	
				distant_max=distant;
				TI=1;
				printf("distant:%3.2f--distant_max:%3.2f\n\r",distant,distant_max);                           
      break;
  }
}

void main()
{
	Close_Peripheral();
	T0_Init();
	UartInit();
	TI=1;
	printf("distant:%3.2f\n\r",distant_max);
	while(1)
	{
		Key_Proc();
		
		if(uiSeg_Dly>200)
		{
			uiSeg_Dly=0;
			sprintf(pucSeg_char,"     %3.2f",distant);
			Seg_Tran(pucSeg_char,pucSeg_Code);
			
		}
		
		if(ucLed_Dly>50)
		{
			ucLed_Dly=0;
			if(flag==1)
			Led_Display(0x01);
			if(flag==0)
			Led_Display(0x00);
		}
		
	}
}