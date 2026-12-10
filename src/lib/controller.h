#ifndef _CONTROLLER_
#define _CONTROLLER_

#include <stdint.h>



// controller relates user input information to game board
// operations.

void controller_init(void);

// Controller tick handles the controller wrapa 
void controller_tick(void);

 // Controller Process Input (controller_pi_x)

/* PI (menu)
 * Menu input X,Y taken
*/ 
void controller_pi_menu(uint32_t input);

void controller_pi_starting(uint32_t input);

void controller_pi_playing(uint32_t input);

void controller_pi_leaderboard(uint32_t input);

#endif

