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


void screen_refresh();

#endif
