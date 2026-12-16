/*
 * debug.c
 *
 *  Created on: Nov 24, 2026
 *      Author: jdrei
 */

#include "debug.h"

void configure_debug_pins() {
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;

	GPIOB->MODER &= ~(0b11 << (1*2));
	GPIOB->MODER |= GPIO_MODER_OUT_1;

	GPIOB->MODER &= ~(0b11 << (15*2));
	GPIOB->MODER |= GPIO_MODER_OUT_15;
}

void toggle_debug() {
	GPIOB->ODR ^= (0b1 << 1);
}

void toggle_debug_1() {
	GPIOB->ODR ^= GPIO_ODR_15;
}
