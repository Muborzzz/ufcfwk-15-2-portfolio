#include "drivers/frame_buffer.h"
#include "drivers/interrupts.h"
#include "drivers/hardware_interrupt_enabler.h"
#include "drivers/string.h"

#define MAX_CMD_LEN 128

int sum_of_three(int a, int b, int c) { return a + b + c; }
int multiply_two(int a, int b)        { return a * b; }
int max_of_two(int a, int b)          { return (a > b) ? a : b; }

static void cmd_echo(char *args) {
    if (args && *args) fb_write_string(args);
    fb_newline();
}

static void cmd_clear(__attribute__((unused)) char *args) {
    fb_clear();
}

static void cmd_help(__attribute__((unused)) char *args) {
    fb_write_string("Available commands:\n");
    fb_write_string("  echo [text] - Print text\n");
    fb_write_string("  clear       - Clear screen\n");
    fb_write_string("  help        - Show this message\n");
    fb_write_string("  version     - Show OS version\n");
    fb_write_string("  shutdown    - Halt the system\n");
}

static void cmd_version(__attribute__((unused)) char *args) {
    fb_write_string("TinyOS v1.0 (UFCFWK-15-2)\n");
}

static void cmd_shutdown(__attribute__((unused)) char *args) {
    fb_write_string("System halted. Safe to power off.\n");
    disable_hardware_interrupts();
    while (1) {
        asm volatile("hlt");
    }
}

struct command {
    const char *name;
    void (*function)(char *args);
};

static struct command commands[] = {
    { "echo",     cmd_echo },
    { "clear",    cmd_clear },
    { "help",     cmd_help },
    { "version",  cmd_version },
    { "shutdown", cmd_shutdown }
};

#define NUM_COMMANDS (sizeof(commands) / sizeof(commands[0]))

static void execute_command(char *input) {
    while (*input == ' ') input++;
    if (*input == '\0') return;

    char *args = input;
    while (*args != '\0' && *args != ' ') args++;
    if (*args == ' ') {
        *args = '\0';
        args++;
        while (*args == ' ') args++;
    }

    for (u32int i = 0; i < NUM_COMMANDS; i++) {
        if (strcmp(input, commands[i].name) == 0) {
            commands[i].function(args);
            return;
        }
    }
    fb_write_string("Unknown command: ");
    fb_write_string(input);
    fb_write_string(" (type 'help')\n");
}

int kmain(void) {
    fb_set_color(WHITE, BLACK);
    fb_clear();

    fb_move(0, 0);
    fb_set_color(CYAN, BLACK);
    fb_write_string("TinyOS Booted | sum_of_three(1,2,3)=");
    fb_write_int(sum_of_three(1, 2, 3));
    fb_write_string(" | max(7,4)=");
    fb_write_int(max_of_two(7, 4));
    fb_newline();
    fb_set_color(WHITE, BLACK);

    interrupts_install_idt();
    enable_hardware_interrupts();

    char line[MAX_CMD_LEN];
    while (1) {
        fb_set_color(GREEN, BLACK);
        fb_write_string("myos> ");
        fb_set_color(WHITE, BLACK);

        readline(line, MAX_CMD_LEN);
        execute_command(line);
    }
    return 0;
}
