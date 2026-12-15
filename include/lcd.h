#pragma once

#include "board.h"

#define LCD_COLS 16u
#define LCD_ROWS 2u

#define LCD_RS (1u << 0)
#define LCD_EN (1u << 2)
#define LCD_BACKLIGHT (1u << 3)

int lcd_init(void);
int lcd_write_string(const char *str);
int lcd_first_line(void);
int lcd_next_line(void);
