#ifndef _LCD_
#define _LCD_

#include <stdint.h>

#define LCD_ADDR    0x27U

// PCF8574 LCD pin mapping
#define LCD_RS  (1U << 0U)
#define LCD_RW  (1U << 1U)
#define LCD_E   (1U << 2U)
#define LCD_BL  (1U << 3U)

// commands
#define LCD_CMD_CLEAR       0x01U
#define LCD_CMD_ENTRY_MODE  0x06U // cursor moves right, no display shift
#define LCD_CMD_DISPLAY_OFF 0x08U
#define LCD_CMD_DISPLAY_ON  0x0CU // display on, cursor off, no blink
#define LCD_CMD_FUNC_SET    0x28U // 4-bit, 2 lines, 5x8 font
#define LCD_CMD_SET_DDRAM   0x80U

#define LCD_ROW1_ADDR   0x40U   // DDRAM address where row 1 starts

// 0 - 15 - row 1, 16 - 31 -> row 2
#define LCD_ROW_COUNT 16U
#define LCD_GET_ROW(pos) (uint8_t)(((pos) > (LCD_ROW_COUNT - 1U)) ? 1U : 0U)
#define LCD_GET_COL(pos) (uint8_t)(((pos) > (LCD_ROW_COUNT - 1U)) ? ((pos) - LCD_ROW_COUNT) : (pos))

/* Runs the HD44780 4-bit init sequence. Needs systick_init() first.
 * Returns 0 on success, nonzero if an I2C write failed.
*/
uint8_t lcd_init(void);

// sends one full byte as a command (rs = 0) or character (rs = 1)
uint8_t lcd_byte(uint8_t value, uint8_t rs);

/* Moves the cursor to (row, col). row: 0-1, col: 0-15.
 * Returns 0 on success, nonzero if the I2C write failed.
*/
uint8_t lcd_set_cursor(uint8_t row, uint8_t col);

#endif
