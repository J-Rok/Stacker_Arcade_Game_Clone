/*
 * led_matrix.h
 *
 *  Created on: Oct 17, 2026
 *      Authors: Jordan Reighter, Jaemin Hwang, Angel Valencia
 */

#ifndef LED_MATRIX_H_
#define LED_MATRIX_H_

#include "stm32l476_addr.h"

void configure_matrix_pins(void);
uint8_t check_matrix_config(void);
void transmit_data_matrix(uint16_t data);
void init_matrix(void);

#endif /* LED_MATRIX_H_ */
