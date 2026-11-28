#ifndef INCLUDE_FRAME_BUFFER_H
#define INCLUDE_FRAME_BUFFER_H

#include "drivers/type.h"

void fb_move(u16int x, u16int y);
void fb_set_color(u8int fg, u8int bg);
void fb_clear(void);
void fb_write_char(char c);
void fb_write_string(const char *str);
void fb_write_int(s32int num);
void fb_newline(void);
void fb_backspace(void);

#endif
