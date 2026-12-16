/*
 * lcd.c
 *
 *  Created on: Oct 19, 2026
 *  	Authors: Jordan Reighter, Jaemin Hwang, Angel Valencia
 */

#include "lcd.h"
#include "delay.h"

void configure_lcd_pins() {
	RCC->CR |= RCC_CR_HSION;				// Enables the HSI clock at 16Mhz
	while (!(RCC->CR & RCC_CR_HSIRDY));		// Halts program to set up while HSI clock is not set

	// Links I2C1 to the 16Mhz HSI clock for communication
	RCC->CCIPR |= RCC_CCIPR_I2C1SEL_HSI16;

	// Enables GPIOB and I2C1 clocks
	RCC->APB1ENR1 |= RCC_APB1ENR1_I2C1EN;
	RCC->AHB2ENR |=  RCC_AHB2ENR_GPIOBEN;

	// Configures GPIO pins for SDA and SCL
	GPIOB->MODER &= ~(0b11 << (8*2));
	GPIOB->MODER |= GPIO_MODER_AF_8;
	GPIOB->MODER &= ~(0b11 << (9*2));
	GPIOB->MODER |= GPIO_MODER_AF_9;

	// Sets GPIOB pins 8 and 9 to open-drain
	GPIOB->OTYPER |= GPIO_OTYPER_OD_8;
	GPIOB->OTYPER |= GPIO_OTYPER_OD_9;

	// Set GPIO pins 8 and 9 to pull-up
	GPIOB->PUPDR |= GPIO_PUPDR_UP_8;
	GPIOB->PUPDR |= GPIO_PUPDR_UP_9;

	// Sets the alternate function registers for pin 8 and 9 so that the stm32 device knows to use I2C
	GPIOB->AFRH |= GPIO_AFRH_AF4_8;
	GPIOB->AFRH |= GPIO_AFRH_AF4_9;

	I2C1->TIMINGR |= 0x30420F13UL;		// Loads timing register with the values for clock prescaler, data setup, data hold, and SCL high and low times.
	I2C1->CR1 |= I2C_CR1_PE; 			// Enables I2C1 in control register

}

uint8_t check_lcd_config() {
	if (!(RCC->CR & RCC_CR_HSION))
		return 0;

	if (!(RCC->CCIPR & RCC_CCIPR_I2C1SEL_HSI16))
		return 0;

	if (!(RCC->APB1ENR1 & RCC_APB1ENR1_I2C1EN) || !(RCC->AHB2ENR & RCC_AHB2ENR_GPIOBEN))
		return 0;

	if (!(GPIOB->MODER & GPIO_MODER_AF_8) || !(GPIOB->MODER & GPIO_MODER_AF_9))
		return 0;

	if (!(GPIOB->OTYPER & GPIO_OTYPER_OD_8) || !(GPIOB->OTYPER & GPIO_OTYPER_OD_9))
		return 0;

	if (!(GPIOB->PUPDR & GPIO_PUPDR_UP_8) || !(GPIOB->PUPDR & GPIO_PUPDR_UP_9))
		return 0;

	if (!(GPIOB->AFRH & GPIO_AFRH_AF4_8) || !(GPIOB->AFRH & GPIO_AFRH_AF4_9))
		return 0;

	if (!(I2C1->TIMINGR & 0x30420F13UL))
		return 0;

	if (!(I2C1->CR1 & I2C_CR1_PE))
		return 0;

	return 1;
}

// Sends data over I2C
static int transmit_lcd_data(uint8_t addr, const uint8_t *data, uint8_t len) {
	I2C1->CR2 |= (addr << 1);					// Loads address of lcd into control register
	I2C1->CR2 |= (len << I2C_CR2_NBYTES_POS); 	// Loads the number of bytes that will be sent
	I2C1->CR2 |= I2C_CR2_AUTOEND;				// Once number of bytes is sent it automatically ends communication
	I2C1->CR2 |= I2C_CR2_START;					// Start condition to begin communication with lcd

	for (uint8_t i = 0; i < len; i++) {
		while(!(I2C1->ISR & (I2C_ISR_TXIS | I2C_ISR_NACKF))); // Halts while transmission and not acknowledge flag are sent.
		I2C1->TXDR = data[i];								 // Loads data in transmission register
	}

	return 1;
}

static void lcd_nibble(uint8_t nib, uint8_t rs)
{
    uint8_t d = (nib << 4) | LCD_BL | (rs ? LCD_RS : 0);
    uint8_t buf[2] = { d | LCD_EN, d };   // E high, then E low
    transmit_lcd_data(LCD_ADDR, buf, 2);  // PCF8574 outputs each byte in turn
}

// Sends data to lcd
static void lcd_send(uint8_t val, uint8_t rs)
{
    lcd_nibble(val >> 4, rs);
    lcd_nibble(val & 0x0F, rs);
}

void lcd_cmd(uint8_t cmd)  { lcd_send(cmd, 0); }
void lcd_char(char c)      { lcd_send(c, 1); }

// Initializes settings for lcd screen
void init_lcd() {
		configure_delay();

		delay(40);              // LCD needs > 40 ms after power-up

	    // Wake up sequence to force 8 bit mode three times, then switch to 4-bit
	    lcd_nibble(0x3, 0);
	    delay(5);
	    lcd_nibble(0x3, 0);
	    delay(5);
	    lcd_nibble(0x3, 0);
	    delay(5);
	    lcd_nibble(0x2, 0);
	    delay(5);   			// now in 4 bit mode

	    lcd_cmd(0x28);  		// 4 bit, 2 lines, 5x8 font
	    lcd_cmd(0x08);  		// display off
	    lcd_cmd(0x01);  		// clear
	    delay(5);     			// clear takes ~1.5 ms
	    lcd_cmd(0x06);  		// cursor moves right after each character
	    lcd_cmd(0x0C);  		// display on, cursor off
}

// Clears lcd screen
void lcd_clear() {
	lcd_cmd(0x1); // Clears screen
	delay(3);
	lcd_cmd(0x80); // Resets cursor
}

// Function to print a string to lcd screen
void lcd_print_str(const char *s)
{
    while (*s) lcd_char(*s++);
}

// Function to print integers to lcd screen
void lcd_print_int(int32_t n)
{
    char buf[11];       // max 10 digits for a 32-bit value
    uint8_t i = 0;
    uint32_t mag;

    if (n < 0) {
        lcd_char('-');
        mag = (uint32_t)(-(n + 1)) + 1;   // safe for INT32_MIN
    } else {
        mag = (uint32_t)n;
    }

    do {
        buf[i++] = '0' + (mag % 10);
        mag /= 10;
    } while (mag);

    while (i) lcd_char(buf[--i]);   // digits were stored in reverse
}
