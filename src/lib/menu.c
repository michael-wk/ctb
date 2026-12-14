#include "menu.h"
#include "screen.h"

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
