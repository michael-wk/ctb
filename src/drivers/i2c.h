#ifndef _I2C_
#define _I2C_

#include <stdint.h>

#define I2C_CR2             0x04U
#define I2C_CR2_SADD(val)   ((val) << 1U) 
#define I2C_CR2_RD_WRN      (0x1U << 10U)
#define I2C_CR2_START       (0x1U << 13U)
#define I2C_CR2_NBYTES(val) ((val) << 16U)
#define I2C_CR2_AUTOEND     (0x1U << 25U)


#define I2C_ISR         0x18U
#define I2C_ISR_TXIS    (0x1U << 1U)
#define I2C_ISR_NACKF   (0x1U << 4U)
#define I2C_ISR_STOPF   (0x1U << 5U)
#define I2C_ISR_BERR    (0x1U << 8U)
#define I2C_ISR_ARLO    (0x1U << 9U)
#define I2C_ISR_BUSY    (0x1U << 15U)

#define I2C_ICR         0x1CU
#define I2C_ICR_NACKCF  (0x1U << 4U)
#define I2C_ICR_STOPCF  (0x1U << 5U)
#define I2C_ICR_BERRCF  (0x1U << 8U)
#define I2C_ICR_ARLOCF  (0x1U << 9U)

#define I2C_TXDR    0x28U




void i2c1_init(void);



/* Writes n bytes from buf to 7-bit address addr.
 * Returns 0 on success, 1 on NACK, 2 on bus error / arbitration lost.
*/
uint8_t i2c1_write(uint8_t addr, const uint8_t *buf, uint8_t n);

void i2c1_LCD_init(void);


#endif

