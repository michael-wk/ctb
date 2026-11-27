#include "gpio.h"
#include "mem.h"

#include <stddef.h>

// GPIO HAL:
//===========================================================

void gpio_init(uint8_t pin_info, GPIO_Mode mode)
{
    mode = (uint32_t)(mode);
    _Static_assert(offsetof(GPIO_Type, BSRR) == 0x18, "GPIO layout incorrect.");
    _Static_assert(sizeof(GPIO_Type) == 0x2C, "GPIO size incorrect");
    
    uint8_t pin_num = GPIO_PIN(pin_info);
    GPIO_Type* gpio = GPIO(GPIO_BANK(pin_info));
    gpio->MODER &= ~(3U << (pin_num * 2));
    gpio->MODER |= (mode << (pin_num * 2));
}


// LCD Display gpio:
//===========================================================

void gpio_i2c1_init(void)
{
    // SCL config:
    // initializing I2C1_SCL as alternate function
    gpio_init(I2C1_SCL, ALT_FUNC);
    // setting I2C1_SCL port output type to open drain
    GPIO(GPIO_BANK(I2C1_SCL))->OTYPER |= (1U << GPIO_PIN(I2C1_SCL));
    // setting alternate function to AF1
    GPIO(GPIO_BANK(I2C1_SCL))->AFRH &= ~(0xFU << ((GPIO_PIN(I2C1_SCL) - 8U) * 4U));
    GPIO(GPIO_BANK(I2C1_SCL))->AFRH |= (0x1U << ((GPIO_PIN(I2C1_SCL) - 8U) * 4U));
    
    // TEMPORARY pull up while backpack not connected
    //GPIO(GPIO_BANK(I2C1_SCL))->PUPDR &= ~(3U << (GPIO_PIN(I2C1_SCL) * 2U));
    //GPIO(GPIO_BANK(I2C1_SCL))->PUPDR |= ~(1U << (GPIO_PIN(I2C1_SCL) * 2U));

    // SDA config:
    //initializing I2C1_SDA as alternate function
    gpio_init(I2C1_SDA, ALT_FUNC);
    // setting I2C1_SDA port output type to open drain
    GPIO(GPIO_BANK(I2C1_SDA))->OTYPER |= (1U << GPIO_PIN(I2C1_SDA));
    // setting alternate function to AF1
    GPIO(GPIO_BANK(I2C1_SDA))->AFRH &= ~(0xFU << ((GPIO_PIN(I2C1_SDA) - 8U) * 4U));
    GPIO(GPIO_BANK(I2C1_SCL))->AFRH |= (0x1U << ((GPIO_PIN(I2C1_SDA) - 8U) * 4U));

    // TEMPORARY pull up while backpack not connected
    //GPIO(GPIO_BANK(I2C1_SDA))->PUPDR &= ~(3U << (GPIO_PIN(I2C1_SDA) * 2U));
    //GPIO(GPIO_BANK(I2C1_SDA))->PUPDR |= ~(1U << (GPIO_PIN(I2C1_SDA) * 2U));

    // Configuring TIMINGR
    // setting PRESC to 11 (48MHz / 12 = 4MHz tick)
}


// LED driver:
//===========================================================

// Matrix row pin data array
static uint8_t matrix_rows[] =
{
    MATRIX_RA, MATRIX_RB, MATRIX_RC, MATRIX_RD, MATRIX_RE, MATRIX_RF
};

// Matrix column pin data array
static uint8_t matrix_columns[] = 
{ 
    MATRIX_C0, MATRIX_C1, MATRIX_C2, MATRIX_C3 
};

void led_init(void)
{
    gpio_init(MATRIX_C0, OUTPUT);
    gpio_init(MATRIX_C1, OUTPUT);
    gpio_init(MATRIX_C2, OUTPUT);
    gpio_init(MATRIX_C3, OUTPUT);

    gpio_init(MATRIX_RA, OUTPUT);
    gpio_init(MATRIX_RB, OUTPUT);
    gpio_init(MATRIX_RC, OUTPUT);
    gpio_init(MATRIX_RD, OUTPUT);
    gpio_init(MATRIX_RE, OUTPUT);
    gpio_init(MATRIX_RF, OUTPUT);
}


void led_toggle_row(uint8_t row_data)
{
    uint8_t row = MATRIX_ROW(row_data);
    uint8_t columns = MATRIX_COLUMN(row_data);

    // row on:
    uint8_t row_pin_data = matrix_rows[row];
    GPIO(GPIO_BANK(row_pin_data))->BSRR = (1 << GPIO_PIN(row_pin_data));

    // columns on:
    uint8_t i = 0;
    while (columns > 0)
    {
        // if the bit is high, setting that column high;
        if (columns & 1U) 
        {
            uint8_t pin_data = matrix_columns[i];

            GPIO(GPIO_BANK(pin_data))->BSRR = (1U << GPIO_PIN(pin_data));
            //uint8_t bank = GPIO_BANK(pin_data);
            //uint8_t pin = GPIO_PIN(pin_data);
            //GPIO_Type* gpio = GPIO(bank);
            //gpio->BSRR | (1U << pin);
        }
        columns >>= 1U;
        i++;
    }
}

void led_clear_row(uint8_t row_data)
{
    // just need the row, then can clear all the columns
    uint8_t row = MATRIX_ROW(row_data);
    int row_pin_data = matrix_rows[row];
    GPIO(GPIO_BANK(row_pin_data))->BSRR = (1U << (16 + GPIO_PIN(row_pin_data)));

    for (int i = 0; i < 4; i++)
    {

        uint8_t pin_data = matrix_columns[i];
        GPIO(GPIO_BANK(pin_data))->BSRR = (1U << (16+ GPIO_PIN(pin_data)));
    }
}


// DEBUG / TESTING FUNCTIONS:
//===========================================================================

/* Initializes GPIO pins for 2x1 matrix debug:
 * PA0  - a (column 0) GPIO out
 * PA1  - b (column 1) GPIO out
 * PC0  - b (row 0 NPN base GPIO out)
 * PC1  - c (row 1 NPN base GPIO out)
*/ 
//void gpio_debug_matrix_init()
//{
//    m_info.s = 0;
//   //PA0
//   REG(GPIO_Base_Addr) &= ~(3U << 0U); // clear
//   REG(GPIO_Base_Addr) |= (1U << 0U); // MODER GPOut
//   //PA1
//   REG(GPIO_Base_Addr) &= ~(3U << (1U * 2U)); // clear
//   REG(GPIO_Base_Addr) |= (1U << (1U * 2U)); // MODER GPOut
//   //PC0
//   REG(GPIO_Base_Addr + 0x800U) &= ~(3U << 0U); // clear
//   REG(GPIO_Base_Addr + 0x800U) |= (1U << 0U); // MODER GPOut
//   //PC1
//   //REG(GPIO_Base_Addr + 0x800U) &= ~(3U << (1U * 2U)); // clear
//   //REG(GPIO_Base_Addr + 0x800U) |= (1U << (1U * 2U)); // MODER GPOut
//}
//
//
//void gpio_debug_matrix_toggle()
//{
//    if (m_info.s == 0)
//    {
//        REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 16U);
//        REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 17U);
//        REG(GPIO_Base_Addr + 0x800U + 0x18U) |= (0x1U << 16U);
//    }
//    else if (m_info.s == 1)
//    {
//        REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 0U);
//        REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 1U);
//        REG(GPIO_Base_Addr + 0x800U + 0x18U) |= (0x1U << 16U);
//    }
//    else if (m_info.s == 2)
//    {
//        REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 0U);
//        REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 17U);
//        REG(GPIO_Base_Addr + 0x800U + 0x18U) |= (0x1U << 0U);
//    }
//    else if (m_info.s == 3)
//    {
//        REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 0U);
//        REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 1U);
//        REG(GPIO_Base_Addr + 0x800U + 0x18U) |= (0x1U << 0U);
//    }
//
//    m_info.s++;
//    if (m_info.s > 3) 
//    {
//        m_info.s = 0;
//    }
//}

//void gpio_debug_init(void)
//{
//   REG(GPIO_Base_Addr) &= ~(3U << 0U); // clear
//   REG(GPIO_Base_Addr) |= (1U << 0U); // MODER GPOut
//    
//   gpio_debug.set = 0;
//}
//
//void gpio_debug_toggle_pin(void)
//{
//    if (gpio_debug.set) // toggle off
//    {
//        REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 16U);
//        gpio_debug.set = 0;
//    } else // toggle on
//    {
//        REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 0U);
//        gpio_debug.set = 1;
//    }
//}


//void gpio_debug_matrix_toggle(uint8_t row, uint8_t column)
//{
//    // will hard code this for the test just to test the wiring,
//
//    switch(row)
//    {
//        case 0:
//            // toggle PA0 high
//  `          REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 16U);
//            break;
//        case 1:
//            // toggle PA1 high;
//            REG(GPIO_Base_Addr + 0x18U) |= (0x1U << 17U);
//            break;
//    }
//    
//    switch (column)
//    {
//        case 0:
//            // toggle PC0 high;
//            REG(GPIO_Base_Addr + 0x800U + 0x18U) |= (0x1U << 16U);
//            break;
//        case 1:
//            // toggle PC1 high;
//            REG(GPIO_Base_Addr + 0x800U + 0x18U) |= (0x1U << 17U);
//            break;
//    }
//}


