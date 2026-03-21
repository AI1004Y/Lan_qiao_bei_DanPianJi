#ifndef __SEG_H__
#define __SEG_H__

//函数声明，声明需要在主函数中调用的即可
void P0_Out(unsigned char ucDate,unsigned char ucAddress);
void Led_Display(unsigned char ucLed);
void Uln_Ctrl(unsigned char ucUln);
void Close_Peripheral(void);
void Seg_Tran(unsigned char  *pucSeg_Char,unsigned char *pucSeg_Code);
void Seg_Display(unsigned char *pucSeg_Code,unsigned char ucSeg_Pos);

#endif