#include "screen.h"

#include "../drivers/i2c.h"
#include "../drivers/gpio.h"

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
}
