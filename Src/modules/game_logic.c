/*
 * game_logic.c
 *
 *  Created on: Oct 27, 2026
 *      Author: Jordan Reighter, Jaemin Hwang, Angel Valencia
 */

#include "game_logic.h"
#include "delay.h"
#include "lcd.h"
#include "led_matrix.h"
#include "debug.h"

void configure_fpu() {
	CAPCR |= FPUEN;
}

// Configure button interrupt
void configure_EXTI() {
	// Enables SYSCFG clock
	RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

	// Connects source input of EXTI0 to PA0
	SYSCFG->EXTICR1 |= SYSCFG_EXTICR1_PA0;

	// Demasks the interrupt request on line 0
	EXTI->IMR1 |= EXTI_IMR1_0;

	// Sets interrupt to start on rising edge
	EXTI->RTSR1 |= EXTI_RTSR1_0;

	// Activates EXTI0 in NVIC
	NVIC->ISER0 |= NVIC_ISER0_EXTI0;
}

// Configure button at PA0 to input
void configure_button() {
	// Enables clock for GPIOA
	RCC->AHB2ENR |=  RCC_AHB2ENR_GPIOAEN;

	// Configures GPIOA pin 0 to input
	GPIOA->MODER &= ~(0b11 << 0);
	GPIOA->MODER |= GPIO_MODER_IN_0;
}
// Configures ADC at PA1
void configure_adc() {
	// Turn PLLSAI1 off and wait until it has actually stopped before configuring it
	RCC->CR &= ~RCC_CR_PLLSAI1ON;
	while(RCC->CR & RCC_CR_PLLSAI1RDY);

	// PLL source = MSI, M = /8 (shared with main PLL, which is off)
	RCC->PLLCFGR &= ~((0b11UL << 0) | (0b111UL << 4));
	RCC->PLLCFGR |= RCC_PLLCFGR_PLLSRC_MSI;
	RCC->PLLCFGR |= RCC_PLLCFGR_PLLM8;

	// N = x8, R = /8, enable R output (PLLSAI1R feeds the ADC)
	RCC->PLLSAI1CFGR &= ~((0b1111111UL << 8) | (0b11UL << 25));
	RCC->PLLSAI1CFGR |= RCC_PLLSAI1CFGR_PLLSAI1N8;
	RCC->PLLSAI1CFGR |= RCC_PLLSAI1CFGR_PLLSAI1R8;
	RCC->PLLSAI1CFGR |= RCC_PLLSAI1CFGR_PLLSAI1EN;

	// Turn PLLSAI1 on and wait for lock
	RCC->CR |= RCC_CR_PLLSAI1ON;
	while(!(RCC->CR & RCC_CR_PLLSAI1RDY));

	// ADC kernel clock = PLLSAI1R
	RCC->CCIPR &= ~(0b11UL << 28);
	RCC->CCIPR |= RCC_CCPIR_ADCSEL_PLLSAI1;

	// Enables Clocks for ADC and GPIOA
	RCC->AHB2ENR |= RCC_AHB2ENR_ADCEN;
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

	// PA1 analog mode, connect to ADC
	GPIOA->MODER |= GPIO_MODER_ANALOG_1;
	GPIOA->ASCR |= GPIO_ASCR_ASCR1;

	// Make ADC clock asynchronous from HCLK
	ADC_COMMON_CCR |= ADC_CCR_CKMODE_HCLK_ASYNCH;

	// Pre-scales ADC clock by dividing by 256.
	ADC_COMMON_CCR |= ADC_CCR_PRESC_ADCCLK_DIV256;

	// Exit deep power-down, enable voltage regulator
	ADC1->CR &= ~ADC_CR_DEEPPWD;
	ADC1->CR |= ADC_CR_ADVREGEN;
	delay(1);

	// Calibrate (single-ended)
	ADC1->CR |= ADC_CR_ADCCAL;
	while(ADC1->CR & ADC_CR_ADCCAL);

	// Enable ADC (write 1 to clear ISR flags)
	ADC1->ISR = ADC_ISR_ADRDY;
	ADC1->CR |= ADC_CR_ADCEN;
	while(!(ADC1->ISR & ADC_ISR_ADRDY));
	ADC1->ISR = ADC_ISR_ADRDY;

	// 8-bit resolution
	ADC1->CFGR &= ~ADC_CFGR_RES_MASK;
	ADC1->CFGR |= ADC_CFGR_RES_8_BIT;

	// Sampling rate at 640.5 cycles/sample
	ADC1->SMPR1 &= ~ADC_SMPR1_SMP6_MASK;
	ADC1->SMPR1 |= ADC_SMPR1_SMP6;

	// One conversion in sequence: channel 6 (PA1)
	ADC1->SQR1 &= ~(ADC_SQR1_L_MASK | ADC_SQR1_SQ1_MASK);
	ADC1->SQR1 |= ADC_SQR1_SQ1_CH6;
}

void configure_start_up() {
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;

	GPIOB->MODER &= ~(0b11UL << (14*2));
	GPIOB->MODER |= GPIO_MODER_OUT_14;
}

void turn_on_startup() {
	GPIOB->ODR |= GPIO_ODR_14;
}

void turn_off_startup() {
	GPIOB->ODR &= ~GPIO_ODR_14;
}

void check_configs() {
	if (check_matrix_config() & check_lcd_config()){
		turn_on_startup();
	}
	else {
		turn_off_startup();
	}
}

// Function to read the value in ADC data register
uint16_t read_ADC(void) {
	ADC1->CR |= ADC_CR_ADSTART;		  // Starts ADC conversion
	while(!(ADC1->ISR & ADC_ISR_EOC)); // Halts program while ADC conversion is active
	return ADC1->DR;
}

// Function to shift platform left
void shift_platform_left() {
	stacker_v.platform = (stacker_v.platform << 1);
}

// function to shift platform right
void shift_platform_right() {
	stacker_v.platform = (stacker_v.platform >> 1);
}

// Function to determine which direction to shift platform
void move_platform() {
	if (stacker_v.direction == LEFT) {
		shift_platform_left();
	}
	else {
		shift_platform_right();
	}
}

// Function to set the amount of lives platform has
uint8_t health(uint8_t life) {
	switch (life) {
	case 1:
		return 0b00010000;
		break;
	case 2:
		return 0b00110000;
		break;
	case 3:
		return 0b00111000;
		break;
	default:
		return 0b00000000;
		break;
	}
}

// Function to check if the platform hit a boundary
_Bool hit_boundary(uint8_t life, uint8_t platform, _Bool direction) {
	switch (life) {
	case 1:
		if(platform == 0b10000000){
			return RIGHT;
			break;
		}
		else if (platform == 0b00000001) {
			return LEFT;
			break;
		}
		else {
			return direction;
			break;
		}
	case 2:
		if (platform == 0b11000000) {
			return RIGHT;
			break;
		}
		else if (platform == 0b00000011) {
			return LEFT;
			break;
		}
		else {
			return direction;
			break;
		}
	case 3:
		if (platform == 0b11100000) {
			return RIGHT;
			break;
		}
		else if (platform == 0b00000111) {
			return LEFT;
			break;
		}
		else {
			return direction;
			break;
		}
	default:
		return direction;
		break;
	}
}

// Function that returns true if num is a power of 2
_Bool is_power_of_two(uint8_t num) {
	uint8_t powers[] = {1, 2, 4, 8, 16, 32, 64, 128};

	for (uint8_t i = 0; i < 8; i++) {
		if (num == powers[i]) {
			return TRUE;
		}
	}

	return FALSE;
}

// Checks the previous row to see if platform is aligned.
void check_stack() {
	if ((stacker_v.platform & stacker_v.prev_platform) == 0) {
		stacker_v.lives = 0;
	}
	else if ((stacker_v.platform & stacker_v.prev_platform) != stacker_v.platform) {
		if (is_power_of_two(stacker_v.prev_platform & stacker_v.platform) && stacker_v.lives > 2) {
			stacker_v.lives -= 2;
		}
		else {
			stacker_v.lives--;
		}
	}

	stacker_v.prev_platform = stacker_v.platform & stacker_v.prev_platform;
	transmit_data_matrix((stacker_v.row << 8) | stacker_v.prev_platform);
	stacker_v.platform = health(stacker_v.lives);
}

void EXTI0_IRQHandler() {
	static uint32_t debounce_t = 0;
	// Checks pending register to see if interrupt was initiated
	if(EXTI->PR1 & EXTI_PR1_0) {
		EXTI->PR1 = EXTI_PR1_0;
		toggle_debug_1();

		// Debounces button.
		if((GPIOA->IDR & GPIO_IDR_0) && ((time_delay - debounce_t) < 150)) {
			debounce_t = time_delay;
			return;
		}

		if (!stacker_v.game_start) {
			stacker_v.game_start = TRUE;
			return;
		}

		if (stacker_v.level > 1) {
			check_stack();
		}
		else {
			stacker_v.prev_platform = stacker_v.platform;
		}

		// Checks to see if platform has reached the top
		if (stacker_v.row > 0) {
			stacker_v.row--;
			stacker_v.time -= stacker_v.time * stacker_v.speed_increase;
			stacker_v.level++;
		}

		// Decreases lives when platform passes level 3 to 2 lives if it still has 3 lives.
		if (stacker_v.level > 3 && stacker_v.lives == 3){
			stacker_v.lives--;
			stacker_v.platform = health(stacker_v.lives);
		}

		// Decreases lives when platform passes level 6 and still has 2 lives.
		if (stacker_v.level > 6 && stacker_v.lives == 2) {
			stacker_v.lives--;
			stacker_v.platform = health(stacker_v.lives);
		}

		// Checks to see if game over conditions are met and sets flag to see if lcd needs to be updated.
		if (stacker_v.lives == 0 || stacker_v.row == 0) {
			stacker_v.game_over = TRUE;
		}
		else {
			stacker_v.update_lcd = TRUE;
		}
	}
}
