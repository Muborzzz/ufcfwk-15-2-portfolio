AS      = nasm
ASFLAGS = -f elf -Isrc/
CC      = gcc
CFLAGS  = -m32 -c
LDFLAGS = -m32

TARGETS = task1 task1_2 task2_welcome task2_sum100 task2_range

all: $(TARGETS)

src/asm_io.o: src/asm_io.asm
	$(AS) $(ASFLAGS) $< -o $@

src/driver.o: src/driver.c
	$(CC) $(CFLAGS) $< -o $@

src/%.o: src/%.asm
	$(AS) $(ASFLAGS) $< -o $@

%: src/%.o src/driver.o src/asm_io.o
	$(CC) $(LDFLAGS) $^ -o $@

clean:
	rm -f src/*.o $(TARGETS)
