#include "board.h"
#include "../drivers/gpio.h"

//static struct
//{
//    uint8_t row_data;
//    uint8_t matrix[MAT_SIZE];
//} game_board

void game_board_init(void)
{
    // reset state of LED matrix is all off
    // @!!! TEMPORARILY INIT TO 1
    for (int i = 0; i < MAT_SIZE; i++) game_board.matrix[i] = 1;
    game_board.row_data = 0;
}


void game_board_step(void)
{
    // clearing & drawing
    uint8_t prev = MATRIX_PREV_ROW(game_board.row_data);
    uint8_t current = MATRIX_CURRENT_ROW(game_board.row_data);
    led_clear_row(prev);
    led_toggle_row(current);

    uint8_t next_row = (((current >> 4) + 1) < 6) ? ((current >> 4) + 1) : 0;
    // stepping row data
    game_board.row_data <<= 0xFU;
    game_board.row_data |= (MATRIX_ROW_DATA(next_row, game_board.matrix[next_row]));
}

