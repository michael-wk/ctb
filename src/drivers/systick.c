// systick.c
#include "systick.h"
#include "mem.h"

void systick_init(void)
{
    // disable while configuring
    REG(SYST_CSR) = 0U;

    // reload: 48 MHz / 48000 = 1 kHz -> wraps every 1 ms
    REG(SYST_RVR) = 48000U - 1U;

    // reset current value (any write clears it to 0)
    REG(SYST_CVR) = 0U;

    // enable, clocked from CPU clock, no interrupt
    REG(SYST_CSR) = SYST_CSR_ENABLE | SYST_CSR_CLKSOURCE;
}

void delay_ms(uint32_t ms)
{
    // clear any stale COUNTFLAG (reading CSR clears it)
    (void)REG(SYST_CSR);

    while (ms--)
    {
        // wait for the counter to wrap (1 ms)
        while (!(REG(SYST_CSR) & SYST_CSR_COUNTFLAG));
    }
}
