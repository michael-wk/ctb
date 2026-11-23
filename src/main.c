#include "drivers/clock.h"
#include "drivers/interrupt.h"

#include "lib/board.h"
#include "lib/screen.h"

/*
*/ 

int main()
{
    // Enabling RCC clock & peripherals clock.
    clock_init();
    clock_peripherals_enable();

    // Enable interrupts.
    interrupt_peripherals_enable();

    // Initializing game board.
    game_board_init();
    game_screen_init();

    for(;;)
    {
    }
}

    //gpio_debug_matrix_init();
    //gpio_debug_matrix_toggle();
    //timer_debug_init();
    // enable GPIO debug pins
    //gpio_debug_init();
    //gpio_debug_toggle_pin();
    //gpio_debug_toggle_pin();
