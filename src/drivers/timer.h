#ifndef _TIMER_
#define _TIMER_

#include <stdint.h>


// Game refresh step timer (basic timer) (TIM6)
// =================================================================
void timer_game_init(void);



// LED Matrix Stepper Timer (TIM3)
// =================================================================
void timer_led_init(void);

/* TIM3 debugger init
*/ 
//void timer_debug_init(void);


#endif 
