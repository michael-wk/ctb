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

#define MAT_COLS 4
#define MAT_SIZE 6

#define MATRIX_PREV_ROW(row_data) ((uint8_t)((row_data) >> 8U))
#define MATRIX_CURRENT_ROW(row_data) ((uint8_t)((row_data) & 0xFFU))

struct Game_Board
{
    /* row data:
     * bits 15:8 - previously drawn row
     * bits  7:0 - current drawing row
    */ 
    uint16_t row_data;
    uint8_t matrix[MAT_SIZE];

};

extern struct Game_Board game_board;

/* Initializes game board & allocates matrix.
*/ 
void board_init(void);

/* Steps LED matrix's draw cycle
 * Called 6x per draw frame (once per row)
*/ 
void board_step(void);


#endif
