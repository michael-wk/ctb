#include "lcd.h"
#include "i2c.h"
#include "systick.h"

// sends a single 4-bit half: E high, then E low (LCD latches on the falling edge)
static uint8_t lcd_nibble(uint8_t nibble, uint8_t rs)
{
    uint8_t b = (uint8_t)((nibble << 4U) | LCD_BL | rs);
    uint8_t buf[2] = { (uint8_t)(b | LCD_E), b };
    return i2c1_write(LCD_ADDR, buf, 2U);
}

uint8_t lcd_byte(uint8_t value, uint8_t rs)
{
    uint8_t hi = (uint8_t)((value & 0xF0U) | LCD_BL | rs);
    uint8_t lo = (uint8_t)(((value << 4U) & 0xF0U) | LCD_BL | rs);
    uint8_t buf[4] = { (uint8_t)(hi | LCD_E), hi, (uint8_t)(lo | LCD_E), lo };
    return i2c1_write(LCD_ADDR, buf, 4U);
}


uint8_t lcd_set_cursor(uint8_t row, uint8_t col)
{
    // keep inside the 16x2 grid
    if (row > 1U)  row = 1U;
    if (col > 15U) col = 15U;

    uint8_t addr = (row ? LCD_ROW1_ADDR : 0x00U) + col;

    // Set DDRAM address command: 0x80 | address
    return lcd_byte(LCD_CMD_SET_DDRAM | addr, 0U);
}


uint8_t lcd_init(void)
{
    uint8_t err = 0;

    // power-up: > 40 ms
    delay_ms(50);

    // force 8-bit mode three times, then switch to 4-bit (single nibbles)
    err |= lcd_nibble(0x3U, 0U);
    delay_ms(6);                    // > 4.1 ms
    err |= lcd_nibble(0x3U, 0U);
    delay_ms(2);                    // > 100 us
    err |= lcd_nibble(0x3U, 0U);
    delay_ms(2);
    err |= lcd_nibble(0x2U, 0U);    // now in 4-bit mode
    delay_ms(2);

    // from here on, full bytes
    err |= lcd_byte(LCD_CMD_FUNC_SET, 0U);
    err |= lcd_byte(LCD_CMD_DISPLAY_OFF, 0U);
    err |= lcd_byte(LCD_CMD_CLEAR, 0U);
    delay_ms(3);                    // clear needs ~1.52 ms
    err |= lcd_byte(LCD_CMD_ENTRY_MODE, 0U);
    err |= lcd_byte(LCD_CMD_DISPLAY_ON, 0U);

    return err;
}
