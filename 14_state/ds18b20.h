#ifndef __DS18B20_H__
#define __DS18B20_H__

unsigned int tempc_read(void);
void PCF8591_Dac(unsigned char ucDac);
unsigned char PCF8591_Adc(unsigned char ucAin);

#endif