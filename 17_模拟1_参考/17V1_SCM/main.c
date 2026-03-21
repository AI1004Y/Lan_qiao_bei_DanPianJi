#include "STC15F2K60S2.h"
#include "ds1302.h"
#include "sonic.h"
#include <intrins.h>

unsigned char Key_Read(void);
void Timer0Init(void);
void Timer1Init(void);
void PCA_TIME_init(void);

#define RTC_Task_time 999
#define ULTRASONIC_Task_time 99
#define User_TIM1 3000

#define TIME_CCAP1 1000
#define TIME_CCAP2 666

unsigned int TIME_1 = TIME_CCAP1;
unsigned int TIME_2 = TIME_CCAP2;

// 字库
unsigned char code Code[39]={0XC0,0XF9,0XA4,0XB0,0X99,0X92,0X82,0XF8,0X80,0X90,0X88,0X83,0XC6,0XA1,0X86,0X8E,0x40,0x79,0x24,0x30,0X19,0X12,0X02,0X78,0X00,0X10,0X08,0X03,0X46,0X21,0X06,0X3f,0X7F,0XBF,0XFF,0XAB,0XC7,0X8C,0XC1};
//                              0   1    2    3    4    5   6     7     8   9   A     B   C     D   E   F      0.   1.  2.  3.     4.   5.  6.    7.   8.  9.   A.    B.    C. D.   E.     F.   .   -   空   n     L    P    U

unsigned char led;                              // LED显示
unsigned char seg[8]={34,34,34,34,34,34,34,34}; // 数码管显示
unsigned char b_and_r = 0x00;                   // 蜂鸣器和继电器
unsigned char rtc[3] = {23, 59, 50};            // DS1302时间数据
unsigned char display_rtc[3] = {23, 59, 50};    // 显示用的时间数据，避免读取时闪烁

unsigned char key_val, key_down, key_up;        // 按键状态
unsigned char key_old;

unsigned char mode = 0;                         // 0:数据界面 1:时间界面 2:记录界面
unsigned char record_submode = 1;               // 记录子界面 1,2,3
unsigned char one_tag = 255;

unsigned char SEG_Count;                        // 数码管扫描
unsigned char KEY_Task;                         // 按键消抖
unsigned int  RTC_Task;                         // DS1302任务
unsigned char ULTRASONIC_Task;                  // 超声波任务

unsigned int USER_TIM_1;

unsigned char trigger_time[3][3] = {0};         // 最近三次触发时间
unsigned char trigger_count = 0;                // 已记录的触发次数
bit trigger_state = 0;                          // 当前触发状态
bit alarm_state = 0;                            // 报警状态
bit alarm_cleared = 0;                          // 报警清除标志

unsigned int distance = 0;                      // 测量距离

bit rtc_read_flag = 0;                          // DS1302读取完成标志
unsigned long system_uptime = 0;  // 系统运行时间（毫秒）

int main()
{
	
    unsigned char i, j;
	// 初始化启动保护

    // 初始化IO
    P0 = 0xff;
    P2 = P2 & 0x1f | 0x80;
    P2 &= 0x1f;
    
	  P0 = 0x00;
		P2 = P2 & 0x1f | 0xa0;
    P2 &= 0x1f;
	
	display_rtc[0] = rtc[0];
    display_rtc[1] = rtc[1];
    display_rtc[2] = rtc[2];

	
    // 初始化外设
    Set_RTC(rtc);
    InitSonicTimer();  // 初始化超声波定时器
    EA = 1;
    Timer1Init();
    Timer0Init();
    	
		
    while(1)
    {
       if(distance < 30 && !trigger_state && system_uptime > 100)  // 系统启动1秒后才允许记录
        {
            trigger_state = 1;
            
            // 记录触发时间
            if(trigger_count < 3) 
                trigger_count++;
            
            // 数据后移
            if(trigger_count >= 3)
            {
                trigger_time[2][0] = trigger_time[1][0];
                trigger_time[2][1] = trigger_time[1][1];
                trigger_time[2][2] = trigger_time[1][2];
            }
            if(trigger_count >= 2)
            {
                trigger_time[1][0] = trigger_time[0][0];
                trigger_time[1][1] = trigger_time[0][1];
                trigger_time[1][2] = trigger_time[0][2];
            }
            
            // 记录新时间
            trigger_time[0][0] = rtc[0];
            trigger_time[0][1] = rtc[1];
            trigger_time[0][2] = rtc[2];
            
            alarm_state = 1;
            alarm_cleared = 0;
        }
        else if(distance >= 30)
        {
            trigger_state = 0;
            if(!alarm_cleared)
            {
                alarm_state = 0;
            }
        }
        
        // 蜂鸣器控制
        if(alarm_state && !alarm_cleared)
        {
            b_and_r |= 0x40;  // 蜂鸣器响
        }
        else
        {
            b_and_r &= ~0x40; // 蜂鸣器静音
        }
				
				// DS1302读取完成，更新显示数据
        if(rtc_read_flag)
        {
            rtc_read_flag = 0;
            // 将读取到的时间复制到显示缓冲区
            display_rtc[0] = rtc[0];
            display_rtc[1] = rtc[1];
            display_rtc[2] = rtc[2];
        }
        

        // 显示处理
        switch(mode)
        {
            case 0: // 数据界面 - 显示距离
            {
                 if(one_tag != 0)
                 {
                     one_tag = 0;
                     led = 0x01;  
                 }
                 seg[0] = 36;  
                 seg[1] = 34;  
								 seg[2] = 34;  
                 seg[3] = 34;  
                 seg[4] = 34;  
                 seg[5] = distance / 100;        // 百位
                 seg[6] = (distance / 10) % 10;  // 十位
                 seg[7] = distance % 10;         // 个位

            }
            break;
            
            case 1: // 时间界面 - 显示时间
            {
                 if(one_tag != 1)
                 {
                     one_tag = 1;
                     led = 0x02;  // L2点亮
                 }
                 seg[0] = rtc[0] / 10;    // 时的十位
                 seg[1] = rtc[0] % 10;    // 时的个位
                 seg[2] = 33;             // 显示"-"
                 seg[3] = rtc[1] / 10;    // 分的十位
                 seg[4] = rtc[1] % 10;    // 分的个位
                 seg[5] = 33;             // 显示"-"
                 seg[6] = rtc[2] / 10;    // 秒的十位
                 seg[7] = rtc[2] % 10;    // 秒的个位
            }
            break;
            
            case 2: // 记录界面
            {
                if(one_tag != 2)
                {
                    one_tag = 2;
                    led = 0x04;  // L3点亮
                    record_submode = 1;  // 进入记录界面默认显示索引1
                }
                
                seg[0] = 10;  // 显示"A"
                seg[1] = record_submode;  // 显示索引值1,2,3
                
                if(trigger_count >= record_submode)
                {
                    // 显示对应索引的触发时间
                    unsigned char idx = record_submode - 1;
                    seg[2] = trigger_time[idx][0] / 10;    
                    seg[3] = trigger_time[idx][0] % 10;    
                    seg[4] = trigger_time[idx][1] / 10;   
                    seg[5] = trigger_time[idx][1] % 10;    
                    seg[6] = trigger_time[idx][2] / 10;    
                    seg[7] = trigger_time[idx][2] % 10;    
                }
                else
                {
                    // 未记录，显示全空
                    seg[2] = 33;
                    seg[3] = 33;
                    seg[4] = 33;
                    seg[5] = 33;
                    seg[6] = 33;
                    seg[7] = 33;
                }
            }
            break;
        }
        
        // 按键处理
        if(key_down)
        {
            switch(key_down)
            {
                case 4: // S4 - 切换界面
                    if(mode == 0) mode = 1;
                    else if(mode == 1) mode = 2;
                    else if(mode == 2) mode = 0;
                    break;
                    
                case 5: // S5 - 在记录界面切换子界面
                    if(mode == 2)
                    {
                        if(record_submode == 1) record_submode = 2;
                        else if(record_submode == 2) record_submode = 3;
                        else if(record_submode == 3) record_submode = 1;
                    }
                    break;
                    
                case 8: // S8 - 在记录界面清空记录
                    if(mode == 2)
                    {
                        trigger_count = 0;
                        // 清空所有记录
                        for(i = 0; i < 3; i++)
                        {
                            for(j = 0; j < 3; j++)
                            {
                                trigger_time[i][j] = 0;
                            }
                        }
                    }
                    break;
                    
                case 9: // S9 - 消除报警
                    alarm_cleared = 1;
                    alarm_state = 0;
                    break;
            }
            key_down = 0;
        }
        
        // 任务调度
        if(KEY_Task == 10)  // 按键消抖
        {
            KEY_Task = 0;
            key_val = Key_Read();
            key_down = key_val & (key_old ^ key_val);
            key_up = ~key_val & (key_old ^ key_val);
            key_old = key_val;
        }
        
        if(RTC_Task >= RTC_Task_time)  // DS1302读取 - 改为1秒一次
        {
            RTC_Task = 0;
            EA=0;
            Read_RTC(rtc);  
            rtc_read_flag = 1;
            EA = 1;					
        }
        
        if(ULTRASONIC_Task == ULTRASONIC_Task_time)  // 超声波测距
        {
            ULTRASONIC_Task = 0;
            distance = CalDistance();  
        }
    }
}

void CCP_IRQHandler(void) interrupt 7
{
    if(CCF1) // 系统节拍
    {
        CCF1 = 0;
        CCAP1L = TIME_1;
        CCAP1H = TIME_1 >> 8;
        TIME_1 += TIME_CCAP1;
        
        if(KEY_Task < 10) KEY_Task++;
        if(RTC_Task < RTC_Task_time) RTC_Task++;
        if(ULTRASONIC_Task < ULTRASONIC_Task_time) ULTRASONIC_Task++;
        USER_TIM_1++;	

				// 更新系统运行时间（每10ms增加1）
        if(system_uptime < 0xFFFFFFFF)  // 防止溢出
        {
            system_uptime++;
        }		
				
			}
    
    if(CCF2) // 显示
    {
        CCF2 = 0;
        CCAP2L = TIME_2;
        CCAP2H = TIME_2 >> 8;
        TIME_2 += TIME_CCAP2;
        
        // LED显示
        P0 = ~led;
        P2 = P2 & 0x1f | 0x80;
        P2 &= 0x1f;
        
        // 数码管显示
        P0 = 0xff;
        P2 = P2 & 0x1f | 0xE0;
        P2 &= 0x1f;
        P0 = 1 << (SEG_Count % 8);
        P2 = P2 & 0x1f | 0xC0;
        P2 &= 0x1f;
        P0 = Code[seg[SEG_Count % 8]];
        P2 = P2 & 0x1f | 0xE0;
        P2 &= 0x1f;
        SEG_Count++;
				
				P0 = b_and_r;
        P2 = P2 & 0x1f | 0xa0;
        P2 &= 0x1f;
    }
}

unsigned char Key_Read(void)
{
    unsigned char key = 0;
    P33 = 1; P32 = 1;
    P44 = 0; P42 = 1;
    if(!P33) key = 4;
    else if(!P32) key = 5;
    P44 = 1; P42 = 0;
    if(!P33) key = 8;
    else if(!P32) key = 9;
    return key;
}

void Timer0Init(void)
{
    AUXR |= 0x80;
    TMOD &= 0xF0;
    TMOD |= 0x04;
    TL0 = 0;
    TH0 = 0;
    TF0 = 0;
    TR0 = 1;
}

void PCA_TIME_init()
{
    P_SW1 &= 0xCF;
    CCAPM0 = 0x11;
    PPCA = 1;
    CMOD = 0x00;
    CCON = 0x00;
    CH = 0;
    CL = 0;
    CCAP1L = TIME_1;
    CCAP1H = TIME_1 >> 8;
    CCAPM1 = 0x49;
    TIME_1 += TIME_CCAP1;
    CCAP2L = TIME_2;
    CCAP2H = TIME_2 >> 8;
    CCAPM2 = 0x49;
    TIME_2 += TIME_CCAP2;
    CR = 1;
}

void Timer1Init(void)
{
    AUXR &= 0xBF;
    TMOD &= 0x0F;
    TL1 = 0x00;
    TH1 = 0x00;
    TF1 = 0;
    TR1 = 0;
    
    PCA_TIME_init();
}