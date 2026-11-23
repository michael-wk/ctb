#include "drivers/mem.h"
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

    // i2c debug probing:
    while (REG(I2C1_Base_Addr + 0x18U) & (1U << 15U)); // wait for not BUSY

    REG(I2C1_Base_Addr + 0x04U) &= ~(0xFFU << 0U); // SADD reset
    REG(I2C1_Base_Addr + 0x04u) |= (0x27U << 1);
    
    REG(I2C1_Base_Addr + 0x04U) &= ~(0x1U << 10U); // RD_WRN
    REG(I2C1_Base_Addr + 0x04U) &= ~(0xFFU << 16U); //NBYTES
    REG(I2C1_Base_Addr + 0x04U) |= (0x1U << 25U); // AUTO END
    REG(I2C1_Base_Addr + 0x04U) |= (0x1U << 13U); // START

    while (!(REG(I2C1_Base_Addr + 0x18U) & (1U << 4)))
    {

    }

    uint8_t passed = 1;
    passed++;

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
