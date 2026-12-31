
#include <xc.h>
#include "clcd.h"

// Send a command or data byte to the CLCD
static void clcd_write(unsigned char byte, unsigned char rs)
{
    RE2 = rs;        // 0 = command, 1 = data
    PORTD = byte;
    RE1 = 1;         // Enable pulse
    __delay_us(100);
    RE1 = 0;
    __delay_ms(2);
}

// Initialize the CLCD and configure its pins
void init_clcd(void)
{
    ADCON1 = 0x06;   // All pins digital
    TRISD = 0x00;
    TRISE1 = 0;
    TRISE2 = 0;
    RE1 = 0;

    __delay_ms(30);
    clcd_write(0x38, 0);   // 8-bit mode
    clcd_write(0x0C, 0);   // Display ON, cursor OFF
    clcd_clear();
}

// Clear the CLCD display
void clcd_clear(void)
{
    clcd_write(0x01, 0);
}

// Display a single character at the given address
void clcd_putch(char data, unsigned char addr)
{
    clcd_write(addr, 0);
    clcd_write((unsigned char)data, 1);
}

// Display a string at the given address
void clcd_print(const char *str, unsigned char addr)
{
    clcd_write(addr, 0);

    while (*str)
        clcd_write((unsigned char)*str++, 1);
}

// Display a number with leading zeros
void clcd_number(unsigned int num, unsigned char digits, unsigned char addr)
{
    while (digits--)
    {
        clcd_putch((char)('0' + num % 10), (unsigned char)(addr + digits));
        num /= 10;
    }
}
