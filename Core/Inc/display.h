
#ifndef DISPLAY_H_
#define DISPLAY_H_

#include <stdint.h>


void glcd_select_page0(void);
void glcd_select_page1(void);
void glcd_cmd_Write(char cmd);
void glcd_data_write(char dat);
void lcd_init(void);
void Glcd_DisplayChar(char *ptr_array);
void GLCD_SetCursor(uint8_t chip, uint8_t pagenumber, uint8_t lineno);
void lcd_string(char *ptr,char row,unsigned char coloum ,char invert);
void Glcd_DisplayChar(char *ptr_array);
void    delay(int cnt);
void    clear(void);
void    print_1(void); void   print_2(void);
void    print_3(void);
void    print_4(void);
void    print_5(void);
void    print_6(void);
void    print_7(void);
void    print_8(void);
void    print_9(void);
void    print_10(void);
void    print_11(void);
void    print_12(void);
void    Glcd_DisplayChar_icon(char *ptr_array);
void    Glcd_DisplayChar_animations(char *ptr_array);
#endif /* INC_DISPLAY_H_ */
