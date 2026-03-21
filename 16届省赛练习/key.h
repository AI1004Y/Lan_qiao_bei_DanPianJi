#include <STC15F2K60S2.H>
unsigned char key_read();
void seg_tran(unsigned char *seg_char,unsigned char *seg_code);
void seg_disp(unsigned char *seg_code,unsigned char seg_pos);
void led_disp(unsigned char *ucLed);
void relay(bit enable);