#include <REGX52.H>
#include <stdlib.h>
#include "Delay.h"
#include "UART.h"
#include "Timer0.h"
#include "Key_scan.h"
#include "LCD1602.h"
#include "Alarm_control.h"
#include "XPT2046.h"

sbit PULSE_OUT = P1^0;  // 输出脉冲信号的引脚

/*初始化速度设置为50，定时器通过设置 reload，
控制脉冲输出的频率，与车速对应关系实现模拟车速信号*/
unsigned int ADValue;
unsigned int car_speed=50;			//初速车速
volatile unsigned int speed;		//串口中的初始化速度
unsigned int pertrol;					//油量

void Set_Timer0(unsigned int speed) {
	unsigned int reload;
    reload = 65536-(18000/speed);
    TH0 = (reload >> 8)&0xFF;    // 高8位
    TL0 = reload & 0xFF;  // 低8位
}

// 定时器0中断服务函数，用于生成脉冲
void Timer0_ISR() interrupt 1 {
    static bit toggle = 0;
	Set_Timer0(speed);
    PULSE_OUT = toggle;  // 输出脉冲
    toggle = ~toggle;    // 翻转状态
}

void main()
{
	EA=1;
	Timer0_Init();
	UART_Init();		//串口初始化
	LCD_Init();
	while(1)
	{
		Key_scan(&car_speed);		//按键控制车速
		if (rx_complete) {		//串口车速
            unsigned int temp_speed = atoi(rx_buffer);
            if (temp_speed >= 1 && temp_speed <= 200) {
                car_speed = temp_speed;
            }
            rx_complete = 0;
            rx_index = 0;
        }
		speed = car_speed;		//将车速送入中断中
		ADValue=XPT2046_ReadAD(XPT2046_XP);		//读取AIN0，可调电阻
		pertrol = (ADValue/255) * 100;		// 将 AD 转换结果进行百分化
		Alarm_control(&car_speed,pertrol);		//警报系统
		LCD_ShowString(1,1,"CAR SPEED:");
		LCD_ShowNum(1,12,car_speed,3);
		LCD_ShowString(2,1,"PRTROL:");
        LCD_ShowNum(2, 12, pertrol);			 // 在屏幕显示百分比
		LCD_ShowChar(2,15,'%');
	}
}
