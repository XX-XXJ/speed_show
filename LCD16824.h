#ifndef _LCD12864_H_
#define _LCD12864_H_

// 初始化 LCD12864
void LCD12864_Init(void);

// 清屏函数
void LCD12864_Clear(void);

unsigned char Lcd12864_Write16CnCHAR(unsigned char x, unsigned char y, unsigned char *cn);

#endif
