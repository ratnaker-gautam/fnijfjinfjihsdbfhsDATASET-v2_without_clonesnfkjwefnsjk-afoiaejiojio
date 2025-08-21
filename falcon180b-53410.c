//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: configurable
#include <stdio.h>

// Bitwise OR operation
int bitwise_or(int num1, int num2) {
    return (num1 | num2);
}

// Bitwise AND operation
int bitwise_and(int num1, int num2) {
    return (num1 & num2);
}

// Bitwise XOR operation
int bitwise_xor(int num1, int num2) {
    return (num1 ^ num2);
}

// Bitwise NOT operation
int bitwise_not(int num) {
    return (~num);
}

// Bitwise left shift operation
int bitwise_left_shift(int num, int shift) {
    return (num << shift);
}

// Bitwise right shift operation
int bitwise_right_shift(int num, int shift) {
    return (num >> shift);
}

int main() {
    int num1 = 10;
    int num2 = 5;

    // Bitwise OR operation
    printf("Bitwise OR operation: %d\n", bitwise_or(num1, num2));

    // Bitwise AND operation
    printf("Bitwise AND operation: %d\n", bitwise_and(num1, num2));

    // Bitwise XOR operation
    printf("Bitwise XOR operation: %d\n", bitwise_xor(num1, num2));

    // Bitwise NOT operation
    printf("Bitwise NOT operation: %d\n", bitwise_not(num1));

    // Bitwise left shift operation
    printf("Bitwise left shift operation: %d\n", bitwise_left_shift(num1, 2));

    // Bitwise right shift operation
    printf("Bitwise right shift operation: %d\n", bitwise_right_shift(num1, 2));

    return 0;
}