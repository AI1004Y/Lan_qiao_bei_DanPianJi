sfr  P0 = 0x80;
sfr  P2 = 0xA0;
// P0输出: ucData——数据，ucAddr——地址（4~7）
void P0_Out(unsigned char ucData, unsigned char ucAddr)
{
  P0 = ucData;                      	// P0输出数据
  P2 |= ucAddr << 5;                	// 置位P27~P25
  P2 &= 0x1f;                       	// 复位P27~P25
}
// LED显示: ucLed——LED值
void Led_Disp(unsigned char ucLed)
{
  P0_Out(~ucLed, 4);
}
// ULN控制：ucUln=0：关闭继电器，ucUln=0x10：打开继电器
void Uln_Ctrl(unsigned char ucUln)
{
  P0_Out(ucUln, 5);
}
// 关闭外设
void Close_Peripheral(void)
{
  P2 &= 0x1f;                     		// 复位P27~P25
  Led_Disp(0);                    		// 熄灭LED
  Uln_Ctrl(0);                    		// 关闭继电器和蜂鸣器
}
// 数码管转换：pucSeg_Char—显示字符，pucSeg_Code—显示代码
void Seg_Tran(unsigned char *pucSeg_Buf, unsigned char *pucSeg_Code)
{
  unsigned char i, j=0, temp;
  for (i=0; i<8; i++, j++)
  {
    switch (pucSeg_Buf[j]) 
    { // 低电平点亮段，段码[MSB...LSB]对应码顺序为[dp g f e d c b a]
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
    if (pucSeg_Buf[j+1] == '.')
    {
      temp = temp&0x7f;              	// 点亮小数点
      j++;
    }
    pucSeg_Code[i] = temp;
  }
}
// 数码管显示：ucSeg_Code-显示代码，ucSeg_Pos-显示位置
void Seg_Disp(unsigned char ucSeg_Code, unsigned char ucSeg_Pos)
{
  P0_Out(0xFF, 7);                  	// 消隐
  P0_Out(1<<ucSeg_Pos, 6);          	// 位选
  P0_Out(ucSeg_Code, 7);            	// 段选
}
