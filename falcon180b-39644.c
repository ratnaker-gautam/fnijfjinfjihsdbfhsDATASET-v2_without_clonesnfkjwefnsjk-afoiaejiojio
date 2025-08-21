//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: careful
#include <stdio.h>
#include <stdint.h>

int main() {
    uint32_t num1 = 0x12345678;
    uint32_t num2 = 0x87654321;

    // Bitwise OR operation
    uint32_t res1 = num1 | num2;
    printf("Bitwise OR: %08X\n", res1);

    // Bitwise AND operation
    uint32_t res2 = num1 & num2;
    printf("Bitwise AND: %08X\n", res2);

    // Bitwise XOR operation
    uint32_t res3 = num1 ^ num2;
    printf("Bitwise XOR: %08X\n", res3);

    // Left shift operation
    uint32_t res4 = num1 << 4;
    printf("Left shift by 4: %08X\n", res4);

    // Right shift operation
    uint32_t res5 = num1 >> 4;
    printf("Right shift by 4: %08X\n", res5);

    // Bitwise NOT operation
    uint32_t res6 = ~num1;
    printf("Bitwise NOT: %08X\n", res6);

    // Bitwise complement operation
    uint32_t res7 = num1 ^ 0xFFFFFFFF;
    printf("Bitwise complement: %08X\n", res7);

    // Bitwise AND with a mask
    uint32_t mask = 0x0F;
    uint32_t res8 = num1 & mask;
    printf("Bitwise AND with a mask: %08X\n", res8);

    // Bitwise OR with a mask
    uint32_t res9 = num1 | mask;
    printf("Bitwise OR with a mask: %08X\n", res9);

    // Bitwise XOR with a mask
    uint32_t res10 = num1 ^ mask;
    printf("Bitwise XOR with a mask: %08X\n", res10);

    return 0;
}