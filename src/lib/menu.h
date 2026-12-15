#ifndef _MENU_
#define _MENU_

#include <stdint.h>

typedef enum
{
    STATE_MENU,
    STATE_STARTING,
    STATE_PLAYING,
    STATE_LEADERBOARD,

} Game_State;

extern volatile Game_State game_state;
extern volatile uint16_t page_info; 

void menu_init(void);

// updates menu with flag for full refresh
void menu_update_menu(uint8_t rf);

// updates leaderboard with flag for full refresh
void menu_update_lb(uint8_t rf);


void menu_update_starting(void);


void menu_update_playing(void);


#endif
