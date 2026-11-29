// systick.h
#ifndef _SYSTICK_
#define _SYSTICK_

#include <stdint.h>

// SysTick registers (cortex-m core)
#define SYST_CSR        0xE000E010U
#define SYST_RVR        0xE000E014U
#define SYST_CVR        0xE000E018U

#define SYST_CSR_ENABLE     (1U << 0U)
#define SYST_CSR_TICKINT    (1U << 1U)
#define SYST_CSR_CLKSOURCE  (1U << 2U)
#define SYST_CSR_COUNTFLAG  (1U << 16U)

// configures SysTick to wrap every 1 ms (assumes SYSCLK is 48MHz).
// must be called after clock_init().
void systick_init(void);

// blocks for at least ms milliseconds.
void delay_ms(uint32_t ms);

#endif
