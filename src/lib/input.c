#include "input.h"


static struct 
{
    uint32_t d_vector; // directional of cursor movement
} game_input;

void game_input_init(void)
{
    game_input.d_vector = 0; // default value might need changing
    adc_init();
}


void game_input_poll(void)
{

    uint32_t vector = 0;

    vector = (adc_read_ch(14U) << 16U);
    vector |= (adc_read_ch(15U));

    game_input.d_vector = vector;


    // read y
    //int db;
    //game_input.d_vector = adc_read();
    //db = 1;
    //brk
}
