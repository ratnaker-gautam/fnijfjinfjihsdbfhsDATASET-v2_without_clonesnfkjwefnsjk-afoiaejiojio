//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: curious
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define BIT_MAGIC 0xA5C7B432

int main() {
    uint32_t magic = BIT_MAGIC;
    uint32_t number = 0;

    // The bitwise operations start here!

    // 1. Bitwise AND
    number = magic & 0x56341234;
    printf("0x%x AND 0x56341234 = 0x%x\n", magic, number);

    // 2. Bitwise OR
    number = magic | 0x12345678;
    printf("0x%x OR 0x12345678 = 0x%x\n", magic, number);

    // 3. Bitwise XOR
    number = magic ^ 0x90123456;
    printf("0x%x XOR 0x90123456 = 0x%x\n", magic, number);

    // 4. Bitwise NOT
    number = ~magic;
    printf("~0x%x = 0x%x\n", magic, number);

    // 5. Bitshift left
    number = magic << 16;
    printf("0x%x LEFT SHIFT 16 = 0x%x\n", magic, number);

    // 6. Bitshift right
    number = magic >> 16;
    printf("0x%x RIGHT SHIFT 16 = 0x%x\n", magic, number);

    // 7. Bitwise AND with a flag
    number = magic & 0x56341234;
    printf("0x%x AND 0x56341234 = 0x%x (flag set)\n", magic, number);

    // 8. Bitwise OR with a flag
    number = magic | 0x12345678;
    printf("0x%x OR 0x12345678 = 0x%x (flag set)\n", magic, number);

    // 9. Bitwise XOR with a flag
    number = magic ^ 0x90123456;
    printf("0x%x XOR 0x90123456 = 0x%x (flag set)\n", magic, number);

    // 10. Bitwise NOT with a flag
    number = ~magic;
    printf("~0x%x = 0x%x (flag set)\n", magic, number);

    return 0;
}