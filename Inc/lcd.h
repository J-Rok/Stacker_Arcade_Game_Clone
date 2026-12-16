/*
 * lcd.h
 *
 *  Created on: Oct 19, 2026
 *  	Authors: Jordan Reighter, Jaemin Hwang, Angel Valencia
 */

#ifndef LCD_H_
#define LCD_H_

#include "stm32l476_addr.h"

#define LCD_ADDR  0x27
#define LCD_RS    0x01
#define LCD_EN    0x04
#define LCD_BL    0x08

void configure_lcd_pins(void);
uint8_t check_lcd_config(void);
void lcd_cmd(uint8_t cmd);
void lcd_char(char c);
void init_lcd(void);
void lcd_clear(void);
void lcd_print_str(const char *s);
void lcd_print_int(int32_t n);

#endif /* LCD_H_ */
