#include "interrupt.h"

void interrupt_peripherals_enable()
{
    // enable interrupts for TIM3 (Position 16)  (ISER)
    REG(NVIC_Base_Addr + 0x100U) |= (0x1U << 16);

    // enable interrupts for TIM6 (Position 17)  (ISER)
    REG(NVIC_Base_Addr + 0x100U) |= (0x1U << 17);

    // TIM6 priority 1 (lower than TIM3's 0), IPR4 bits 15:14
    REG(NVIC_Base_Addr + 0x410U) |= (0x1U << 14U);
}
