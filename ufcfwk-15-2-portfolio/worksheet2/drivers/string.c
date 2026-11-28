#include "drivers/string.h"

int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const u8int *)s1 - *(const u8int *)s2;
}

u32int strlen(const char *s) {
    u32int len = 0;
    while (s[len]) len++;
    return len;
}
