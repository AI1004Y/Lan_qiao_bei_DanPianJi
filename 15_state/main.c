#include <STC15F2K60S2.H>
#include <stdio.h>
#include <i2c.h>
#include <key.h>
#include <seg.h>
#include <uart.h>
#include <math.h>
sbit TX     = P1^0;
sbit RX     = P1^1;
char extra = 0; // 用于 sscanf 的额外变量，避免格式错误时 sscanf 返回值不为 2 导致程序崩溃
unsigned char ucUart_Dly;  	  // 串行口接收字符延时
unsigned char pucUart_Buf[10];	// 串行口缓存
unsigned char ucUart_Num; 	    // 串行口接收字符计数
unsigned int  uims;         	// 毫秒值
unsigned char  seg_slow =0;     	// 显示刷新延时
unsigned char ucKey_Dly =0;     	// 按键刷新延时
unsigned int  uiFreq = 0;        	// 频率值
unsigned char ucLed_Dly = 0;     	// LED延时
unsigned char ucData_Dly = 0;     	// 数据采集计时
idata unsigned char Seg_Code[8] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};  // 显示代码
idata unsigned char seg_char[12]= {' '};
unsigned char ucSeg_Pos;     	// 显示位置
unsigned char seg_state=0 ;//数码管状态
unsigned char device_state=0;
int device_x=0;
int device_y=0;
int defination_x=0;
int defination_y=0;
int start_x=0;
int start_y=0;
float speed = 0;
unsigned char distant = 0;
float canshu_R = 1.0;
int canshu_B = 0;
bit arrive_flag = 0;
bit choose_canshu_B = 0;//默认参数R
bit recive_defination_flag = 0;
bit uart_rec_err_flag = 0;
bit sun_flag = 0;
unsigned int uiDist; // 总距离*50
unsigned int uiDcur; // 当前距离*50
int siDistX, siDistY; // 距离差
unsigned char Dist_Meas(void);
void T1_Init(void);
void T0_Init(void);
void seg_proc(void);
void key_proc(void);
void data_proc(void);
void Uart_RecvString(void);
void uart_proc(void);
void led_proc(void);
void T1_Proc(void) interrupt 3
{
  if (++uims == 1000)              	// 1s时间到
  {
    uiFreq = (TH0 << 8) + TL0;
    TL0 = 0;
    TH0 = 0;
    uims = 0;
  }
  seg_slow++;
  ucUart_Dly++;
  ucKey_Dly++;
  ucLed_Dly++;
  ucData_Dly++;
//用中断方式实现数码管循环显示
  
   

    Seg_Disp(Seg_Code[ucSeg_Pos], ucSeg_Pos);
    ucSeg_Pos = ++ucSeg_Pos & 7;    	// 数码管循环显示
  
}

void main()
{
	Close_Peripheral();
	T0_Init();
	T1_Init();
	Uart_Init();
	while(1)
	{
    key_proc();
    uart_proc();
		seg_proc();
    data_proc();
    led_proc();
	}
}


void T1_Init(void)                  	// 1毫秒@12.000MHz
{
  AUXR &= 0xBF;                     	// 定时器时钟12T模式
  TMOD &= 0x0F;                     	// 设置定时器模式
  TL1 = 0x18;                       	// 设置定时初值（24）
  TH1 = 0xFC;                       	// 设置定时初值（252）
  TF1 = 0;                          	// 清除TF1标志
  TR1 = 1;                           	// 定时器1开始计时
  ET1 = 1;                           	// 允许T1中断
  EA  = 1;                           	// 允许系统中断
}



unsigned char key_old = 0;
void key_proc(void)
{
  unsigned char key_down = 0;

 if(ucKey_Dly < 10)
  return;
  ucKey_Dly = 0;

  

  key_down = Key_Read();

  if(key_down != key_old)
  {
    key_old = key_down;
  }
  else
  {
    key_down = 0;
  }
  
  switch (key_down)
  {
    case 4: switch (device_state)
            {
              case 0: if(recive_defination_flag)device_state = 1; break;//空闲收到目标转入运动
               
              case 1: device_state = 2; break;//运动转入等待
                
              case 2: if(distant > 30)device_state = 1; break;//障碍物清除转入运动
              default:
                break;
            }
            break;

    case 5: if(device_state == 0)
            {
              device_x = 0;
              device_y = 0;
              start_x = 0;
              start_y = 0;
             
            }
            break;
    case 8: seg_state += 16; if(seg_state > 0x20)seg_state = 0; choose_canshu_B = 0;break;
            
    case 9: choose_canshu_B = ~choose_canshu_B;break;

    case 12: if(seg_state == 0x20)
              {
                if(choose_canshu_B == 0)
                {
                   if(canshu_R < 2.0)
                      canshu_R += 0.1;
                  
                } 
                else
                {
                  if(canshu_B < 90)
                     canshu_B += 5;
                }
               
              }break;

    case 13: if(seg_state == 0x20)
              {
                if(choose_canshu_B == 0)
                {
                   if(canshu_R > 1.0)
                      canshu_R -= 0.1;
                  
                } 
                else
                {
                  if(canshu_B > -90)
                     canshu_B -= 5;
                }
               
              }break;
              
    default:
      break;
  }

}
void seg_proc(void)
{
  if(seg_slow < 200)
    return;
  seg_slow = 0;

  switch (seg_state)
  {
  case 0x00: if(device_state == 0)
                sprintf(seg_char,"L%3u-%3u",device_x,device_y);
             else
                sprintf(seg_char,"L%3u-%3u",defination_x,defination_y); 
                break;
  case 0x10: if(device_state == 1)//move
                 sprintf(seg_char,"E1 %6.1f",speed);
             else if (device_state == 0)//idel
                 sprintf(seg_char,"E2 -----");
             else if (device_state == 2)//wait
                 sprintf(seg_char,"E3 %5u",(unsigned int)distant);
             break;
  case 0x20: sprintf(seg_char,"P %3.1f %3d",canshu_R,canshu_B);
             break;
  
  default:
    break;
  }
  Seg_Tran(seg_char,Seg_Code);
}
bit relay_on = 0;
void data_proc(void)
{ unsigned int elapsed_ms = ucData_Dly; 
  if(ucData_Dly < 200)
    return;
   // 捕获真实经过的毫秒数
    ucData_Dly = 0;
    //printf("Freq: %u, Speed: %.2f, Distant: %u\r\n", uiFreq, speed, distant);
    distant = Dist_Meas();
    if((distant < 30)&&(device_state == 1))
    {
      device_state = 2;
    }
    if(PCF8591_Adc(1) > 61) // 0.24*255
    {
      sun_flag = 1;
    }
    else
    {
      sun_flag = 0;
    }
    speed = 3.14f * canshu_R * (float)uiFreq / 100.0f + (float)canshu_B;

    if((device_state == 1)&&(!arrive_flag))
    {
      if(uiDcur == 0){ // 初始化总距离（放大50倍以与 uiDcur 单位一致）
        siDistX = defination_x - device_x;
        siDistY = defination_y - device_y;
        uiDist = (unsigned int)(sqrt((double)siDistX * siDistX + (double)siDistY * siDistY) * 50.0); // 总距离*50，直接放大50倍（不四舍五入）
        uiDcur = 0;
        start_x = device_x;
        start_y = device_y;
      }
      // 更新当前距离，uiDcur 的单位为 距离*50
      // 使用真实经过时间计算：deltaUnits = speed(cm/s) * elapsed_ms/1000(s) * 50
      uiDcur += (unsigned int)(speed * ((float)elapsed_ms / 1000.0f) * 50.0f*0.98);
      if(uiDcur < uiDist){
        //printf("Freq: %u, Speed: %.2f, Distant: %u\r\n", uiFreq, speed, distant);
        // 使用长整型先乘后除，避免整型除法导致的精度丢失
        // 取消中间的四舍五入，直接截断计算位置
        device_x = start_x + (int)(((long)siDistX * (long)uiDcur) / (long)uiDist);
        device_y = start_y + (int)(((long)siDistY * (long)uiDcur) / (long)uiDist);
        //printf("Moving: (%d, %d) uiDist: %u, uiDcur: %u\r\n", device_x, device_y, uiDist, uiDcur);
      } else {
        device_x = defination_x;
        device_y = defination_y;
        uiDcur = 0 ; // 重置当前距离，为下一次运动做准备
        arrive_flag = 1;
        device_state = 0;
        defination_x = 0;
        defination_y = 0;
        recive_defination_flag = 0;
      // printf("Arrived\r\n");
      }
    }

    if(device_state == 1)
    {
      if(relay_on == 0)
      {
        Uln_Ctrl(0x10); // 继电器打开
        relay_on = 1;
      }
    }
    else
    {
      if(relay_on == 1)
      {
       Uln_Ctrl(0x00); // 继电器关闭
        relay_on = 0;
      }
    }
}
unsigned char three_s_time = 0;
unsigned char led =0;  
void led_proc(void)
{
  if( ucLed_Dly  < 100)
    return;
  ucLed_Dly = 0;
  switch (device_state)
  {
    case 0: led = 0x00; break;
    case 1: led = 0x01; break;
    case 2: led ^= 0x01; break; 
    default:
      break;
  }
  if((sun_flag == 0)&&(device_state == 1))
    //
    led |= 0x02; 
  else
    led &= (~0x02); 

  if(arrive_flag)
  {
    led |= 0x04;
    three_s_time++;
    if(three_s_time > 30)
    {
      arrive_flag = 0;
      three_s_time = 0;
      led &= (~0x04);
    }
  }
  
  Led_Disp(led);
}
unsigned char Dist_Meas(void)
{
  unsigned char ucNum = 10;

  // TX引脚发送40KHz方波信号驱动超声波发送探头
  TX = 0;
  CL = 0xf4;                          	// 设置PCA低8位定时值
  CH = 0xff;                          	// 设置PCA高8位定时值
  CR = 1;                             	// 启动PCA
  while (ucNum--)
  {
    while (!CF);                      	// 等待PCA定时时间到
    TX ^= 1;                           	// 翻转TX
    CL = 0xf4;                        	// 重置PCA低8位定时值
    CH = 0xff;                        	// 重置PCA高8位定时值
    CF = 0;
  }
  CR = 0;                             	// 关闭PCA
  // 接收计时
  CL = 0;                              	// 设置PCA低8位定时值
  CH = 0;                             	// 设置PCA高8位定时值
  CR = 1;
  while(RX && !CF);                 	// 等待下降沿
  CR = 0;
  return ((CH<<8)+CL)*0.017;        	// 计算距离：340*100/1000000/2
}

void T0_Init(void) 
{
  TMOD |= 5;                          	// 设置T0为16位计数方式
  TR0 = 1;                            	// 启动T0
}

// 修改后的 Uart_RecvString 函数
void Uart_RecvString(void)
{
  unsigned char ch ;
    // 如果已经接收到一条完整命令（最高位为1），则不再接收新字符
    // 防止已完成命令被后续字符覆盖或重复处理
    if (ucUart_Num & 0x80)
        return;

    if (RI)
    {
        ch = SBUF;
        RI = 0;

        // 缓冲区溢出保护：只存储到 UART_BUF_SIZE-1，预留一个位置给结束符
        // 这里假设定义了 UART_BUF_SIZE，例如 #define UART_BUF_SIZE 32
        if ((ucUart_Num & 0x7F) < 9)
        {
            pucUart_Buf[ucUart_Num & 0x7F] = ch;
            ucUart_Num = (ucUart_Num & 0x80) | ((ucUart_Num & 0x7F) + 1);
        }
        // 如果缓冲区满，则丢弃该字符（可根据需要添加错误指示）

        ucUart_Dly = 0;  // 每次收到字符都重置超时计数器
    }

    // 只有接收到至少一个字符后才进行命令类型判断
    if ((ucUart_Num & 0x7F) == 0)
        return;

    // 根据第一个字符判断命令类型
    if ((pucUart_Buf[0] == '#') || (pucUart_Buf[0] == '?'))
    {
        // 单字符命令：立即认为接收完成
        // 注意：如果后面还有多余字符，由于开头已完成标志检查，它们将被丢弃
        pucUart_Buf[ucUart_Num & 0x7F] = '\0';   // 添加字符串结束符
        ucUart_Num |= 0x80;                       // 设置接收完成标志
        return;
    }
    else if (pucUart_Buf[0] == '(')
    {
        // 坐标命令：依赖超时判断结束
        if ((ucUart_Dly > 200) && ((ucUart_Num & 0x7F) != 0))
        {
            // 检查最后一个字符是否为 ')'，作为简单格式验证
            if (pucUart_Buf[(ucUart_Num & 0x7F) - 1] != ')')
            {
                uart_rec_err_flag = 1;     // 格式错误
                ucUart_Num = 0;             // 彻底清空接收状态（包括完成标志）
                return;                      // 直接返回，不再设置完成标志
            }
            // 格式基本正确（只检查了括号），添加结束符并设置完成标志
            pucUart_Buf[ucUart_Num & 0x7F] = '\0';
            ucUart_Num |= 0x80;
        }
    }
    else
    {
      if ((ucUart_Dly > 200) && ((ucUart_Num & 0x7F) != 0))
        {
            // 检查最后一个字符是否为 ')'，作为简单格式验证
            if (pucUart_Buf[(ucUart_Num & 0x7F) - 1] != ')')
            {
                uart_rec_err_flag = 1;     // 格式错误
                ucUart_Num = 0;             // 彻底清空接收状态（包括完成标志）
                return;                      // 直接返回，不再设置完成标志
            }
            // 格式基本正确（只检查了括号），添加结束符并设置完成标志
            pucUart_Buf[ucUart_Num & 0x7F] = '\0';
            ucUart_Num |= 0x80;
        }
       
    }
}


// 修改后的 uart_proc 处理函数
void uart_proc(void)
{
    Uart_RecvString();

    if (uart_rec_err_flag)
    {
        uart_rec_err_flag = 0;
        ucUart_Num = 0;          // 确保状态清零（其实前面已清，这里可省略）
        printf("Error");      // 输出错误信息，建议加换行
    }
    else if (ucUart_Num & 0x80)   // 正确判断完成标志：使用位运算
    {
        // 安全打印：使用 %s 避免缓冲区中的特殊字符被解释
        //printf("%s\r\n", pucUart_Buf);
        ucUart_Num = 0;           // 清除完成标志和计数器，准备接收下一条
        if(pucUart_Buf[0] == '?')
        {
            switch (device_state)
            {
                case 0: printf("Idle"); break;
                case 1: printf("Busy"); break;
                case 2: printf("Wait"); break;
                default: break;
            }
        }
        else if(pucUart_Buf[0] == '#')
        {
            printf("(%u,%u)",device_x,device_y);
        }
        else if(pucUart_Buf[0] == '(')
        {
            // 这里可以添加对坐标命令的解析和处理逻辑
            // 例如：解析坐标并更新 defination_x 和 defination_y
            // 注意：解析时要确保格式正确，避免程序崩溃
            if(device_state == 1)
            {
                printf("Busy"); // 已经有目标坐标，不能再接收新的坐标
                return;
            }
           if(sscanf(pucUart_Buf, "(%u,%u)", &defination_x, &defination_y) == 2)
            {
                recive_defination_flag = 1; // 成功接收并解析坐标
                printf("Got it"); // 可以根据需要输出确认信息
            }
            else
            {
               printf("Error"); // 格式错误
            }
           
        }
    }
}