#include <REGX52.H>
#include "Delay.h"

sbit City_LED_B = P2^0;
sbit LED_Y = P2^1;
sbit LED_R = P2^2;
sbit City_Button = P3^2;
bit city_mode = 0;           // 市区模式（0: 关闭，1: 开启）
unsigned int counter = 0; // 软件计时器计数变量
unsigned int threshold = 50000; // 闪烁间隔计数（可调整）

void Alarm_control(unsigned int *car_speed,unsigned int pertrol) {
	//城区报警
	if (!City_Button) {
    Delay(20);  // 消抖延时
    if (!City_Button) {           // 确认按键仍然被按下
        city_mode = ~city_mode;   // 切换模式
		while (!City_Button);  // 等待按键释放，避免重复切换
    }
}
    if (city_mode && *car_speed > 70.0) {
        City_LED_B = 0;
    } else {
        City_LED_B = 1;
    }
	//速度报警
    if (*car_speed > 160.0 ) {
        LED_R = 0; 
    } else if (*car_speed > 120.0 && *car_speed < 160.0 && counter <= threshold) {
		LED_R = ~LED_R;
    } else {
        LED_R = 1;
    }
	//汽油报警
	if(pertrol <= 10 && pertrol > 5 && counter <= threshold){
		LED_Y = ~LED_Y;
	} else if(pertrol <= 5){
		LED_Y = 0;
	}
}
