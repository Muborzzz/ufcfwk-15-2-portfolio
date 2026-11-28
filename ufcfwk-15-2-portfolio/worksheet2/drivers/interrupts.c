#include "drivers/interrupts.h"
#include "drivers/pic.h"
#include "drivers/io.h"
#include "drivers/frame_buffer.h"
#include "drivers/keyboard.h"

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD         33
#define INPUT_BUFFER_SIZE           256

static struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
static struct IDT idt;

static volatile u8int  input_buffer[INPUT_BUFFER_SIZE];
static volatile u32int head = 0;
static volatile u32int tail = 0;

static void buffer_push(u8int c) {
    u32int next = (head + 1) % INPUT_BUFFER_SIZE;
    if (next != tail) {
        input_buffer[head] = c;
        head = next;
    }
}

char getc(void) {
    while (head == tail) {
        asm volatile("hlt");
    }
    char c = (char)input_buffer[tail];
    tail = (tail + 1) % INPUT_BUFFER_SIZE;
    return c;
}

u32int readline(char *buf, u32int max_len) {
    if (!buf || max_len == 0) return 0;
    u32int len = 0;

    while (1) {
        char c = getc();
        if (c == '\n') {
            fb_newline();
            break;
        } else if (c == '\b') {
            if (len > 0) {
                len--;
                fb_backspace();
            }
        } else if (len < max_len - 1) {
            buf[len++] = c;
            fb_write_char(c);
        }
    }
    buf[len] = '\0';
    return len;
}

static void interrupts_init_descriptor(s32int index, u32int address) {
    idt_descriptors[index].offset_high      = (address >> 16) & 0xFFFF;
    idt_descriptors[index].offset_low       = (address & 0xFFFF);
    idt_descriptors[index].segment_selector = 0x08;
    idt_descriptors[index].reserved         = 0x00;
    idt_descriptors[index].type_and_attr    = (0x01 << 7) | 0x0E;
}

void interrupts_install_idt(void) {
    interrupts_init_descriptor(INTERRUPTS_KEYBOARD, (u32int)interrupt_handler_33);

    idt.address = (u32int)&idt_descriptors;
    idt.size    = sizeof(struct IDTDescriptor) * INTERRUPTS_DESCRIPTOR_COUNT - 1;
    load_idt((u32int)&idt);

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);
    outb(0x21, inb(0x21) & ~(1 << 1));
}

void interrupt_handler(__attribute__((unused)) struct cpu_state cpu,
                       u32int interrupt,
                       __attribute__((unused)) struct stack_state stack) {
    if (interrupt == INTERRUPTS_KEYBOARD) {
        while (inb(0x64) & 1) {
            u8int scan = keyboard_read_scan_code();
            if (!(scan & 0x80) && scan <= KEYBOARD_MAX_ASCII) {
                u8int ascii = keyboard_scan_code_to_ascii(scan);
                if (ascii != 0) {
                    buffer_push(ascii);
                }
            }
        }
        pic_acknowledge(interrupt);
    }
}
