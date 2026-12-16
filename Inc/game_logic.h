/*
 * game_logic.h
 *
 *  Created on: Oct 27, 2026
 *      Author: Jordan Reighter, Jaemin Hwang, Angel Valencia
 */

#ifndef GAME_LOGIC_H_
#define GAME_LOGIC_H_

#include "stm32l476_addr.h"

#define LEFT 1
#define RIGHT 0

#define TRUE 1
#define FALSE 0

#define BASE_SHIFT_SPEED 2.86

typedef struct {
	uint8_t lives;
	uint8_t platform;
	uint8_t level;
	uint8_t prev_platform;
	uint8_t speed_boost;
	uint16_t row;
	uint32_t time;
	_Bool direction;
	_Bool game_over;
	_Bool game_start;
	_Bool update_lcd;
	float speed_increase;
}GAME_VARS;

extern GAME_VARS stacker_v;

void configure_fpu(void);
void configure_EXTI(void);
void configure_button(void);
void configure_adc(void);
void configure_start_up(void);
void turn_on_startup(void);
void turn_off_startup(void);
void check_configs(void);
uint16_t read_ADC(void);
void shift_platform_left(void);
void shift_platform_right(void);
void move_platform(void);
uint8_t health(uint8_t life);
_Bool hit_boundary(uint8_t life, uint8_t platform, _Bool direction);
_Bool is_power_of_two(uint8_t num);
void check_stack(void);
void EXTI0_IRQHandler(void);

#endif /* GAME_LOGIC_H_ */
