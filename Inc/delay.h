/*
 * delay.h
 *
 *  Created on: Oct 31, 2026
 *      Author: Jordan Reighter, Jaemin Hwang, Angel Valencia
 */

#ifndef DELAY_H_
#define DELAY_H_

#include "stm32l476_addr.h"

extern volatile uint32_t time_delay;

void configure_delay(void);
void SysTick_Handler(void);
void delay(uint32_t ms);

#endif /* DELAY_H_ */
