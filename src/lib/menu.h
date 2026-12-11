#ifndef _MENU_
#define _MENU_

typedef enum
{
    STATE_MENU,
    STATE_STARTING,
    STATE_PLAYING,
    STATE_LEADERBOARD,

} Game_State;

extern volatile Game_State game_state;

void menu_init();


#endif
