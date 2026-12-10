#ifndef _INPUT_
#define _INPUT_

#include "../drivers/adc.h"


/* Initializes input handling
 * - configures ADC for joystick module
*/ 
void game_input_init(void);


// define input pressed bit mask
#define GAME_INPUT_PRESSED (0x1U << 24)


uint32_t game_input_poll(void);
//void game_input_poll(void);

#endif

