/*	# 	单总线代码片段说明
	1. 	本文件夹中提供的驱动代码供参赛选手完成程序设计参考。
	2. 	参赛选手可以自行编写相关代码或以该代码为基础，根据所选单片机类型、运行速度和试题
		中对单片机时钟频率的要求，进行代码调试和修改。
*/

//
#include <STC15F2K60S2.H>
sbit DQ = P1^4;

void Delay_OneWire(unsigned int t)  
{
	unsigned char i;
	while(t--){
		for(i=0;i<12;i++);
	}
}

//
void Write_DS18B20(unsigned char dat)
{
	unsigned char i;
	for(i=0;i<8;i++)
	{
		DQ = 0;
		DQ = dat&0x01;
		Delay_OneWire(5);
		DQ = 1;
		dat >>= 1;
	}
	Delay_OneWire(5);
}

//
unsigned char Read_DS18B20(void)
{
	unsigned char i;
	unsigned char dat;
  
	for(i=0;i<8;i++)
	{
		DQ = 0;
		dat >>= 1;
		DQ = 1;
		if(DQ)
		{
			dat |= 0x80;
		}	    
		Delay_OneWire(5);
	}
	return dat;
}

//
bit init_ds18b20(void)
{
  	bit initflag = 0;
  	
  	DQ = 1;
  	Delay_OneWire(12);
  	DQ = 0;
  	Delay_OneWire(80);
  	DQ = 1;
  	Delay_OneWire(10); 
    initflag = DQ;     
  	Delay_OneWire(5);
  
  	return initflag;
}

unsigned int tempc_read(void)
{
	unsigned char low,high;
	init_ds18b20();

	Write_DS18B20(0xcc);
	Write_DS18B20(0x44);

	init_ds18b20();
	Write_DS18B20(0xcc);
	Write_DS18B20(0xBE);

	low = Read_DS18B20();
	high = Read_DS18B20();

	return (high<<8)+low;
}

#define DELAY_TIME 5
// I2C引脚定义

sbit SCL = P2^0;              		// 时钟线
sbit SDA = P2^1;              		// 数据线

void I2C_Delay(unsigned char i)
{
  while(i--);
}
// I2C起始条件
void I2C_Start(void)
{
  SDA = 1;
  SCL = 1;
  I2C_Delay(DELAY_TIME);
  SDA = 0;
  I2C_Delay(DELAY_TIME);
}
// I2C停止条件
void I2C_Stop(void)
{
  SDA = 0;
  SCL = 1;
  I2C_Delay(DELAY_TIME);
  SDA = 1;
  I2C_Delay(DELAY_TIME);
}
// I2C发送应答：0-应答，1-非应答
void I2C_SendAck(bit bAck)
{
  SCL = 0;
  SDA = bAck;
  I2C_Delay(DELAY_TIME);
  SCL = 1;
  I2C_Delay(DELAY_TIME);
  SCL = 0; 
  SDA = 1;
  I2C_Delay(DELAY_TIME);
}
// I2C等待应答
bit I2C_WaitAck(void)
{
  bit bAck;

  SCL  = 1;
  I2C_Delay(DELAY_TIME);
  bAck = SDA;
  SCL = 0;
  I2C_Delay(DELAY_TIME);
  return bAck;
}
// I2C发送数据
void I2C_SendByte(unsigned char ucData)
{
  unsigned char i;

  for (i=0; i<8; i++)
  {
    SCL  = 0;
    I2C_Delay(DELAY_TIME);
    if (ucData & 0x80)
      SDA  = 1;
    else
      SDA  = 0;
    I2C_Delay(DELAY_TIME);
    SCL = 1;
    ucData <<= 1;
    I2C_Delay(DELAY_TIME);
  }
  SCL  = 0;
}
// I2C接收数据
unsigned char I2C_RecvByte(void)
{
  unsigned char i, ucData;

  for (i=0; i<8; i++)
  {
    SCL = 1;
    I2C_Delay(DELAY_TIME);
    ucData <<= 1;
    if (SDA)
      ucData |= 1;
    SCL = 0;
    I2C_Delay(DELAY_TIME);
  }
  return ucData;
}



// PCF8591 ADC：ucAin-ADC通道（0~3），返回值-ADC值
unsigned char PCF8591_Adc(unsigned char ucAin)
{
  unsigned char ucAdc;

  I2C_Start();
  I2C_SendByte(0x90);         		// 发送器件地址及控制位（写）
  I2C_WaitAck();

  I2C_SendByte(ucAin + 0x40);		  // 发送控制字（ADC通道，允许DAC）
  I2C_WaitAck();

  I2C_Start();
  I2C_SendByte(0x91);         		// 发送器件地址及控制位（读）
  I2C_WaitAck();

  ucAdc = I2C_RecvByte();     		// 接收ADC值
  I2C_SendAck(1);
  I2C_Stop();

  return ucAdc;
}
// PCF8591 DAC: ucDac-DAC值

void PCF8591_Dac(unsigned char ucDac)
{
  I2C_Start();
  I2C_SendByte(0x90);            	// 发送器件地址及控制位（写）
  I2C_WaitAck();

  I2C_SendByte(0x40);            	// 发送控制字（允许DAC）
  I2C_WaitAck();

  I2C_SendByte(ucDac);           	// 发送DAC值
  I2C_WaitAck();
  I2C_Stop();
}


