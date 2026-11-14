#ifndef _GPIO_
#define _GPIO_

#include <stdint.h>

/* GPIO Driver
 * 
 * 
*/

//===========================================================================
// GPIO Pin info (HAL)
#define GPIO_Base 0x48000000U
#define GPIO_Bank_Size 0x400U

// gpio register map
typedef struct 
{
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFLR;
    volatile uint32_t AFHR;
    volatile uint32_t BRR;
} GPIO_Type;

typedef enum
{
    INPUT,
    OUTPUT,
    ALT_FUNC,
    ANALOG
} GPIO_Mode;

// defining gpio 
#define GPIO(bank)              ((GPIO_Type*) ((GPIO_Base_Addr) + ((GPIO_Bank_Size) * (bank))))
#define GPIO_BANK(pin_info)     ((uint8_t)((pin_info) >> 4U))
#define GPIO_PIN(pin_info)      ((uint8_t)((pin_info) & 0xFU))

// the pin info contains data of GPIO port & pin number
// bits 7:4 - gpio port     | A = 0, F = 6
// bits 3:0 - pin number    | 0 to 15
// COLUMNS:
#define MATRIX_C0 (uint8_t)((3U << 4U) | (2U))
#define MATRIX_C1 (uint8_t)((2U << 4U) | (12U))
#define MATRIX_C2 (uint8_t)((2U << 4U) | (11U))
#define MATRIX_C3 (uint8_t)((2U << 4U) | (10U))
// ROWS:
#define MATRIX_RA (uint8_t)(0U)
#define MATRIX_RB (uint8_t)(1U)
#define MATRIX_RC (uint8_t)(4U)
#define MATRIX_RD (uint8_t)((1U << 4U))
#define MATRIX_RE (uint8_t)((2U << 4U) | (1U))
#define MATRIX_RF (uint8_t)((2U << 4U))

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

void gpio_init(uint8_t pin_info, GPIO_Mode mode);

//typedef enum
//{
//    C0 = MATRIX_C0,
//    C1 = MATRIX_C1,
//    C2 = MATRIX_C2,
//    C3 = MATRIX_C3
//} Matrix_Rows;
//
//typedef enum
//{
//    RA = MATRIX_RA,
//    RB = MATRIX_RB,
//    RC = MATRIX_RC,
//    RD = MATRIX_RD,
//    RE = MATRIX_RE,
//    RF = MATRIX_RF

//} Matrix_Columns;
//===========================================================================
// LED matrix GPIO drivers

// ! columns take 0 as low and 1 as high
#define MATRIX_POSITION(row, c_0, c_1, c_2, c_3) ((uint8_t)((row) << 4U) | ( \
            ((c_0) & 1U) | (((c_1) & 1U) << 1U) | (((c_2) & 1U) << 2U) | (((c_3) & 1U) << 3U)))

// need a matrix_position from ((uint8)row, (uint8)column)
#define MATRIX_ROW_DATA(row, columns) ((uint8_t)((row) << 4U) |((columns) & 0xFU))

// Matrix Row & Position getter macros.
#define MATRIX_ROW(position) ((uint8_t)(position >> 4))
#define MATRIX_COLUMN(position) ((uint8_t)(position & 0xFU))

// initializes the GPIOs of LED matrix
void led_init(void);


/* Toggles passed rows on passed column of the matrix
 * - bits 0:3 - row data
 * - bits 4:7 - column data
*/
void led_toggle_row(uint8_t row_data);


void led_clear_row(uint8_t row_data);


// LED matrix GPIO DEBUG AND EXPERIMENT: (2x1 matrix)
//==========================================================

//static struct {
//    int s;
//} m_info;
/* Initializes GPIO pins for 2x1 matrix debug:
 * PA0  - a (column 0) GPIO out
 * PA1  - b (column 1) GPIO out
 * PC0  - b (row 0 NPN base GPIO out)
 * PC1  - c (row 1 NPN base GPIO out)
*/ 
//void gpio_debug_matrix_init();

//void gpio_debug_matrix_toggle();

// Basic GPIO Debug (LED blink:)
//==========================================================
//static struct
//{
//    volatile uint8_t set;
//} gpio_debug;

/* Sets up debug pin (PA0) as GPIO out to blink test LED
*/ 
//void gpio_debug_init(void);

/* Toggles GPIO PA0 high or low depending on current state
*/ 
//void gpio_debug_toggle_pin(void);

#endif
