#include "input.h"
#include "../drivers/gpio.h"
#include "../drivers/mem.h"


void game_input_init(void)
{
    adc_init();
    
    // configuring SW input mode, internal pullup
    gpio_init(ADC_SW, INPUT);
    GPIO(GPIO_BANK(ADC_SW))->PUPDR &= ~(0x3U << (((GPIO_PIN(ADC_SW)) * 2)));
    GPIO(GPIO_BANK(ADC_SW))->PUPDR |= (0x1U << (((GPIO_PIN(ADC_SW)) * 2)));
}

uint32_t game_input_poll(void)
{
    uint32_t input = 0;

    // getting input vector
    input = (adc_read_ch(14U) << 12U);
    input |= (adc_read_ch(15U));

    // getting input value (pressed)
    if (GPIO(GPIO_BANK(ADC_SW))->IDR & (0x1U << (GPIO_PIN(ADC_SW)))) // pressed
    {
        input |= (GAME_INPUT_PRESSED);
    }

    return input;
}
