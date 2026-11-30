#ifndef _ADC_
#define _ADC_

#include <stdint.h>

// ADC register map definitions
#define ADC_ISR         0x00U
#define ADC_ISR_EOC     (1U << 2U)
#define ADC_ISR_EOSMP       (1U << 1U)

#define ADC_CR          0x08U
#define ADC_CR_ADSTART  (1U << 2U)

#define ADC_DR          0x40U

#define ADC_VRX_READ(vector) (uint16_t)((vector) >> 16)
#define ADC_VRY_READ(vector) (uint16_t)((vector) & (0xFFFF))

#define ADC_CHSELR      0x28U

// Initializes ADC
void adc_init(void);

// Reads joystic at channel, produces uint16_t reading
uint16_t adc_read_ch(uint8_t ch);



// Reads joystick X, Y and produces uint32_t vector
//uint32_t adc_read(void);


#endif
