#include "drivers/frame_buffer.h"
#include "drivers/io.h"

#define FB_ADDRESS      0x000B8000
#define FB_WIDTH        80
#define FB_HEIGHT       25
#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT    0x3D5
#define FB_HIGH_BYTE    14
#define FB_LOW_BYTE     15

static u16int *fb = (u16int *)FB_ADDRESS;
static u16int cursor_x = 0;
static u16int cursor_y = 0;
static u8int current_color = (BLACK << 4) | WHITE;

static void fb_update_cursor(void) {
    u16int pos = cursor_y * FB_WIDTH + cursor_x;
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE);
    outb(FB_DATA_PORT, (pos >> 8) & 0x00FF);
    outb(FB_COMMAND_PORT, FB_LOW_BYTE);
    outb(FB_DATA_PORT, pos & 0x00FF);
}

static void fb_scroll(void) {
    if (cursor_y < FB_HEIGHT) return;
    u16int blank = (' ' | (current_color << 8));
    for (u16int i = 0; i < (FB_HEIGHT - 1) * FB_WIDTH; i++) {
        fb[i] = fb[i + FB_WIDTH];
    }
    for (u16int i = (FB_HEIGHT - 1) * FB_WIDTH; i < FB_HEIGHT * FB_WIDTH; i++) {
        fb[i] = blank;
    }
    cursor_y = FB_HEIGHT - 1;
}

void fb_move(u16int x, u16int y) {
    if (x < FB_WIDTH && y < FB_HEIGHT) {
        cursor_x = x;
        cursor_y = y;
        fb_update_cursor();
    }
}

void fb_set_color(u8int fg, u8int bg) {
    current_color = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

void fb_clear(void) {
    u16int blank = (' ' | (current_color << 8));
    for (u16int i = 0; i < FB_WIDTH * FB_HEIGHT; i++) {
        fb[i] = blank;
    }
    fb_move(0, 0);
}

void fb_newline(void) {
    cursor_x = 0;
    cursor_y++;
    fb_scroll();
    fb_update_cursor();
}

void fb_backspace(void) {
    if (cursor_x > 0) {
        cursor_x--;
    } else if (cursor_y > 0) {
        cursor_y--;
        cursor_x = FB_WIDTH - 1;
    } else {
        return;
    }
    fb[cursor_y * FB_WIDTH + cursor_x] = (' ' | (current_color << 8));
    fb_update_cursor();
}

void fb_write_char(char c) {
    if (c == '\n') {
        fb_newline();
        return;
    }
    if (c == '\b') {
        fb_backspace();
        return;
    }
    fb[cursor_y * FB_WIDTH + cursor_x] = ((u8int)c | (current_color << 8));
    cursor_x++;
    if (cursor_x >= FB_WIDTH) {
        fb_newline();
    } else {
        fb_update_cursor();
    }
}

void fb_write_string(const char *str) {
    for (u32int i = 0; str[i] != '\0'; i++) {
        fb_write_char(str[i]);
    }
}

void fb_write_int(s32int num) {
    char buf[16];
    int i = 0;
    if (num == 0) {
        fb_write_char('0');
        return;
    }
    if (num < 0) {
        fb_write_char('-');
        num = -num;
    }
    while (num > 0) {
        buf[i++] = '0' + (num % 10);
        num /= 10;
    }
    while (i > 0) {
        fb_write_char(buf[--i]);
    }
}
