#include <STC15F2K60S2.H>
unsigned char Ad_Read(unsigned char addr);
void Da_Write(unsigned char dat);
void AT24C02_Write(unsigned char *pucBuf,unsigned char ucAddress,unsigned char ucNum);
//void AT24C02_Read(unsigned char *pucBuf,unsigned char ucAddress,unsigned char ucNum);