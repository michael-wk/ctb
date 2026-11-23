#include "i2c.h"
#include "mem.h"

void i2c1_init(void)
{

    // noise filters configure
    
    // configure timing to guarantee correct data hold & setup time
    // PRESC, SCLDEL, SDADEL in I2C_TIMINGR
    
    // PRESC to 11 (48MHz / 12 = 4MHz tick (250ns))
    REG(I2C1_Base_Addr + 0x10U) &= ~(0xFU << 28);
    REG(I2C1_Base_Addr + 0x10U) |= (0xBU << 28);

    // SCLL = 0x13 (250 ns * (19+1) = 5us)
    // spec needs 4.7us at 100kHz
    REG(I2C1_Base_Addr + 0x10U) &= ~(0xFFU);
    REG(I2C1_Base_Addr + 0x10U) |= 0x13U;

    // SCLH = (15+1) *250ns = 4us
    // spec needs at least 4us
    REG(I2C1_Base_Addr + 0x10U) &= ~(0xFFU << 8U);
    REG(I2C1_Base_Addr + 0x10U) |= (0x0FU << 8U);

    // SDADEL & SCLDEL bits cleared 
    REG(I2C1_Base_Addr + 0x10U) &= ~(0xFFU << 16);

    // SDA hold time (2 * 250ns after scl fall before changing SDA)
    REG(I2C1_Base_Addr + 0x10U) |= (0x2U << 16U);

    // Setup time: (4+1 * 250ns after SDA changes before SCL rises )
    REG(I2C1_Base_Addr + 0x10U) |= (0x4U << 20U);

    // enable PE (I2C_CR1 0)
    REG(I2C1_Base_Addr) |= (1U << 0U);
}


