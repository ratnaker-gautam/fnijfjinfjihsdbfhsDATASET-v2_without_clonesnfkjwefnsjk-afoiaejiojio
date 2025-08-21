//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: beginner-friendly
#include <stdio.h>

// Function to perform bitwise AND operation
void bitwise_and(unsigned char a, unsigned char b) {
    unsigned char result;
    result = a & b;
    printf("Bitwise AND: %d & %d = %d\n", a, b, result);
}

// Function to perform bitwise OR operation
void bitwise_or(unsigned char a, unsigned char b) {
    unsigned char result;
    result = a | b;
    printf("Bitwise OR: %d | %d = %d\n", a, b, result);
}

// Function to perform bitwise XOR operation
void bitwise_xor(unsigned char a, unsigned char b) {
    unsigned char result;
    result = a ^ b;
    printf("Bitwise XOR: %d ^ %d = %d\n", a, b, result);
}

// Function to perform bitwise NOT operation
void bitwise_not(unsigned char a) {
    unsigned char result;
    result = ~a;
    printf("Bitwise NOT: %d = %d\n", a, result);
}

// Function to perform bitwise left shift operation
void bitwise_left_shift(unsigned char a, unsigned char b) {
    unsigned char result;
    result = a << b;
    printf("Bitwise left shift: %d << %d = %d\n", a, b, result);
}

// Function to perform bitwise right shift operation
void bitwise_right_shift(unsigned char a, unsigned char b) {
    unsigned char result;
    result = a >> b;
    printf("Bitwise right shift: %d >> %d = %d\n", a, b, result);
}

int main() {
    printf("Bitwise Operations Example Program\n\n");

    // Bitwise AND operation
    bitwise_and(5, 3);

    // Bitwise OR operation
    bitwise_or(5, 3);

    // Bitwise XOR operation
    bitwise_xor(5, 3);

    // Bitwise NOT operation
    bitwise_not(5);

    // Bitwise left shift operation
    bitwise_left_shift(5, 3);

    // Bitwise right shift operation
    bitwise_right_shift(5, 3);

    return 0;
}