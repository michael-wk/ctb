#include "controller.h"
#include "screen.h"
#include "input.h"

static struct
{
    uint8_t cycle_tick; // increments at game step (60/s)
                        // resets at frame 
    uint32_t vector;
} input_state;


void controller_init(void)
{
    input_state.cycle_tick = 0;
    input_state.vector = 0;
}


void controller_tick()
{
    //if (input_state.cycle_tick == 59) input_state.cycle_tick = 0;
    
    // incrementing tick
    input_state.cycle_tick = (input_state.cycle_tick == 59) 
        ? 0
        : input_state.cycle_tick + 1;

}

void controller_pi_menu(uint32_t input)
{
    controller_tick();

    // menu filters input into directional vector only:
    
    uint16_t x = INPUT_GET_X(input);
    if ((x > 2500) && (input_state.vector != 1))
    {
        input_state.vector = 1; // db
        //screen.enqueue)
        //screen_enqueue_char('G',0);
        screen_enqueue_char('R',0);

    }
    else if ((x < 1500) && input_state.vector != 2)
    {
        input_state.vector = 2;
        //screen_enqueue_char('E',0);
        screen_enqueue_char('L',0);

    } else if (x > 1500 && x < 2500 && input_state.vector != 0)
    {
        input_state.vector = 0;
        screen_enqueue_char('E',0);
    }
    

}


void controller_pi_starting(uint32_t input)
{
}

void controller_pi_playing(uint32_t input)
{
}

void controller_pi_leaderboard(uint32_t input)
{
}
