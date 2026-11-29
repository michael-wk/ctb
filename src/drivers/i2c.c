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


uint8_t i2c1_write(uint8_t addr, const uint8_t *buf, uint8_t n)
{
    uint32_t isr;

    // wait for bus idle
    while (REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_BUSY);

    // whole CR2 in one write: address, write (RD_WRN = 0), n bytes, autoend, start
    REG(I2C1_Base_Addr + I2C_CR2) = I2C_CR2_SADD(addr) | I2C_CR2_NBYTES(n)
                                  | I2C_CR2_AUTOEND | I2C_CR2_START;

    for (uint8_t i = 0; i < n; i++)
    {
        // wait until ready for a byte, or something went wrong
        do {
            isr = REG(I2C1_Base_Addr + I2C_ISR);
        } while (!(isr & (I2C_ISR_TXIS | I2C_ISR_NACKF | I2C_ISR_ARLO | I2C_ISR_BERR)));

        if (isr & (I2C_ISR_ARLO | I2C_ISR_BERR))
        {
            // bus error / lost arbitration: no STOP is coming, clear and bail
            REG(I2C1_Base_Addr + I2C_ICR) = I2C_ICR_ARLOCF | I2C_ICR_BERRCF;
            return 2U;
        }

        if (isr & I2C_ISR_NACKF)
        {
            break; // hardware sends STOP itself after a NACK
        }

        REG(I2C1_Base_Addr + I2C_TXDR) = buf[i];
    }

    // wait for STOP (sent by AUTOEND, or automatically after a NACK)
    while (!(REG(I2C1_Base_Addr + I2C_ISR) & I2C_ISR_STOPF));

    isr = REG(I2C1_Base_Addr + I2C_ISR);
    REG(I2C1_Base_Addr + I2C_ICR) = I2C_ICR_STOPCF | I2C_ICR_NACKCF;

    return (isr & I2C_ISR_NACKF) ? 1U : 0U;
}


