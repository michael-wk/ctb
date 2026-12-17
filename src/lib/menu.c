#include "menu.h"
#include "board.h"
#include "screen.h"

#include "../drivers/systick.h"

volatile Game_State game_state;

volatile uint16_t page_info;


#define MAX_LINE_TEXT 12
#define CLEAR_SCREEN  "                                "
// line info:
char menu_p1_options[5][MAX_LINE_TEXT] =
{
    "PLAY\0", "LEADERBOARD\0"
};

void menu_init(void)
{
    // reset menu state: SATE_MENU, PAGE = 0
    game_state = STATE_MENU;
    page_info = 0;

}


void menu_update_menu(uint8_t rf)
{
    // if refresh, queueing a full screen wipe, then writing whole screen
    if (rf) 
    {
        screen_write(CLEAR_SCREEN, 32, 0);

        // writing play button
        screen_enqueue_char('1', 0);
        screen_enqueue_char('.', 1);
        for (int i = 0; i < MAX_LINE_TEXT; i++)
        {
            if (menu_p1_options[0][i] == '\0') break;// if reach null term, exit
            screen_enqueue_char(menu_p1_options[0][i], i + 2);
        }

        // writing leaderboard button
        screen_enqueue_char('2', 16);
        screen_enqueue_char('.', 17);
        for (int i = 0; i < MAX_LINE_TEXT; i++)
        {
            if (menu_p1_options[1][i] == '\0') break;// if reach null term, exit
            screen_enqueue_char(menu_p1_options[1][i], i + 18);
        }
    }

    // writing cursor:
    if ((page_info & 0xFU) == 0)
    {
        screen_enqueue_char(' ', 11+18+1);
        screen_enqueue_char('<', 7);
    } 
    else if ((page_info & 0xFU) == 1)
    {
        screen_enqueue_char(' ', 7);
        screen_enqueue_char('<', 11+18+1);
    }
}



void menu_update_starting(void)
{
    game_state = STATE_STARTING;
    // clears LCD, clears MATRIX.
    screen_write(CLEAR_SCREEN,32,0);
    for (int i = 0; i < MAT_SIZE; i++) game_board.matrix[i] = 0;

    // sweeps a diagonal line across the matrix 3 times
    for (int i = 0; i < 3; i++)
    {
        // diagonal d = row + col, top left (0) to bottom right (MAT_SIZE + MAT_COLS - 2)
        for (int d = 0; d < MAT_SIZE + MAT_COLS - 1; d++)
        {
            // lighting the one LED on diagonal d for each row
            for (int row = 0; row < MAT_SIZE; row++)
            {
                int col = d - row;
                if (col >= 0 && col < MAT_COLS) game_board.matrix[row] = (0x1U << col);
                else game_board.matrix[row] = 0;
            }
            delay_ms(50);
        }
    }

    // clearing matrix
    for (int row = 0; row < MAT_SIZE; row++) game_board.matrix[row] = 0;

    // does the full matrix row 3 times
    //for (int i = 0; i < 3; i++)
    //{
    //    for (int row = 0; row < MAT_SIZE; row++)
    //    {
    //        game_board.matrix[row] = 0xFF;
    //        delay_ms(25);
    //        game_board.matrix[row] = 0x0;
    //        //delay_ms(100);
    //    }
    //}

    // flashing the controller row 3 times then setting the controller position
    for (int i = 0; i < 3; i++) 
    {
        game_board.matrix[MAT_SIZE - 1] = 0xFF;
        delay_ms(15);
        game_board.matrix[MAT_SIZE - 1] = 0x0;
    }
    game_board.matrix[MAT_SIZE - 1] = 1U;

    // starting the game
    menu_update_playing();
}



void menu_update_playing(void)
{
    game_state = STATE_PLAYING;

    // resetting board items, score & lives
    for (int i = 0; i < MAX_BOARD_ITEMS; i++) game_board.items[i] = 0;
    game_board.itm_ptr = 0;
    game_board.score = 0;
    game_board.lives = MAX_LIVES;

    // writing score & lives labels and values
    screen_write("SCORE:", 6, 0);
    screen_write_num(game_board.score, SCORE_DIGITS, SCORE_POS);
    screen_write("LIVES:", 6, 16);
    screen_write_num(game_board.lives, LIVES_DIGITS, LIVES_POS);
}
