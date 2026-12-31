/*
 * Project 2 - Microwave Oven:
 * Name         : V V Praveena Kirani
 * Date         : 06/12/26
 * Description  : To design and implement a Microwave Oven system
 *                using PIC16F877A microcontroller with matrix keypad
 *                and CLCD to select cooking modes, set cooking time
 *                and temperature, control preheating and fan operation,
 *                and provide countdown and buzzer notification
 *                when the cooking process is completed.
 */
#include "main.h"

#pragma config WDTE = OFF

// set up pins, LCD, keypad and timer
static void init_config(void)
{
    FAN_DDR = 0;
    BUZZER_DDR = 0;
    FAN = 0;
    BUZZER = 0;

    init_clcd();
    init_matrix_keypad();
    init_timer2();
}

// show the menu and run the chosen mode
void main(void)
{
    init_config();
    power_on_screen();

    while (1)
    {
        show_menu();

        switch (wait_key())
        {
            case 1:   micro_mode();      break;
            case 2:   grill_mode();      break;
            case 3:   convection_mode(); break;
            case 4:   run_mode(30);      break;
        }
    }
}