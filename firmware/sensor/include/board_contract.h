#pragma once
#include <stdint.h>
#include <stdbool.h>
/* Board-specific implementation must supply these functions. No guessed pins. */
typedef struct {
 bool (*usb_session_active)(void);
 bool (*oled_power)(bool);
 bool (*oled_lines)(const char lines[4][16]);
 bool (*rgb_write)(unsigned led,uint8_t r,uint8_t g,uint8_t b);
} nous_board_io_t;
