#include "adc.h"
#include "gpio.h"
#include "mem.h"

void _adc_cal(void); // calibrates ADC
void _adc_configure(void); // configures ADC

void adc_init(void)
{
    // configuring PB4, PB5 as analog
    gpio_init(ADC_VRX, ANALOG);
    gpio_init(ADC_VRY, ANALOG);
    
    // configuring SW internal pullup
    gpio_init(ADC_SW, INPUT);
    GPIO(GPIO_BANK(ADC_SW))->PUPDR &= ~(0x3U << (((GPIO_PIN(ADC_SW)) * 2)));
    GPIO(GPIO_BANK(ADC_SW))->PUPDR |= (0x1U << (((GPIO_PIN(ADC_SW)) * 2)));

    // ADC clock configuration (PCLK/4 == 12MHz)
    REG(ADC_Base_Addr + 0x10U) &= ~(0x3U << 30U);
    REG(ADC_Base_Addr + 0x10U) |= (0x2U << 30U);

    // calibrating ADC
    _adc_cal();

    // configuring ADC
    _adc_configure();

    // enabling ADC
    REG(ADC_Base_Addr + 0x08U) |= (1U);

    // waiting on ADRDY
    while (!(REG(ADC_Base_Addr) & (1U)));
}

uint16_t adc_read_ch(uint8_t channel)
{
    uint16_t reading;

    // setting channel
    REG(ADC_Base_Addr + ADC_CHSELR) = (1U << channel); 

    // start conversion
    REG(ADC_Base_Addr + ADC_CR) |= ADC_CR_ADSTART;
    // wait EOC
    while (!(REG(ADC_Base_Addr + ADC_ISR) & ADC_ISR_EOC));
    // reading X value to vector position
    reading = (REG(ADC_Base_Addr + ADC_DR));

    // clearing EOSMP
    REG(ADC_Base_Addr + ADC_ISR) = ADC_ISR_EOSMP;
    return reading;
}


//uint32_t adc_read(void)
//{
//    uint32_t vector = 0;
//   
//    // start conversion
//    REG(ADC_Base_Addr + ADC_CR) |= ADC_CR_ADSTART;
//
//    // wait EOC
//    while (!(REG(ADC_Base_Addr + ADC_ISR) & ADC_ISR_EOC));
//    // reading X value to vector position
//    vector = (REG(ADC_Base_Addr + ADC_DR) << 16U);
//
//    // wait EOC
//    while (!(REG(ADC_Base_Addr + ADC_ISR) & ADC_ISR_EOC));
//    // reading Y value to vector position
//    vector |= (REG(ADC_Base_Addr + ADC_DR));
//
//    // setting end of sampling flag
//    
//
//    return vector;
//}



void _adc_cal(void)
{
    // ensuring that ADEN = 0 (& DMAEN but not using DMA)
    while ((REG(ADC_Base_Addr + 0x08U) & 1U));

    // starting calibrating
    REG(ADC_Base_Addr + 0x08U) |= (1U << 31);

    // waiting on calibration
    while (REG(ADC_Base_Addr + 0x08U) & (1U << 31));
    
    // reading calibration factor
    // brk
}

void _adc_configure(void)
{
    // setting pins PC4 (ADC_IN14), PC5 (ADC_IN15) in ADC_CHSELR
    REG(ADC_Base_Addr + 0x28U) = (0x3U << 14);

    // clear bits 4:3 (12 bit res)
    REG(ADC_Base_Addr + 0x0CU) &= ~(0x3U << 3U);

    // setting left aligned
    REG(ADC_Base_Addr + 0x0CU) |= (0x1U << 5U);

    // setting sample time (7.5 clock cycles required)
    REG(ADC_Base_Addr + 0x14U) = 1;
}
