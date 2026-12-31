
#include <xc.h>
#include "timers.h"

volatile unsigned int seconds_left = 0;
volatile unsigned char timer_on = 0;

static volatile unsigned int ticks = 0;
static unsigned char half_tick = 0;

// Initialize Timer2 for generating periodic interrupts
void init_timer2(void)
{
    T2CON = 0x00;

    PR2 = 249;
    TMR2 = 0;

    T2CONbits.T2CKPS = 0b10;
    T2CONbits.TOUTPS = 0b0011;

    TMR2IF = 0;
    TMR2IE = 1;

    PEIE = 1;
    GIE = 1;

    T2CONbits.TMR2ON = 1;
}

// Reset the timer counter before starting a new countdown
void reset_timer2_counter(void)
{
    GIE = 0;

    ticks = 0;
    half_tick = 0;

    GIE = 1;
}

// Timer2 interrupt service routine for updating the countdown
void __interrupt() isr(void)
{
    if (TMR2IF)
    {
        TMR2IF = 0;

        if (timer_on)
        {
            ticks++;

            // Generate approximately one-second delay using Timer2 interrupts
            if (ticks >= 312 + half_tick)
            {
                ticks = 0;
                half_tick = !half_tick;

                // Decrease remaining time once every second
                if (seconds_left > 0)
                    seconds_left--;
            }
        }
    }
}
