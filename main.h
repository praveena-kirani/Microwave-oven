
#ifndef MAIN_H
#define MAIN_H

#include <xc.h>

#define _XTAL_FREQ 20000000

#include "clcd.h"
#include "mkp.h"
#include "timers.h"
#include "mo.h"

#define FAN         RC2
#define FAN_DDR     TRISC2

#define BUZZER      RC1
#define BUZZER_DDR  TRISC1

#endif
