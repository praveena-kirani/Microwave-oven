#ifndef MKP_H
#define MKP_H

#include <xc.h>

// rows are RD3 (top) to RD0 (bottom), shared with LCD data
#define COL1 RB0
#define COL2 RB1
#define COL3 RB2

#define STATE 0
#define LEVEL 1

#define ALL_RELEASED 0xFF

void init_matrix_keypad(void);
unsigned char read_matrix_keypad(unsigned char mode);

#endif