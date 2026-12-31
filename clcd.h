
#ifndef CLCD_H
#define CLCD_H

#define _XTAL_FREQ 20000000

#define LINE1(x) (0x80 + (x))
#define LINE2(x) (0xC0 + (x))
#define LINE3(x) (0x90 + (x))
#define LINE4(x) (0xD0 + (x))

void init_clcd(void);
void clcd_clear(void);
void clcd_putch(char data, unsigned char addr);
void clcd_print(const char *str, unsigned char addr);
void clcd_number(unsigned int num, unsigned char digits,
                 unsigned char addr);

#endif
