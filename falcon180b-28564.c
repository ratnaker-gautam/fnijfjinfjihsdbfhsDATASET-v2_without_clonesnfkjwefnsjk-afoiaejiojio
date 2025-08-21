//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: synchronous
#include <stdio.h>

// Function prototypes
unsigned int bitwise_and(unsigned int a, unsigned int b);
unsigned int bitwise_or(unsigned int a, unsigned int b);
unsigned int bitwise_xor(unsigned int a, unsigned int b);
unsigned int bitwise_not(unsigned int a);
unsigned int bitwise_shift_left(unsigned int a, int n);
unsigned int bitwise_shift_right(unsigned int a, int n);

int main() {
    unsigned int a = 0b11110000;
    unsigned int b = 0b00001111;

    printf("a: %u\n", a);
    printf("b: %u\n", b);

    printf("Bitwise AND: %u\n", bitwise_and(a, b));
    printf("Bitwise OR: %u\n", bitwise_or(a, b));
    printf("Bitwise XOR: %u\n", bitwise_xor(a, b));
    printf("Bitwise NOT: %u\n", bitwise_not(a));
    printf("Bitwise Shift Left: %u\n", bitwise_shift_left(a, 2));
    printf("Bitwise Shift Right: %u\n", bitwise_shift_right(a, 2));

    return 0;
}

// Function definitions
unsigned int bitwise_and(unsigned int a, unsigned int b) {
    return a & b;
}

unsigned int bitwise_or(unsigned int a, unsigned int b) {
    return a | b;
}

unsigned int bitwise_xor(unsigned int a, unsigned int b) {
    return a ^ b;
}

unsigned int bitwise_not(unsigned int a) {
    return ~a;
}

unsigned int bitwise_shift_left(unsigned int a, int n) {
    return a << n;
}

unsigned int bitwise_shift_right(unsigned int a, int n) {
    return a >> n;
}