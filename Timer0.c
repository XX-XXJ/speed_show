#include <REGX52.H>

void Timer0_Init(void){
	TMOD &= 0xF0;
	TMOD |= 0x01;
	ET0 = 1;
	TR0 = 1;
}
