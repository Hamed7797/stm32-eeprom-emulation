/*
 * Hamed Rahimi | STM32F103C8T6 Proteus LCD project
 * Four-bit, write-only character LCD driver.
 */
#ifndef LCDCHAR_H
#define LCDCHAR_H

#include <stdint.h>

void lcd_init(uint8_t cols, uint8_t rows);
void lcd_clear(void);
void lcd_puts(uint8_t col, uint8_t row, const char *text);

void lcd_display_on(void);
void lcd_display_off(void);
void lcd_blink_on(void);
void lcd_blink_off(void);
void lcd_cursor_on(void);
void lcd_cursor_off(void);
void lcd_scroll_left(void);
void lcd_scroll_right(void);
void lcd_set_cursor(uint8_t col, uint8_t row);
void lcd_create_char(uint8_t location, const uint8_t *pixels);
void lcd_put_custom_char(uint8_t col, uint8_t row, uint8_t location);
void lcd_puts_current(const char *text);

#endif
