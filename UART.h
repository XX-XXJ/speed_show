#ifndef __UART_H__
#define __UART_H__

// 全局变量声明
extern unsigned char rx_buffer[4];  // 接收缓冲区，用于存储串口接收的数据
extern unsigned char rx_index;		// 当前接收数据的索引
extern bit rx_complete;				// 接收完成标志，1表示完成一组数据接收

void UART_Init();
void UART_ISR();

#endif
