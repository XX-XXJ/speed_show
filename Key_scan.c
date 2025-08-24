#include <REGX52.H>
#include "Delay.h"

sbit KEY_INC = P3^0;	//油门引脚
sbit KEY_DEC = P3^1;	//刹车引脚

void Key_Scan(unsigned int *car_speed) {
    static unsigned char inc_counter = 0;
    static unsigned char dec_counter = 0;
    const unsigned char hold_threshold = 10;  // 长按阈值
    const unsigned char fast_interval = 2;    // 快速调整间隔

    if (KEY_INC == 0) {  // 检测增加键
        Delay(20);  // 消抖
        if (KEY_INC == 0) {
            inc_counter++;
            if (inc_counter == 1 || (inc_counter > hold_threshold && inc_counter % fast_interval == 0)) {
                if (*car_speed < 200) (*car_speed)++;  // 增加车速
            }
        }
    } else {
        inc_counter = 0;
    }

    if (KEY_DEC == 0) {  // 检测减少键
        Delay(20);  // 消抖
        if (KEY_DEC == 0) {
            dec_counter++;
            if (dec_counter == 1 || (dec_counter > hold_threshold && dec_counter % fast_interval == 0)) {
                if (*car_speed > 1) (*car_speed)--;  // 减少车速
            }
        }
    } else {
        dec_counter = 0;
    }
}

