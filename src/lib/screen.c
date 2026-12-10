#include "screen.h"

#include "../drivers/i2c.h"
#include "../drivers/gpio.h"
#include "../drivers/lcd.h"

/* Screen Displays:
 * 
 * 1) HIGH SCORES
 *
*/ 

static struct
{

} game_screen;


void game_screen_init(void)
{
    // initializing I2C1:
    gpio_i2c1_init();
    i2c1_init();

    // initializing lcd
    lcd_init();
}

void game_screen_write(char* buf, uint8_t size, uint8_t pos)
{
    // getting the origin cursor pos from pos
    lcd_set_cursor(LCD_GET_ROW(pos), LCD_GET_COL(pos));

    for (int i = 0; i < size; i++)
    {
        lcd_byte(buf[i], 1U);
    } 
}
