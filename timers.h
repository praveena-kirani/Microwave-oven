
#ifndef TIMERS_H
#define TIMERS_H

extern volatile unsigned int seconds_left;
extern volatile unsigned char timer_on;

void init_timer2(void);
void reset_timer2_counter(void);

#endif
