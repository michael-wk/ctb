#include "controller.h"
#include "screen.h"
#include "input.h"
#include "menu.h"
#include "board.h"

static struct
{
    uint8_t cycle_tick; // increments at game step (60/s)
    uint8_t cycle_count;// resets at frame 
    
    uint16_t last_input;

    uint32_t vector;
} input_state;

uint16_t get_max(uint16_t a, uint16_t b)
{
    return (a > b) ? a : b;
}
uint16_t get_min(uint16_t a, uint16_t b)
{
    return (a < b) ? a : b;
}

// determins if the db has elapsed since last input based on passed debounce factor
uint8_t debounce_check(uint16_t db_factor)
{
    // db factor 7:4 = c_c
    // db factor 3:0 = c_t

    // can just compute T time (c_c * 60) + c_t 
    uint16_t t_last_input = (input_state.last_input >> 8) * 60 + (input_state.last_input & 0xFF);
    uint16_t t_current = (input_state.cycle_count * 60) + (input_state.cycle_tick);
    
    uint16_t t_db = (db_factor >> 8) * 60 + (db_factor & 0xFF);

    // !TODO currently disregarding the wrap around at the max c_c & c_t (59*60 + 59),
    // will need to account for that or will get weird behaviour 

    // for the moment will just get the diference between last input & current
    if (get_max(t_last_input, t_current) - get_min(t_last_input, t_current) > t_db)
    {
        input_state.last_input = (input_state.cycle_count << 8 ) | (input_state.cycle_tick & 0xFFU);
        return 0;
    }
    return 1;
}

void controller_init(void)
{
    input_state.cycle_tick = 0;
    input_state.cycle_count = 0;
    input_state.vector = 0;
}

typedef enum 
{
    LEFT,
    RIGHT,
    UP,
    DOWN
} Input_Vector;

void controller_tick()
{
    //if (input_state.cycle_tick == 59) input_state.cycle_tick = 0;
    
    // incrementing tick
    input_state.cycle_tick = (input_state.cycle_tick == 59) 
        ? 0
        : input_state.cycle_tick + 1;

    if (input_state.cycle_tick == 0)
    {
       input_state.cycle_count = (input_state.cycle_count == 59)
           ? 0
           : input_state.cycle_count + 1;
    }
}


/* Menu input:
 * filters for UP, DOWN, mouse click
*/
#define MENU_DB_MOVE_FACTOR (uint16_t)((0U << 8) | (30U)) // 0 cycles, 30 ticks

#define MENU_DB_CLICK_FACTOR (uint16_t)((0U <<8) | (20U))

void controller_pi_menu(uint32_t input)
{
    controller_tick();

    // filtering input for direction (up, down on Y axis)
    uint16_t y = INPUT_GET_Y(input);

    // first handling click
    if (input & GAME_INPUT_PRESSED)
    {
        menu_update_starting();
    }

    if (y > 2500 || y < 1500) // case up or down (2 options means the same):
    {
        // assuring debounce:
        if (debounce_check(MENU_DB_MOVE_FACTOR)) return;
     
        page_info ^= 0b1U;
        menu_update_menu(0);
    }

    // menu filters input into directional vector only:
   // 
   // uint16_t x = INPUT_GET_X(input);
   // if ((x > 2500) && (input_state.vector != 1))
   // {
   //     input_state.vector = 1; // db
   //     //screen.enqueue)
   //     //screen_enqueue_char('G',0);
   //     screen_enqueue_char('R',0);

   // }
   // else if ((x < 1500) && input_state.vector != 2)
   // {
   //     input_state.vector = 2;
   //     //screen_enqueue_char('E',0);
   //     screen_enqueue_char('L',0);

   // } else if (x > 1500 && x < 2500 && input_state.vector != 0)
   // {
   //     input_state.vector = 0;
   //     screen_enqueue_char('E',0);
   // }
   // 

}


void controller_pi_starting(uint32_t input)
{
    // nothing to process?
}

#define MOVEMENT_DB_SHALLOW (uint16_t)(0x20U)
#define MOVEMENT_DB_STEEP   (uint16_t)(0x5U)

#define X_MID 2048
#define X_BAND 300

// left & right bounds check
#define LBC(cursor)(uint8_t)((cursor) == 0x8U)
#define RBC(cursor)(uint8_t)((cursor) == 0x1U)

void controller_pi_playing(uint32_t input)
{
    controller_tick();
    // processing input for left and right

    // bit shifting the game board << >> with the debounce
    // depending on the extent of it
    
    // the bounds are determined by:
    // if x == 1, cant right shift
    // if x == 8, cant left shift

    uint16_t x = INPUT_GET_X(input);

    // input is in mid range:
    if (x < X_MID + (X_BAND - 100) && x > X_MID - (X_BAND - 100)) return;

    if (x > X_MID + (X_BAND + 150)) // higher band
    {
        if (LBC(game_board.matrix[MAT_SIZE-1]) || debounce_check(MOVEMENT_DB_STEEP)) return;
        game_board.matrix[MAT_SIZE-1] <<= 1U;
    }
    else if (x > X_MID + X_BAND) // lower band
    {
        if (LBC(game_board.matrix[MAT_SIZE-1]) || debounce_check(MOVEMENT_DB_SHALLOW)) return;
        game_board.matrix[MAT_SIZE-1] <<= 1U;
    }
    else if (x < X_MID - (X_BAND + 150)) // higher band
    {
        if (RBC(game_board.matrix[MAT_SIZE-1]) || debounce_check(MOVEMENT_DB_STEEP)) return;
        game_board.matrix[MAT_SIZE-1] >>= 1U;
    }
    else if (x < X_MID - X_BAND) // lower band
    {
        if (RBC(game_board.matrix[MAT_SIZE-1]) || debounce_check(MOVEMENT_DB_SHALLOW)) return;
        game_board.matrix[MAT_SIZE-1] >>= 1U;
    }
}

void controller_pi_leaderboard(uint32_t input)
{
}
