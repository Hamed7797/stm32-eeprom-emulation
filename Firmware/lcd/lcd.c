/*
 * Hamed Rahimi | STM32F103C8T6 Proteus LCD project
 * RS = PA0, E = PA1, D4 through D7 = PA2 through PA5, R/W = GND.
 */
#include "lcd.h"
#include "stm32f1xx_hal.h"

enum {
    LCD_CLEAR = 0x01,
    LCD_ENTRY_INCREMENT = 0x06,
    LCD_DISPLAY_CONTROL = 0x08,
    LCD_SHIFT_LEFT = 0x18,
    LCD_SHIFT_RIGHT = 0x1C,
    LCD_FUNCTION_4BIT = 0x20,
    LCD_FUNCTION_TWO_LINE = 0x08,
    LCD_CGRAM = 0x40,
    LCD_DDRAM = 0x80,
    LCD_FLAG_DISPLAY = 0x04,
    LCD_FLAG_CURSOR = 0x02,
    LCD_FLAG_BLINK = 0x01
};

static const uint16_t data_pins[] = {
    GPIO_PIN_2, GPIO_PIN_3, GPIO_PIN_4, GPIO_PIN_5
};
static uint8_t columns = 16;
static uint8_t rows = 2;
static uint8_t column;
static uint8_t row;
static uint8_t flags;

static void send_nibble(uint8_t nibble)
{
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);
    for (unsigned bit = 0; bit < 4; ++bit) {
        GPIO_PinState level = (nibble & (1u << bit)) ? GPIO_PIN_SET : GPIO_PIN_RESET;
        HAL_GPIO_WritePin(GPIOA, data_pins[bit], level);
    }

    /* Use the HAL tick for conservative timing in the Proteus demo. */
    HAL_Delay(1);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);
}

static void send_byte(uint8_t value, GPIO_PinState register_select)
{
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, register_select);
    send_nibble(value >> 4);
    send_nibble(value & 0x0F);
    HAL_Delay(1);
}

static void command(uint8_t value)
{
    send_byte(value, GPIO_PIN_RESET);
}

static void update_flags(uint8_t mask, uint8_t enabled)
{
    if (enabled) {
        flags |= mask;
    } else {
        flags &= (uint8_t)~mask;
    }
    command(LCD_DISPLAY_CONTROL | flags);
}

void lcd_init(uint8_t cols, uint8_t height)
{
    columns = cols ? cols : 16;
    rows = (height >= 1 && height <= 4) ? height : 2;
    flags = 0;

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0 | GPIO_PIN_1, GPIO_PIN_RESET);
    HAL_Delay(50);

    send_nibble(3);
    HAL_Delay(5);
    send_nibble(3);
    send_nibble(3);
    send_nibble(2);

    uint8_t function = LCD_FUNCTION_4BIT;
    if (rows > 1) {
        function |= LCD_FUNCTION_TWO_LINE;
    }
    command(function);
    command(LCD_DISPLAY_CONTROL);
    lcd_clear();
    command(LCD_ENTRY_INCREMENT);
    lcd_display_on();
}

void lcd_clear(void)
{
    command(LCD_CLEAR);
    HAL_Delay(3);
    column = 0;
    row = 0;
}

void lcd_set_cursor(uint8_t col, uint8_t line)
{
    const uint8_t offsets[] = {0, 0x40, columns, (uint8_t)(0x40 + columns)};
    column = (col < columns) ? col : 0;
    row = (line < rows) ? line : 0;
    command((uint8_t)(LCD_DDRAM | (offsets[row] + column)));
}

static void next_row(void)
{
    lcd_set_cursor(0, (uint8_t)((row + 1u) % rows));
}

void lcd_puts_current(const char *text)
{
    if (!text) {
        return;
    }
    while (*text) {
        char ch = *text++;
        if (ch == '\n') {
            next_row();
        } else if (ch == '\r') {
            lcd_set_cursor(0, row);
        } else {
            if (column == columns) {
                next_row();
            }
            send_byte((uint8_t)ch, GPIO_PIN_SET);
            ++column;
        }
    }
}

void lcd_puts(uint8_t col, uint8_t line, const char *text)
{
    lcd_set_cursor(col, line);
    lcd_puts_current(text);
}

void lcd_display_on(void) { update_flags(LCD_FLAG_DISPLAY, 1); }
void lcd_display_off(void) { update_flags(LCD_FLAG_DISPLAY, 0); }
void lcd_blink_on(void) { update_flags(LCD_FLAG_BLINK, 1); }
void lcd_blink_off(void) { update_flags(LCD_FLAG_BLINK, 0); }
void lcd_cursor_on(void) { update_flags(LCD_FLAG_CURSOR, 1); }
void lcd_cursor_off(void) { update_flags(LCD_FLAG_CURSOR, 0); }
void lcd_scroll_left(void) { command(LCD_SHIFT_LEFT); }
void lcd_scroll_right(void) { command(LCD_SHIFT_RIGHT); }

void lcd_create_char(uint8_t location, const uint8_t *pixels)
{
    if (!pixels) {
        return;
    }
    uint8_t saved_column = column;
    uint8_t saved_row = row;
    command((uint8_t)(LCD_CGRAM | ((location & 7u) << 3)));
    for (unsigned i = 0; i < 8; ++i) {
        send_byte(pixels[i] & 0x1F, GPIO_PIN_SET);
    }
    if (saved_column == columns) {
        next_row();
    } else {
        lcd_set_cursor(saved_column, saved_row);
    }
}

void lcd_put_custom_char(uint8_t col, uint8_t line, uint8_t location)
{
    lcd_set_cursor(col, line);
    send_byte(location & 7u, GPIO_PIN_SET);
    ++column;
}
