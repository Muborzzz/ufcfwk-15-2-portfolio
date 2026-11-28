# UFCFWK-15-2 Operating Systems ? Worksheet 2 (TinyOS)

## Part 1: Bootloader, C Integration & 2D Framebuffer
`source/loader.s` provides the Multiboot header (`0x1BADB002`), sets `esp` to a 4 KB `.bss` stack, writes `0xCAFEBABE` to `eax`, and calls `kmain()`. `source/link.ld` links the kernel at `0x00100000` (1 MB) above low BIOS/MMIO memory, while `drivers/frame_buffer.c` writes character-attribute pairs to `0x000B8000` and updates the VGA hardware cursor via ports `0x3D4` and `0x3D5`.

```nasm
loader:
    mov esp, kernel_stack + KERNEL_STACK_SIZE
    mov eax, 0xCAFEBABE
    call kmain
```

## Part 2: PIC, IDT, Circular Buffer & Shell
`pic_remap(0x20, 0x28)` remaps hardware IRQs so IRQ1 (keyboard) maps to interrupt vector `33` (`0x21`) without clashing with CPU exceptions. The keyboard interrupt handler pushes ASCII scan codes into a 256-byte ring buffer (`head`), `getc()` consumes from `tail` while halting (`hlt`) when empty, and `execute_command()` dispatches commands via a `struct command` table (`echo`, `clear`, `help`, `version`, `shutdown`).

```c
char getc(void) {
    while (head == tail) {
        asm volatile("hlt");
    }
    char c = (char)input_buffer[tail];
    tail = (tail + 1) % INPUT_BUFFER_SIZE;
    return c;
}
```

![TinyOS Shell Output](screenshots/tinyos_shell.png)

**Collaboration Statement:** I worked individually on this worksheet.
