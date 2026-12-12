#ifndef _INPUT_
#define _INPUT_

#include "../drivers/adc.h"


/* Initializes input handling
 * - configures ADC for joystick module
*/ 
void input_init(void);


// define input pressed bit mask
#define GAME_INPUT_PRESSED (0x1U << 31)

#define INPUT_GET_X(i) (uint16_t)(((i) >> 12U) & 0xFFF)
#define INPUT_GET_Y(i) (uint16_t)((i) & 0xFFF)

uint32_t input_poll(void);
//void input_poll(void);

#endif

