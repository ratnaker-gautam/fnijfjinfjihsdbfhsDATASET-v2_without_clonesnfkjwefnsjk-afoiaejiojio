//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: synchronous
#include <stdio.h>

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

unsigned int left_shift(unsigned int a, unsigned int positions) {
    return a << positions;
}

unsigned int right_shift(unsigned int a, unsigned int positions) {
    return a >> positions;
}

void print_binary(unsigned int n) {
    for (int i = 31; i >= 0; --i) {
        putchar((n & (1U << i)) ? '1' : '0');
    }
    putchar('\n');
}

void display_results(unsigned int a, unsigned int b) {
    printf("Operands: A = %u, B = %u\n", a, b);
    printf("A in binary: ");
    print_binary(a);
    printf("B in binary: ");
    print_binary(b);
    
    printf("A & B: %u\n", bitwise_and(a, b));
    printf("A | B: %u\n", bitwise_or(a, b));
    printf("A ^ B: %u\n", bitwise_xor(a, b));
    printf("~A: %u\n", bitwise_not(a));
    printf("~B: %u\n", bitwise_not(b));
    printf("A << 2: %u\n", left_shift(a, 2));
    printf("A >> 2: %u\n", right_shift(a, 2));
    printf("B << 2: %u\n", left_shift(b, 2));
    printf("B >> 2: %u\n", right_shift(b, 2));
    printf("\n");
}

int main() {
    unsigned int operands[5][2] = {
        {15, 27},
        {34, 19},
        {255, 128},
        {512, 1024},
        {7, 3}
    };

    for (int i = 0; i < 5; ++i) {
        display_results(operands[i][0], operands[i][1]);
    }

    printf("Bitwise operations completed successfully.\n");
    return 0;
}