
#ifndef MO_H
#define MO_H

#include <xc.h>

void power_on_screen(void);
void show_menu(void);

void micro_mode(void);
void grill_mode(void);
void convection_mode(void);

void run_mode(unsigned int total);
unsigned char wait_key(void);

#endif
