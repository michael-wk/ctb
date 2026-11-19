#include "drivers/clock.h"
#include "drivers/interrupt.h"
#include "drivers/gpio.h"
#include "drivers/timer.h"

#include "lib/board.h"

/*
*/ 

int main()
{
    // enable clock
    clock_init();
    clock_peripherals_enable();

    // enable interrupts
    interrupt_peripherals_enable();

    // board init
    game_board_init();

    led_init();
    timer_led_init();
    //game_board_step();
    for(;;)
    {
        //game_board_step();
    }
}

    //gpio_debug_matrix_init();
    //gpio_debug_matrix_toggle();
    //timer_debug_init();
    // enable GPIO debug pins
    //gpio_debug_init();
    //gpio_debug_toggle_pin();
    //gpio_debug_toggle_pin();
