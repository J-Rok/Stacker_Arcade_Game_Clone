/*
 * led_matrix.c
 *
 *  Created on: Oct 17, 2026
 *      Authors: Jordan Reighter, Jaemin Hwang, Angel Valencia
 */

#include "led_matrix.h"

void configure_matrix_pins() {
	// Configure clocks for SPI and GPIOA
	RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

	// Configure GPIO pin for SCLK
	GPIOA->MODER &= ~(0b11 << (5*2));
	GPIOA->MODER |= GPIO_MODER_AF_5;
	GPIOA->AFRL &= ~(0b1111 << (5*4));
	GPIOA->AFRL |= GPIO_AFRL_AF5_5;

	// Configure GPIO pin for MOSI
	GPIOA->MODER &= ~(0b11 << (7*2));
	GPIOA->MODER |=  GPIO_MODER_AF_7;
	GPIOA->AFRL &= ~(0b1111 << (7*4));
	GPIOA->AFRL |= GPIO_AFRL_AF5_7;

	// Configure GPIO pin for CS
	GPIOA->MODER &= ~(0b11 << (6*2));
	GPIOA->MODER |= GPIO_MODER_OUT_6;
	GPIOA->ODR |= GPIO_ODR_6;

	// Configure SPI
	SPI1->CR1 |= SPI_CR1_BR;
	SPI1->CR1 |= SPI_CR1_MSTR;
	SPI1->CR1 |= SPI_CR1_SSM;
	SPI1->CR1 |= SPI_CR1_SSI;
	SPI1->CR2 |= SPI_CR2_DS;
	SPI1->CR1 |= SPI_CR1_SPE;
}

void transmit_data_matrix(uint16_t data) {
	GPIOA->ODR &= ~GPIO_ODR_6; 			// Begins transmission by setting load line to low
	while(!(SPI1->SR & SPI_SR_TXE)); 	// Halts while transmission is active
	SPI1->DR = data;					// Loads data for transmission
	while(!(SPI1->SR & SPI_SR_TXE));
	while(SPI1->SR & SPI_SR_BSY); 		// Halts program if status register is busy
	GPIOA->ODR |= GPIO_ODR_6;			// Ends transmission by setting load back to high
}

void init_matrix() {
	// Initialize settings for led matrix
	uint16_t init_data[5] = {0x0F00, 0x0900, 0x0B07, 0x0A04, 0x0000};
	for (int i = 0; i < 5; i++) {
		transmit_data_matrix(init_data[i]);
	}

	// Sets all leds to 0
	for (uint16_t i = 1; i <= 8; i++ ) {
		transmit_data_matrix(i << 8);
	}
	transmit_data_matrix(0x0C01);
}
