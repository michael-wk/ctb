#ifndef _SCREEN_
#define _SCREEN_

#include "../drivers/i2c.h"
#include "../drivers/lcd.h"


void game_screen_init(void);

void game_screen_write_score(void);

void game_screen_write(char c);

#endif
