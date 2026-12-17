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

#define MAX_LIVES 5

// playing screen layout
#define SCORE_POS    6
#define SCORE_DIGITS 5
#define LIVES_POS    22
#define LIVES_DIGITS 1

#define MATRIX_PREV_ROW(row_data) ((uint8_t)((row_data) >> 8U))
#define MATRIX_CURRENT_ROW(row_data) ((uint8_t)((row_data) & 0xFFU))

// position 
#define MAX_BOARD_ITEMS 7

#define TOP_ITM(itm) (uint8_t)((itm) >> 4U)
#define INS_ITM(itm) (uint8_t)((itm) & 0xF)

// item: row (7:4), column bit (3:0)
#define ITM_ROW(itm) (uint8_t)((itm) >> 4U)
#define ITM_COL(itm) (uint8_t)((itm) & 0xFU)

struct Game_Board
{
    /* row data:
     * bits 15:8 - previously drawn row
     * bits  7:0 - current drawing row
    */ 
    uint16_t row_data;
    uint8_t matrix[MAT_SIZE];

    // queue of items in matrix
    // each game beat, every item in this queue will be stepped down one
    // in the matrix until it's at the player's cursor, in which case the catch
    // detection will happen
    uint8_t items[MAX_BOARD_ITEMS];
    uint8_t itm_ptr; // points to top item (7:4) and insert index (3:0)

    uint16_t score;
    uint8_t lives;
};

extern struct Game_Board game_board;

/* Initializes game board & allocates matrix.
*/ 
void board_init(void);

/* Steps LED matrix's draw cycle
 * Called 6x per draw frame (once per row)
*/ 
void board_step(void);


/* Updates the game board's state each game step
*/
void board_game_update(void);

#endif
