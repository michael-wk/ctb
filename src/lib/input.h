#ifndef _INPUT_
#define _INPUT_

#include "../drivers/adc.h"


/* Initializes input handling
 * - configures ADC for joystick module
*/ 
void game_input_init(void);

void game_input_poll(void);

#endif

