#include "timer.h"
#include "mem.h"
#include "gpio.h"

#include "../lib/board.h"
#include "../lib/input.h"
#include "../lib/menu.h"
#include "../lib/controller.h"
#include "../lib/screen.h"

void timer_game_init(void)
{
   // setting prescaler
   REG(TIM6_Base_Addr + 0x28U) &= ~(0xFFFFU);
   REG(TIM6_Base_Addr + 0x28U) |= (47999U); // 48MHz / 48000 = 1kHz = 1ms tick

   // setting auto reload
   REG(TIM6_Base_Addr + 0x2CU) &= ~(0xFFFFU);
   REG(TIM6_Base_Addr + 0x2CU) |= (15U); // (15 + 1) * 1ms = 16ms (~60fps)

   // setting UG in EGR to 1 to re-init counter, load prescaler
   REG(TIM6_Base_Addr + 0x14U) |= (1U << 0U);

   // reset SR UIF (only flag in TIM6 SR, so writing 0 is safe)
   REG(TIM6_Base_Addr + 0x10U) = 0U;

   // set UIE interrupt enabled
   REG(TIM6_Base_Addr + 0x0CU) |= (1U << 0U);

   // set CEN
   REG(TIM6_Base_Addr) |= (1U << 0U);
}

/* Timer 6 interrupt handler
 * Called every 16ms (game refresh step)
 * Task order:
 *      1) input polled
 *      2) game stepped
*/
void TIM6_Handler(void)
{
   // clear UIF 
   REG(TIM6_Base_Addr + 0x10U) = 0U;

   // polling game input
   uint32_t input = input_poll();
   
   switch(game_state)
   {
       case STATE_MENU:
           //screen_write("menu", 4, 0);
           
           // draw current screen
           screen_refresh();

           // process current input
           controller_pi_menu(input);
           break;

       case STATE_STARTING:
           controller_pi_starting(input);
           break;

       case STATE_PLAYING:
           controller_pi_playing(input);
           break;           
       
       case STATE_LEADERBOARD:
           controller_pi_leaderboard(input);
           break;
   }
}



void timer_led_init(void)
{
   // set pre div
   // set auto reload value
   // set downcounting
   // setting event generation to 1
   // setting SR to 0
   // enable interrupts
   // enable counting
   
   // setting prescaler
   REG(TIM3_Base_Addr + 0x28U) &= ~(0xFFFFU);
   REG(TIM3_Base_Addr + 0x28U) |= (47); // 48MHz / 48kHz = 1ms  

   // setting auto reload 
   REG(TIM3_Base_Addr + 0x2CU) &= ~(0xFFFFU);
   REG(TIM3_Base_Addr + 0x2CU) |= (1338U); // .36 ms;

   // setting UG in EGR to 1 to re-init counter, take auto reload val
   REG(TIM3_Base_Addr + 0x14U) |= (1U << 0U);

   // reset SR UIF, clear interrupt
   REG(TIM3_Base_Addr + 0x10U) &= ~(1U);

   // set UIE interrupt enabled
   REG(TIM3_Base_Addr + 0x0CU) |= (1U << 0U);

   // set CEN
   REG(TIM3_Base_Addr) |= (1U << 0U);
}

/* Timer 3 interrupt handler4
 * Calls board_step() 6 times per LED matrix refresh
*/
void TIM3_Handler(void)
{
   // clear UIF
   REG(TIM3_Base_Addr + 0x10U) &= ~(1U);
   board_step();
   //gpio_debug_matrix_toggle();
}
