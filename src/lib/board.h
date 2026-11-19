#ifndef _BOARD_
#define _BOARD_

/* Board is a singleton module containing the state of the game board
 * including the LED matrix
 *
 * The matrix is an 6 wide array of uint8_t.
 * The 4 columns of the array are represented
 * by the first 4 bits of the uint8_t
*/ 

#include "stdint.h"
 
#define MAT_SIZE 6

#define MATRIX_PREV_ROW(row_data) ((uint8_t)((row_data) >> 8U))
#define MATRIX_CURRENT_ROW(row_data) ((uint8_t)((row_data) & 0xFFU))


/* Initializes game board & allocates matrix.
*/ 
void game_board_init(void);

/* Steps LED matrix's draw cycle
 * Called 6x per draw frame (once per row)
*/ 
void game_board_step(void);


#endif
