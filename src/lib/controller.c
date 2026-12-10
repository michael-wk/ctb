#include "controller.h"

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
