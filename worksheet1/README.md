# UFCFWK-15-2 Operating Systems ? Worksheet 1

## Task 1: Basic x86 Assembly & C Integration
`driver.c` declares `asm_main` with the `cdecl` calling convention so stack cleanup and return values (`eax`) align with 32-bit C linkage. `task1.asm` adds two 32-bit global integers (`dd`) in `eax` and outputs the result via `print_int`, while `task1_2.asm` reads user input via `read_int`.

```nasm
mov     eax, [num1]
add     eax, [num2]
call    print_int
```

![Task 1 Output](screenshots/task1.png)

## Task 2: Conditionals & Array Loops
* **Input Validation (`task2_welcome.asm`):** Guards loop execution (`ecx`) using `cmp` with signed conditional jumps (`jle 50`, `jge 100`) so the greeting only prints when the count is strictly between `51` and `99`.
* **Array & Range Sum (`task2_sum100.asm`, `task2_range.asm`):** Allocates 100 doublewords (`resd 100`) in `.bss` and uses scaled-index addressing (`[arr + ecx * 4]`) to populate `1..100` and sum either the entire array (`5050`) or a validated `[start, end]` sub-range.

```nasm
.sum_loop:
    add     eax, [arr + ecx * 4]
    inc     ecx
    cmp     ecx, edx
    jl      .sum_loop
```

![Task 2 Output](screenshots/task2.png)

## Task 3: Makefile Automation
The root `Makefile` defines pattern rules (`src/%.o: src/%.asm` and `%: src/%.o src/driver.o src/asm_io.o`) to compile all five 32-bit ELF executables incrementally with `make` and remove build artifacts with `make clean`.

```makefile
%: src/%.o src/driver.o src/asm_io.o
	$(CC) $(LDFLAGS) $^ -o $@
```

**Collaboration Statement:** I worked individually on this worksheet.
