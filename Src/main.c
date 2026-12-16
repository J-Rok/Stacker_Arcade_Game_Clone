/*
 * main.c
 *
 *  Created on: Oct 17, 2026
 *      Authors: Jordan Reighter, Jaemin Hwang, Angel Valencia
 */

#include "led_matrix.h"
#include "lcd.h"
#include "game_logic.h"
#include "delay.h"
#include "debug.h"

GAME_VARS stacker_v;

int main(void)
{
	// Initialize game variables
	stacker_v.lives = 3;
	stacker_v.level = 1;
	stacker_v.speed_boost = 0;
	stacker_v.platform  = health(stacker_v.lives);
	stacker_v.row = 8;
	stacker_v.time = ((1 / BASE_SHIFT_SPEED) * 1000);
	stacker_v.direction = LEFT;
	stacker_v.game_over = FALSE;
	stacker_v.game_start = FALSE;
	stacker_v.update_lcd = FALSE;
	stacker_v.speed_increase = 0.05;

	// Configure peripheral pins and delay
	configure_matrix_pins();
	configure_lcd_pins();
	configure_delay();
	configure_button();
	configure_adc();
	configure_fpu();
	configure_debug_pins();
	configure_start_up();
	configure_EXTI();

	check_configs();

	init_lcd();
	init_matrix();

	uint8_t temp = 3; // Forces lcd to print the speed at startup

	lcd_clear();

	while(!stacker_v.game_start) {
		stacker_v.speed_boost = ((read_ADC() * 128u) / 255u);	// Scale 8-bit reading (0-255) to 0-128

		// Only redraw when the value moves by 2 or more, so ADC noise doesn't flood the lcd
		int diff = (int)stacker_v.speed_boost - (int)temp;
		if (diff >= 2 || diff <= -2) {
			if (stacker_v.speed_boost < 10) {
				stacker_v.speed_boost = 0;
			}

			if (stacker_v.speed_boost > 85) {
				stacker_v.speed_boost = 85;
			}

			lcd_cmd(0x80);					// Cursor to line 1, column 0
			lcd_print_str("Speed: ");
			lcd_print_int(stacker_v.speed_boost);
			lcd_print_str("   ");			// Overwrite leftover digits
		}
	}

	stacker_v.time -= ((stacker_v.speed_boost / 100.0f) * stacker_v.time);

	lcd_clear();
	lcd_print_str("Level: ");
	lcd_print_int(stacker_v.level);

	transmit_data_matrix((stacker_v.row << 8) | stacker_v.platform);

	while(!stacker_v.game_over) {
		move_platform();

		stacker_v.direction = hit_boundary(stacker_v.lives, stacker_v.platform, stacker_v.direction);
		transmit_data_matrix((stacker_v.row << 8) | stacker_v.platform);

		// Update lcd after every button press
		if (stacker_v.update_lcd) {
			stacker_v.update_lcd = FALSE;
			lcd_clear();
			lcd_print_str("Level: ");
			lcd_print_int(stacker_v.level);
		}

		toggle_debug();
		delay(stacker_v.time);
	}


	lcd_clear();

	// Checks if win conditions are met
	if (stacker_v.lives == 0) {
		lcd_print_str("You Lose!!");
	}
	else {
		lcd_print_str("You Win!!");
	}

	return 0;
}
