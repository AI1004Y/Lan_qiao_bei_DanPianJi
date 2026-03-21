#ifndef _IIC_H
#define _IIC_H

#include "STC15F2K60S2.h"
#include "intrins.h"

#define PCF8591_ADC//∆Ù”√ADC
//#define PCF8591_DAC//∆Ù”√DAC
//#define EEPROM_AT24C02//∆Ù”√EEPROM




sbit SDA_IIC = P2^1;
sbit SCL_IIC = P2^0;

void IIC_Start(void);
void IIC_Stop(void);
bit IIC_WaitAck(void);
void IIC_SendAck(bit ackbit);
void IIC_SendByte(unsigned char byt);
unsigned char IIC_RecByte(void);

void PCF8591_Adc(unsigned char* ADC_Value);
//void PCF8591_Dac(unsigned char dat);

//void EEPROM_Read(unsigned char* pucBuf,unsigned char addr,unsigned char num); 
//void EEPROM_Write(unsigned char* pucBuf,unsigned char addr,unsigned char num);


#endif