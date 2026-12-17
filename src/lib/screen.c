#include "screen.h"

#include "../drivers/i2c.h"
#include "../drivers/gpio.h"
#include "../drivers/lcd.h"

/* Screen Displays:
 * 
 * 1) HIGH SCORES
 *
*/ 

#define MAX_WRITE_BUFFER 255

#define GET_BUFFER_CHAR(entry)  (uint8_t)((entry))
#define GET_BUFFER_COORD(entry) (uint8_t)((entry) >> 8U);
/* gamescreen
 * - circular buffer of chars to write,
 *    >  7:0 - character to write
 *    > 15:8 - screen coordinate
*/
static struct
{
    volatile uint16_t dirty[MAX_WRITE_BUFFER];
    volatile uint8_t ins;
    volatile uint8_t top;
    volatile uint8_t size;
} game_screen;

void screen_enqueue_char(const char c, uint8_t pos)
{
    // catching case of buffer overflow
    if ((game_screen.ins == game_screen.top) && game_screen.size != 0)
    {
        // !TODO unhandled overflow, just skipping the ins
        return;
    }

    // queuing char to end of buffer.
    uint16_t entry = (pos << 8) | c;
    game_screen.dirty[game_screen.ins] = entry;
    
    // incrementing insert accounting for circular
    if (game_screen.ins == MAX_WRITE_BUFFER - 1) game_screen.ins = 0;
    else game_screen.ins++;

    game_screen.size++;
}

void screen_refresh(void)
{
    // flushing buffer
    while (game_screen.size > 0)
    {
        // getting buffer top
        uint16_t entry = game_screen.dirty[game_screen.top];
        game_screen.dirty[game_screen.top] = 0;
        
        // handling top wrap + decrementing buffer top idx
        if (game_screen.top == MAX_WRITE_BUFFER -1U) game_screen.top = 0;
        else game_screen.top++;

        // setting cursor pos
        uint8_t pos = GET_BUFFER_COORD(entry);
        lcd_set_cursor(LCD_GET_ROW(pos), LCD_GET_COL(pos));

        // writing character
        lcd_byte(GET_BUFFER_CHAR(entry),1U);

        game_screen.size--;
    }
 
}

void screen_init(void)
{
    // initializing game_screen & buffer
    game_screen.ins = 0;
    game_screen.top = 0;
    game_screen.size = 0;

    // initializing I2C1:
    gpio_i2c1_init();
    i2c1_init();

    // initializing lcd
    lcd_init();
}

void screen_write(char* buf, uint8_t size, uint8_t pos)
{
    
    for (int i = 0; i < size; i++)
    {
        screen_enqueue_char(buf[i], pos + i);
    }
    // getting the origin cursor pos from pos
    //lcd_set_cursor(LCD_GET_ROW(pos), LCD_GET_COL(pos));

    //for (int i = 0; i < size; i++)
    //{
    //    lcd_byte(buf[i], 1U);
    //}
}

void screen_write_num(uint16_t num, uint8_t digits, uint8_t pos)
{
    // writing digits right to left, padding leading digits with spaces
    for (int i = digits - 1; i >= 0; i--)
    {
        if (num || i == digits - 1) screen_enqueue_char('0' + (num % 10U), pos + i);
        else screen_enqueue_char(' ', pos + i);
        num /= 10U;
    }
}


