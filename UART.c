#include <REGX52.H>

unsigned char rx_buffer[4];		// 接收缓冲区，用于存储接收到的数据
unsigned char rx_index = 0;		// 当前接收索引，用于标记缓冲区写入位置
bit rx_complete = 0;			// 接收完成标志，当接收到回车符时置为1

// 串口初始化函数
// 配置波特率为9600，设置定时器1为模式2以生成波特率
void UART_Init(void) {
    SCON = 0x50;    // 配置串口为8位数据，1位停止位，允许接收数据
    TMOD |= 0x20;   // 设置定时器1为模式2（8位自动重载模式）
    TH1 = 0xFD;     // 设置定时器1重载值，以生成9600波特率（11.0592 MHz晶振）
    TL1 = 0xFD;     // 设置定时器1初值
    TR1 = 1;        // 启动定时器1
    ES = 1;         // 使能串口中断
}

// 串口中断服务函数
// 每次接收到一个字节时触发此函数，将字符处理后存入缓冲区
void UART_ISR(void) interrupt 4 {
    if (RI) {  // 检测接收中断标志
        char received = SBUF;  // 读取接收到的数据
        RI = 0;  // 清除接收中断标志，准备接收下一字节

        if (received == '\r') {  // 判断是否为回车符，表示数据输入结束
            rx_buffer[rx_index] = '\0';  // 在缓冲区添加字符串结束符
            rx_complete = 1;            // 设置接收完成标志
        } else if (received >= '0' && received <= '9') {  // 检测是否为数字字符
            if (rx_index < sizeof(rx_buffer) - 1) {       // 防止缓冲区溢出
                rx_buffer[rx_index++] = received;        // 存入缓冲区
            }
        } else {  // 非法字符，清空缓冲区
            rx_index = 0;  // 重置索引
        }
    }
}
