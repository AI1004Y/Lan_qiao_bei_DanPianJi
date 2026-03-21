#include <STC15F2K60S2.H>
void led_ctrol(unsigned char ucled);
void beep_ctrol(unsigned char ucbeep);
void close_all(void);
void seg_disp(unsigned char ucseg_code,unsigned char ucseg_pos);
void seg_tran(unsigned char* ucseg_char,unsigned char* tran_seg_code);
unsigned char key_read(void);
unsigned char Dist_Meas(void);