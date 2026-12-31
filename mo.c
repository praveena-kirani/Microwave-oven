#include "main.h"

// wait for a key press
unsigned char wait_key(void)
{
    unsigned char key;

    while ((key = read_matrix_keypad(STATE)) == ALL_RELEASED);
    return key;
}

// welcome message with loading bar
void power_on_screen(void)
{
    unsigned char i;

    clcd_print("Powering on", LINE2(2));
    clcd_print("Microwave oven", LINE3(1));

    for (i = 0; i < 16; i++)
    {
        clcd_putch(0xFF, LINE1(i));
        clcd_putch(0xFF, LINE4(i));
        __delay_ms(100);
    }
}

// four menu options
void show_menu(void)
{
    clcd_clear();
    clcd_print("1.Micro", LINE1(0));
    clcd_print("2.Grill", LINE2(0));
    clcd_print("3.Convection", LINE3(0));
    clcd_print("4.Start", LINE4(0));
}


// read MM:SS, * clears, # enters

static unsigned int set_time(void)
{
    unsigned int value = 0;
    unsigned char key;

    clcd_clear();
    clcd_print("SET TIME MM:SS", LINE1(1));
    clcd_print("TIME: ", LINE2(1));
    clcd_print("*:CLEAR #:ENTER", LINE4(0));

    while (1)
    {
        clcd_number(value / 100, 2, LINE2(7));
        clcd_putch(':', LINE2(9));
        clcd_number(value % 100, 2, LINE2(10));

        key = wait_key();

        if (key <= 9)
        {
            // shift old digits left, keep only 4
            value = (value % 1000) * 10 + key;
        }
        else if (key == '*')
        {
            value = 0;
        }
        else if (key == '#' && value != 0)
        {
            if ((value % 100) < 60)
            {
                return (value / 100) * 60 + value % 100;
            }
            else
            {
                clcd_print("INVALID SECONDS", LINE3(0));
                __delay_ms(1000);
                clcd_print("               ", LINE3(0));
            }
        }
    }
}


// read 3 digit temperature
static unsigned int set_temp(void)
{
    unsigned int temp = 0;
    unsigned char key;

    clcd_clear();
    clcd_print("SET TEMP (*C)", LINE1(1));
    clcd_print("TEMP = ", LINE2(1));
    clcd_print("*:CLEAR #:ENTER", LINE4(0));

    while (1)
    {
        clcd_number(temp, 3, LINE2(8));
        key = wait_key();

        if (key <= 9)
            temp = (temp % 100) * 10 + key;
        else if (key == '*')
            temp = 0;
        else if (key == '#' && temp != 0)
            return temp;
    }
}

// load and start the countdown
static void start_timer(unsigned int total)
{
    GIE = 0;
    seconds_left = total;
    timer_on = 0;
    GIE = 1;

    reset_timer2_counter();

    GIE = 0;
    timer_on = 1;
    GIE = 1;
}
// read the countdown safely
static unsigned int time_left(void)
{
    unsigned int t;

    GIE = 0;
    t = seconds_left;
    GIE = 1;
    return t;
}

// 60 second pre-heat with fan on
static void pre_heat(void)
{
    unsigned int t;

    clcd_clear();
    clcd_print("Pre-heating", LINE1(3));
    clcd_print("Time left:    s", LINE3(0));

    start_timer(60);
    FAN = 1;

    while ((t = time_left()) != 0)
        clcd_number(t, 3, LINE3(11));

    timer_on = 0;
    FAN = 0;
}

// countdown screen
void run_mode(unsigned int total)
{
    unsigned int t;
    unsigned char key;

    clcd_clear();
    clcd_print("TIME = ", LINE1(0));
    clcd_print("4: START/RESUME", LINE2(0));
    clcd_print("5: PAUSE", LINE3(0));
    clcd_print("6: STOP", LINE4(0));

    start_timer(total);
    FAN = 1;

    while ((t = time_left()) != 0)
    {
        clcd_number(t / 60, 2, LINE1(7));
        clcd_putch(':', LINE1(9));
        clcd_number(t % 60, 2, LINE1(10));

        key = read_matrix_keypad(STATE);

        // 4 = add 30s / resume, 5 = pause, 6 = stop
        if (key == 4)
        {
            if (timer_on)
            {
                GIE = 0;
                seconds_left += 30;
                GIE = 1;
            }
            else
            {
                timer_on = 1;
                FAN = 1;
            }
        }
        else if (key == 5)
        {
            timer_on = 0;
            FAN = 0;
        }
        else if (key == 6)
        {
            timer_on = 0;
            FAN = 0;
            return;
        }
    }

    timer_on = 0;
    FAN = 0;

    clcd_clear();
    // time over: message and buzzer
    clcd_print("ENJOY MEAL", LINE2(3));
    BUZZER = 1;
    __delay_ms(2000);
    BUZZER = 0;
}

// cooking modes
void micro_mode(void)
{
    clcd_clear();
    clcd_print("MICROWAVE MODE", LINE1(1));
    clcd_print("POWER = 900W", LINE2(1));
    __delay_ms(1500);
    run_mode(set_time());
}

void grill_mode(void)
{
    run_mode(set_time());
}

void convection_mode(void)
{
    set_temp();
    pre_heat();
    run_mode(set_time());
}