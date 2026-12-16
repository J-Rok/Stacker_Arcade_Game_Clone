/*
 * delay.c
 *
 *  Created on: Oct 31, 2026
 *      Author: Jordan Reighter, Jaemin Hwang, Angel Valencia
 */

#include "delay.h"

volatile uint32_t time_delay = 0;
static uint32_t clock_frequency = 4000000;

void configure_delay(){
	SYSTICK->LOAD = (clock_frequency/1000) - 1; // Interrupts program every 1ms
	SYSTICK->VAL = 0;
	SYSTICK->CTRL |= SYSTICK_CTRL_CLKSOURCE;
	SYSTICK->CTRL |= SYSTICK_CTRL_TICKINT;
	SYSTICK->CTRL |= SYSTICK_CTRL_ENABLE;		// Enables Interrupt
}

void SysTick_Handler(void) {
	time_delay++;
}

void delay(uint32_t ms) {
	uint32_t start = time_delay;
	while((time_delay - start) < ms);
}
