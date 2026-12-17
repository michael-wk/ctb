#include "board.h"
#include "menu.h"
#include "screen.h"
#include "../drivers/gpio.h"
#include "../drivers/timer.h"

//static struct
//{
//    uint8_t row_data;
//    uint8_t matrix[MAT_SIZE];
//} game_board
//

struct Game_Board game_board;

void board_init(void)
{
    // reset state of LED matrix is all off
    // @!!! TEMPORARILY INIT TO 1
    for (int i = 0; i < MAT_SIZE; i++) game_board.matrix[i] = 0b1111;
    game_board.row_data = 0;

    // Initializing led matrix
    led_init();
    // initializing led matrix refresh timer
    timer_led_init();
}


void board_step(void)
{
    // clearing & drawing
    uint8_t prev = MATRIX_PREV_ROW(game_board.row_data);
    uint8_t current = MATRIX_CURRENT_ROW(game_board.row_data);
    led_clear_row(prev);
    led_toggle_row(current);

    uint8_t next_row = (((current >> 4U) + 1) < 6) ? ((current >> 4U) + 1) : 0;
    // stepping row data
    game_board.row_data <<= 0x8U;
    uint8_t db = game_board.matrix[next_row];
    game_board.row_data |= (MATRIX_ROW_DATA(next_row, db));
}


//

// game steps per beat (16ms each)
#define BEAT_TICKS 30
// beats between new items
#define SPAWN_BEATS 2

static uint8_t beat_tick;
static uint8_t beat_count;
static uint32_t rng = 0x1234U;

void _push_item(void) // pushes an item to game_board items
{
    uint8_t top = TOP_ITM(game_board.itm_ptr);
    uint8_t ins = INS_ITM(game_board.itm_ptr);
    uint8_t next = (ins == MAX_BOARD_ITEMS - 1) ? 0 : ins + 1;

    // queue full, skipping
    if (next == top) return;

    // picking pseudo random column (LCG)
    rng = rng * 1103515245U + 12345U;
    uint8_t col = (0x1U << ((rng >> 16U) & 0x3U));

    // inserting item at top row (row 0)
    game_board.items[ins] = col;
    game_board.itm_ptr = (top << 4U) | next;
}

void _register_item(void) // pops item at catch row, registers whether it's hit
{
    uint8_t top = TOP_ITM(game_board.itm_ptr);
    uint8_t ins = INS_ITM(game_board.itm_ptr);

    // queue empty
    if (top == ins) return;

    // checking catch: item column against cursor, losing a life on miss
    if (ITM_COL(game_board.items[top]) & game_board.matrix[MAT_SIZE-1])
    {
        game_board.score++;
        screen_write_num(game_board.score, SCORE_DIGITS, SCORE_POS);
    }
    else
    {
        game_board.lives--;
        screen_write_num(game_board.lives, LIVES_DIGITS, LIVES_POS);
    }

    // popping top
    game_board.items[top] = 0;
    top = (top == MAX_BOARD_ITEMS - 1) ? 0 : top + 1;
    game_board.itm_ptr = (top << 4U) | ins;

    // out of lives, clearing matrix & returning to menu
    if (game_board.lives == 0)
    {
        for (int row = 0; row < MAT_SIZE; row++) game_board.matrix[row] = 0;
        menu_init();
        menu_update_menu(1);
    }
}

void board_game_update(void)
{
    // waiting for next beat
    if (++beat_tick < BEAT_TICKS) return;
    beat_tick = 0;

    // stepping every item down a row
    uint8_t top = TOP_ITM(game_board.itm_ptr);
    uint8_t ins = INS_ITM(game_board.itm_ptr);
    for (uint8_t i = top; i != ins; i = (i == MAX_BOARD_ITEMS - 1) ? 0 : i + 1)
    {
        game_board.items[i] += (1U << 4U);
    }

    // oldest item is always lowest, registering it if at catch row
    if (top != ins && ITM_ROW(game_board.items[top]) == MAT_SIZE - 1) _register_item();

    // game over, stopping update
    if (game_state != STATE_PLAYING) return;

    // spawning new item every SPAWN_BEATS
    if (++beat_count >= SPAWN_BEATS)
    {
        beat_count = 0;
        _push_item();
    }

    // building item rows locally so TIM3 never draws a half cleared row
    uint8_t rows[MAT_SIZE - 1] = {0};
    top = TOP_ITM(game_board.itm_ptr);
    ins = INS_ITM(game_board.itm_ptr);
    for (uint8_t i = top; i != ins; i = (i == MAX_BOARD_ITEMS - 1) ? 0 : i + 1)
    {
        rows[ITM_ROW(game_board.items[i])] |= ITM_COL(game_board.items[i]);
    }

    // copying to matrix, cursor row left alone
    for (int row = 0; row < MAT_SIZE - 1; row++) game_board.matrix[row] = rows[row];
}
