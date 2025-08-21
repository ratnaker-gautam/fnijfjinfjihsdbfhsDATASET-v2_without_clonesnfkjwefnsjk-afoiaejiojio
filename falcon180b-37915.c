//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: recursive
#include <stdio.h>

// Recursive function to perform bitwise AND operation
unsigned int bitwise_and(unsigned int num1, unsigned int num2) {
    if (num2 == 0) {
        return 0;
    }
    else {
        return num1 & num2 + 1;
    }
}

// Recursive function to perform bitwise OR operation
unsigned int bitwise_or(unsigned int num1, unsigned int num2) {
    if (num2 == 0) {
        return num1;
    }
    else {
        return num1 | bitwise_or(num1, num2 - 1);
    }
}

// Recursive function to perform bitwise XOR operation
unsigned int bitwise_xor(unsigned int num1, unsigned int num2) {
    if (num2 == 0) {
        return num1;
    }
    else {
        return num1 ^ bitwise_xor(num1, num2 - 1);
    }
}

// Recursive function to perform bitwise NOT operation
unsigned int bitwise_not(unsigned int num) {
    if (num == 0) {
        return 0;
    }
    else {
        return bitwise_not(num - 1) + 1;
    }
}

// Recursive function to perform bitwise left shift operation
unsigned int bitwise_left_shift(unsigned int num, int shift) {
    if (shift == 0) {
        return num;
    }
    else {
        return num << shift + bitwise_left_shift(num, shift - 1);
    }
}

// Recursive function to perform bitwise right shift operation
unsigned int bitwise_right_shift(unsigned int num, int shift) {
    if (shift == 0) {
        return num;
    }
    else {
        return num >> shift + bitwise_right_shift(num, shift - 1);
    }
}

int main() {
    // Example usage of the bitwise operations
    unsigned int num1 = 0b101010;
    unsigned int num2 = 0b001100;
    printf("Bitwise AND: %u\n", bitwise_and(num1, num2));
    printf("Bitwise OR: %u\n", bitwise_or(num1, num2));
    printf("Bitwise XOR: %u\n", bitwise_xor(num1, num2));
    printf("Bitwise NOT: %u\n", bitwise_not(num1));
    printf("Bitwise left shift: %u\n", bitwise_left_shift(num1, 2));
    printf("Bitwise right shift: %u\n", bitwise_right_shift(num1, 2));

    return 0;
}