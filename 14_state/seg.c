#include <STC15F2K60S2.H>


 void P0_Out(unsigned char P0_data,unsigned char YC_address)
 {
	 P2 &= 0x1f;//ÇåÁãËø´æÆ÷
	 
	 P0  = P0_data;//ÊäÈëÊı¾İ
	 P2 |= YC_address<<5;//Ñ¡ÔñËø´æÆ÷
	 P2 &= 0x1f;//¹Ø±ÕËø´æÆ÷
 }
 
 
 void led_ctrol(unsigned char led_data)
 {
	 P0_Out(~led_data,4);
 }
 
 void uln_ctrol(unsigned char uln_data)
 {
	  P0_Out(uln_data,5);
 }
 
 void seg_tran(unsigned char* ucseg_char,unsigned char* ucseg_code)
 {
	 unsigned char i=0,j=0,temp=0;
	 
	 for(i=0,j=0;i<8;i++,j++)
	 {
		 switch(ucseg_char[j])
		 {
			  case '0': temp = 0xc0; break;        	// 1 1 0 0 0 0 0 0
      case '1': temp = 0xf9; break;        	// 1 1 1 1 1 0 0 1
//    case '1': temp = 0xcf; break;        	// 1 1 0 0 1 1 1 1
      case '2': temp = 0xa4; break;        	// 1 0 1 0 0 1 0 0
      case '3': temp = 0xb0; break;        	// 1 0 1 1 0 0 0 0
//    case '3': temp = 0x86; break;        	// 1 0 0 0 0 1 1 0
      case '4': temp = 0x99; break;        	// 1 0 0 1 1 0 0 1
//    case '4': temp = 0x8b; break;        	// 1 0 0 0 1 0 1 1
      case '5': temp = 0x92; break;        	// 1 0 0 1 0 0 1 0
      case '6': temp = 0x82; break;        	// 1 0 0 0 0 0 1 0
//    case '6': temp = 0x90; break;        	// 1 0 0 1 0 0 0 0
      case '7': temp = 0xf8; break;        	// 1 1 1 1 1 0 0 0
      case '8': temp = 0x80; break;        	// 1 0 0 0 0 0 0 0
      case '9': temp = 0x90; break;        	// 1 0 0 1 0 0 0 0
      case 'A': temp = 0x88; break;        	// 1 0 0 0 1 0 0 0
      case 'B': temp = 0x83; break;        	// 1 0 0 0 0 0 1 1
      case 'C': temp = 0xc6; break;        	// 1 1 0 0 0 1 1 0
      case 'D': temp = 0xA1; break;        	// 1 0 1 0 0 0 0 1
      case 'E': temp = 0x86; break;        	// 1 0 0 0 0 1 1 0
      case 'F': temp = 0x8E; break;        	// 1 0 0 0 1 1 1 0
      case 'H': temp = 0x89; break;        	// 1 0 0 0 1 0 0 1
      case 'L': temp = 0xC7; break;        	// 1 1 0 0 0 1 1 1
      case 'N': temp = 0xC8; break;        	// 1 1 0 0 1 0 0 0
      case 'P': temp = 0x8c; break;        	// 1 0 0 0 1 1 0 0
      case 'U': temp = 0xC1; break;        	// 1 1 0 0 0 0 0 1
      case '-': temp = 0xbf; break;        	// 1 0 1 1 1 1 1 1
      default: temp = 0xff;                	// 1 1 1 1 1 1 1 1
        
		 }
		 if(ucseg_char[j+1] == '.')
		 {
			 temp &= 0x7f;
			 j++;
		 }
		 ucseg_code[i] = temp;
	 }
 }
 
 void seg_disp(unsigned char disp_seg_code,unsigned char ucseg_pos)
 {
	 P0_Out(0xff,7);
	 P0_Out(1<<ucseg_pos,6);
	 P0_Out(disp_seg_code,7);
 }
 
 void close_all(void)
 {
	 led_ctrol(0x00);
	 uln_ctrol(0x00);
 }
 
 unsigned char key_read(void)
 {
	 unsigned int key_code = 0;
	 
	 P44 = 0;P42 = 1;P35 = 1;P34 = 1;
	 key_code = P3;
	 P44 = 1;P42 = 0;
	 key_code = (key_code<<4)|(P3&0x0f);
	 P42 = 1;P35 = 0;
	 key_code = (key_code<<4)|(P3&0x0f);
	 P35 = 1;P34 = 0;
	 key_code = (key_code<<4)|(P3&0x0f);
	 
	 switch(~key_code)
	 {
		case 0x8000: return 4;        		// S4
		case 0x4000: return 5;        		// S5
		case 0x2000: return 6;        		// S6
		case 0x1000: return 7;        		// S7
		case 0x0800: return 8;        		// S8
		case 0x0400: return 9;        		// S9
		case 0x0200: return 10;        		// S10
		case 0x0100: return 11;        		// S11
		case 0x0080: return 12;        		// S12
		case 0x0040: return 13;        		// S13
		case 0x0020: return 14;        		// S14
		case 0x0010: return 15;        		// S15
		case 0x0008: return 16;        		// S16
		case 0x0004: return 17;        		// S17
		case 0x0002: return 18;        		// S18
		case 0x0001: return 19;        		// S19
		case 0x0c00: return 20;        		// S8+S9
		default: return 0;
	 }
 }