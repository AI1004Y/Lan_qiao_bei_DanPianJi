#include <ultrasound.h>
#include <intrins.h>

sbit TX = P1^0;
sbit RX = P1^1;





unsigned char Wave_Data()
{
	unsigned char ucNum = 10;

  // TX引脚发送40KHz方波信号驱动超声波发送探头
  TX = 0;
  CL = 0xf4;                          // 设置PCA低8位定时值
  CH = 0xff;                          // 设置PCA高8位定时值
  CR = 1;                             // 启动PCA
  while (ucNum--)
  {
    while (!CF);                      // 等待PCA定时时间到
    TX ^= 1;                          // 翻转TX
    CL = 0xf4;                        // 重置PCA低8位定时值
    CH = 0xff;                        // 重置PCA高8位定时值
    CF = 0;
  }
  CR = 0;                             // 关闭PCA
  // 接收计时
  CL = 0;                             // 设置PCA低8位定时值
  CH = 0;                             // 设置PCA高8位定时值
  CR = 1;
  while(RX && !CF);                 	// 等待下降沿
  CR = 0;
  return ((CH<<8)+CL)*0.017;        	// 计算距离：340*100/1000000/2
}