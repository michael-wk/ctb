#ifndef _SCREEN_
#define _SCREEN_

#include "../drivers/i2c.h"

// Initializes I2C1 & LCD display
void screen_init(void);

/* Updates game screen (called in update loop)
*/ 
void screen_update(void);

/* Writes a char* buffer of length size from position pos
*/ 
void screen_write(char* buf, uint8_t size, uint8_t pos);


/* Called every game loop, flushes draw dirty buffer.
*/ 
void screen_refresh();


// Pushes passed word to the queue write queue
void screen_enqueue_char(const char c, uint8_t pos);

// Writes num as digits characters from position pos (right aligned, space padded)
void screen_write_num(uint16_t num, uint8_t digits, uint8_t pos);

#endif
