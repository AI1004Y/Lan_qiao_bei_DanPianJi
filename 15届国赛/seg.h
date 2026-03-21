#ifndef __SEG_H__
#define __SEG_H__

void seg_display(unsigned char seg_code,unsigned char seg_pos);
void seg_tran(unsigned char *seg_char,unsigned char *seg_code);
void system_init(void);
void uln_ctrol(unsigned char uculn);
void led_ctrol(unsigned char ucled);

#endif