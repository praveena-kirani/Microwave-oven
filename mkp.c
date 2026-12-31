#include <xc.h>
#include "clcd.h"      // for _XTAL_FREQ
#include "mkp.h"

static const unsigned char keys[4][3] = {
    {1,   2, 3},
    {4,   5, 6},
    {7,   8, 9},
    {'*', 0, '#'}
};

// RD as rows (output), RB0-RB2 as columns (input)
void init_matrix_keypad(void)
{
    ADCON1 = 0x06;
    TRISD = 0x00;
    TRISB |= 0x07;
    OPTION_REGbits.nRBPU = 0;
}

// pull one row low at a time and check the columns
static unsigned char scan_keypad(void)
{
    unsigned char row;

    for (row = 0; row < 4; row++)
    {
        PORTD = (unsigned char)~(0x08 >> row);
        __delay_us(100);

        if (COL1 == 0) return keys[row][0];
        if (COL2 == 0) return keys[row][1];
        if (COL3 == 0) return keys[row][2];
    }
    return ALL_RELEASED;
}

// STATE: one value per press, LEVEL: value while held
unsigned char read_matrix_keypad(unsigned char mode)
{
    static unsigned char once = 1;
    unsigned char key = scan_keypad();

    // debounce: the key must read the same after 20 ms
    __delay_ms(20);
    if (scan_keypad() != key)
        return ALL_RELEASED;

    if (mode == LEVEL)
        return key;

    if (key == ALL_RELEASED)
    {
        once = 1;
    }
    else if (once)
    {
        once = 0;
        return key;
    }
    return ALL_RELEASED;
}