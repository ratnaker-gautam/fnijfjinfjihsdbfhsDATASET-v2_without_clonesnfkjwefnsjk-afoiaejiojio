//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: beginner-friendly
#include <stdio.h>
#include <stdint.h>

#define SWAP(x, y) ((x) ^=(y), (y) ^=(x), (x) ^=(y))

void print_binary(uint32_t num) {
    int i;
    for (i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
    printf("\n");
}

int main() {
    uint32_t a = 0x12345678;
    uint32_t b = 0x87654321;

    printf("Before swap:\n");
    print_binary(a);
    print_binary(b);

    SWAP(a, b);

    printf("After swap:\n");
    print_binary(a);
    print_binary(b);

    a = a & 0x55555555; // keep lower 4 bits
    b = b >> 4; // shift upper 4 bits to lower 4 bits

    a = a | (b & 0xF0F0F0F0); // merge lower 4 bits of b into a

    printf("a = 0x%08X\n", a);

    // perform bitwise AND, OR, XOR, and NOT operations
    uint32_t c = 0xABCDABCD;
    uint32_t d = 0xEF00EF00;

    printf("c = 0x%08X, d = 0x%08X\n", c, d);
    printf("c & d = 0x%08X\n", c & d);
    printf("c | d = 0x%08X\n", c | d);
    printf("c ^ d = 0x%08X\n", c ^ d);
    printf("~c = 0x%08X\n", ~c);

    // perform bitwise left and right shift operations
    uint32_t e = 0x11111111;

    printf("e = 0x%08X\n", e);
    printf("e << 1 = 0x%08X\n", e << 1);
    printf("e >> 1 = 0x%08X\n", e >> 1);
    printf("e >> 4 = 0x%08X\n", e >> 4);

    return 0;
}