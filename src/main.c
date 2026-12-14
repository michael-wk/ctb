#include "drivers/mem.h"
#include "drivers/clock.h"
#include "drivers/interrupt.h"
#include "drivers/systick.h"
#include "drivers/lcd.h"
#include "drivers/timer.h"

#include "lib/board.h"
#include "lib/screen.h"
#include "lib/input.h"
#include "lib/menu.h"

/*
*/ 

int main()
{

    
    menu_init();
    // Enabling RCC clock & peripherals clock.
    clock_init();
    systick_init();
    clock_peripherals_enable();

    // Enable interrupts.
    interrupt_peripherals_enable();


    
    // Initializing game modules.
    board_init();
    screen_init();
    input_init();

    menu_update_menu(1);
    //char* buf = "penina";
    //screen_write(buf, 6, 3);
    //
    


    timer_game_init();
    for(;;)
    {
        //input_poll();
    }
}

    //lcd_init();
    ////screen_init();

    //lcd_byte('H', 1U);
    //lcd_byte('A', 1U);
    //lcd_byte('P', 1U);
    //lcd_byte('P', 1U);
    //lcd_byte('Y', 1U);
    //lcd_byte(' ', 1U);
    //lcd_byte('B', 1U);
    //lcd_byte('I', 1U);
    //lcd_byte('R', 1U);
    //lcd_byte('T', 1U);
    //lcd_byte('H', 1U);
    //lcd_byte('D', 1U);
    //lcd_byte('A', 1U);
    //lcd_byte('Y', 1U);

    //lcd_set_cursor(2,0);

    //lcd_byte('G', 1U);
    //lcd_byte('E', 1U);
    //lcd_byte('O', 1U);
    //lcd_byte('R', 1U);
    //lcd_byte('G', 1U);
    //lcd_byte('I', 1U);
    //lcd_byte('A', 1U);
    //// testing I2C lcd
    //while ((REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_BUSY ));
    //
    //REG(I2C1_Base_Addr + I2C_CR2) |= I2C_CR2_SADD(0x27U);

    //REG(I2C1_Base_Addr + I2C_CR2) &= ~(I2C_CR2_RD_WRN);
    //REG(I2C1_Base_Addr + I2C_CR2) |= I2C_CR2_NBYTES(0x1U);
    //REG(I2C1_Base_Addr + I2C_CR2) |= I2C_CR2_AUTOEND;
    //
    //REG(I2C1_Base_Addr + I2C_CR2) |= I2C_CR2_START;

    //while (!(REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_TXIS ) &&
    //        !(REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_NACKF));

    //if (REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_TXIS)
    //{
    //    // SENDING 0x4B
    //    // HIGH NIBBLE:
    //    // writing TXDR                         7,6,5,4,BL,E,RW,RS
    //    REG(I2C1_Base_Addr + I2C_TXDR) = (0x4U << 4) | LCD_RS | LCD_E | LCD_BL;  //0b1101U;
    //    while (!(REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_STOPF));

    //    if (REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_NACKF)
    //    {
    //        // failed
    //        REG(I2C1_Base_Addr + I2C_ICR) = I2C_ICR_STOPCF | I2C_ICR_NACKCF;
    //    }
    //    else 
    //    {
    //        REG(I2C1_Base_Addr + I2C_ICR) = I2C_ICR_STOPCF | I2C_ICR_NACKCF;
    //        // successful transfer
    //    }

    //    // LATCH:
    //    REG(I2C1_Base_Addr + I2C_TXDR) = (0x4U << 4) | LCD_RS | LCD_BL;  //0b1101U;
    //    while (!(REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_STOPF));

    //    if (REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_NACKF)
    //    {
    //        // failed
    //        REG(I2C1_Base_Addr + I2C_ICR) = I2C_ICR_STOPCF | I2C_ICR_NACKCF;
    //    }
    //    else 
    //    {
    //        REG(I2C1_Base_Addr + I2C_ICR) = I2C_ICR_STOPCF | I2C_ICR_NACKCF;
    //        // successful transfer
    //    }

    //    // LOW NIBBLE
    //    REG(I2C1_Base_Addr + I2C_TXDR) = (0xBU << 4) | LCD_RS | LCD_E | LCD_BL;  //0b1101U;
    //    while (!(REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_STOPF));

    //    if (REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_NACKF)
    //    {
    //        // failed
    //        REG(I2C1_Base_Addr + I2C_ICR) = I2C_ICR_STOPCF | I2C_ICR_NACKCF;
    //    }
    //    else 
    //    {
    //        REG(I2C1_Base_Addr + I2C_ICR) = I2C_ICR_STOPCF | I2C_ICR_NACKCF;
    //        // successful transfer
    //    }


    //    REG(I2C1_Base_Addr + I2C_TXDR) = (0xBU << 4) | LCD_RS | LCD_BL;  //0b1101U;
    //    while (!(REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_STOPF));

    //    if (REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_NACKF)
    //    {
    //        // failed
    //        REG(I2C1_Base_Addr + I2C_ICR) = I2C_ICR_STOPCF | I2C_ICR_NACKCF;
    //    }
    //    else 
    //    {
    //        REG(I2C1_Base_Addr + I2C_ICR) = I2C_ICR_STOPCF | I2C_ICR_NACKCF;
    //        // successful transfer
    //    }
    //}
    // i2c debug probing:
    //volatile uint8_t found = 0;

    //for (uint8_t addr = 0x08; addr <= 0x77; addr++)
    //{
    //    while (REG(I2C1_Base_Addr + 0x18U) & (1U << 15U)); // wait for not BUSY
    //
    //    // address-only write: NBYTES = 0, AUTOEND, START
    //    REG(I2C1_Base_Addr + 0x04U) = (addr << 1) | (1U << 25U) | (1U << 13U);
    //
    //    while (!(REG(I2C1_Base_Addr + 0x18U) & (1U << 5U))); // wait for STOPF
    //
    //    if (!(REG(I2C1_Base_Addr + 0x18U) & (1U << 4U))) // no NACKF = ACK
    //    {
    //        found = addr;
    //    }
    //
    //    REG(I2C1_Base_Addr + 0x1CU) = (1U << 5U) | (1U << 4U); // clear STOPF, NACKF
    //}

    //while (REG(I2C1_Base_Addr + 0x18U) & (1U << 15U)); // wait for not BUSY

    //REG(I2C1_Base_Addr + 0x04U) &= ~(0xFFU << 0U); // SADD reset
    //REG(I2C1_Base_Addr + 0x04u) |= (0x27U << 1);
    //
    //REG(I2C1_Base_Addr + 0x04U) &= ~(0x1U << 10U); // RD_WRN
    //REG(I2C1_Base_Addr + 0x04U) &= ~(0xFFU << 16U); //NBYTES
    //REG(I2C1_Base_Addr + 0x04U) |= (0x1U << 16U); //NBYTES
    //REG(I2C1_Base_Addr + 0x04U) |= (0x1U << 25U); // AUTO END
    //REG(I2C1_Base_Addr + 0x04U) |= (0x1U << 13U); // START
   
    //// waiting for TXIS or NACKF
    //while (!(REG(I2C1_Base_Addr + 0x18U) & (0x1U << 1U)) &&
    //        !(REG(I2C1_Base_Addr + 0x18U) & (0x1U << 4U)));
    //
    //// if TXIS send one byte
    //if (REG(I2C1_Base_Addr + 0x18U) & (0x1U << 1U))
    //{
    //    REG(I2C1_Base_Addr + 0x28) = 0x08U; // setting TXDR
    //}

    //// wait for STOPF
    //while (!(REG(I2C1_Base_Addr + 0x18U) & (1U << 5U)));
    //volatile uint32_t isr = REG(I2C1_Base_Addr + 0x18U); // break here: bit 4 = NACK
    //                                                     // 
    //// clear STOPF and NACKF
    //REG(I2C1_Base_Addr + 0x1CU) = (1U << 5U) | (1U << 4U);
    //// writing 0x08 to TXDR (backlight)
    //                                              
    ////while (!(REG(I2C1_Base_Addr + 0x18U) & (1U << 4)) &&
    ////        !(REG(I2C1_Base_Addr + 0x18U) & (1U << 5)))
    ////{

    ////}

    //uint8_t passed = 1;
    //gpio_debug_matrix_init();
    //gpio_debug_matrix_toggle();
    //timer_debug_init();
    // enable GPIO debug pins
    //gpio_debug_init();
    //gpio_debug_toggle_pin();
    //gpio_debug_toggle_pin();
