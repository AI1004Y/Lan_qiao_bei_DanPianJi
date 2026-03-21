#ifndef __SEG_H__
#define __SEG_H__

void close_all(void);
void seg_disp(unsigned char disp_seg_code,unsigned char ucseg_pos);
void seg_tran(unsigned char* ucseg_char,unsigned char* ucseg_code);
void led_ctrol(unsigned char led_data);
void uln_ctrol(unsigned char uln_data);
unsigned char key_read(void);


#endif