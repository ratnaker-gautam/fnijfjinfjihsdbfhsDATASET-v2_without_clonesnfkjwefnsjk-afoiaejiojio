//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: portable
#include <stdio.h>

// Bitwise AND operation
void bitwise_and(unsigned char a, unsigned char b) {
    printf("Bitwise AND operation: %d & %d = %d\n", a, b, a & b);
}

// Bitwise OR operation
void bitwise_or(unsigned char a, unsigned char b) {
    printf("Bitwise OR operation: %d | %d = %d\n", a, b, a | b);
}

// Bitwise XOR operation
void bitwise_xor(unsigned char a, unsigned char b) {
    printf("Bitwise XOR operation: %d ^ %d = %d\n", a, b, a ^ b);
}

// Bitwise NOT operation
void bitwise_not(unsigned char a) {
    printf("Bitwise NOT operation: ~%d = %d\n", a, ~a);
}

// Bitwise shift left operation
void bitwise_shift_left(unsigned char a, int shift) {
    printf("Bitwise shift left operation: %d << %d = %d\n", a, shift, a << shift);
}

// Bitwise shift right operation
void bitwise_shift_right(unsigned char a, int shift) {
    printf("Bitwise shift right operation: %d >> %d = %d\n", a, shift, a >> shift);
}

int main() {
    unsigned char num1 = 0b11001100;
    unsigned char num2 = 0b00110110;

    printf("Bitwise operations example program\n\n");

    // Bitwise AND operation
    bitwise_and(num1, num2);

    // Bitwise OR operation
    bitwise_or(num1, num2);

    // Bitwise XOR operation
    bitwise_xor(num1, num2);

    // Bitwise NOT operation
    bitwise_not(num1);

    // Bitwise shift left operation
    bitwise_shift_left(num1, 4);

    // Bitwise shift right operation
    bitwise_shift_right(num1, 4);

    return 0;
}