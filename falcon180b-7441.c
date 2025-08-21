//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: introspective
/* Bitwise Operations Example Program */

#include <stdio.h>

/* Function to perform bitwise AND operation */
void bitwise_and(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 & num2;
    printf("Bitwise AND operation result: %u\n", result);
}

/* Function to perform bitwise OR operation */
void bitwise_or(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 | num2;
    printf("Bitwise OR operation result: %u\n", result);
}

/* Function to perform bitwise XOR operation */
void bitwise_xor(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 ^ num2;
    printf("Bitwise XOR operation result: %u\n", result);
}

/* Function to perform bitwise NOT operation */
void bitwise_not(unsigned int num) {
    unsigned int result = ~num;
    printf("Bitwise NOT operation result: %u\n", result);
}

/* Function to perform bitwise left shift operation */
void bitwise_left_shift(unsigned int num, int shift) {
    unsigned int result = num << shift;
    printf("Bitwise left shift operation result: %u\n", result);
}

/* Function to perform bitwise right shift operation */
void bitwise_right_shift(unsigned int num, int shift) {
    unsigned int result = num >> shift;
    printf("Bitwise right shift operation result: %u\n", result);
}

int main() {
    /* Perform bitwise AND operation */
    bitwise_and(10, 5);

    /* Perform bitwise OR operation */
    bitwise_or(10, 5);

    /* Perform bitwise XOR operation */
    bitwise_xor(10, 5);

    /* Perform bitwise NOT operation */
    bitwise_not(10);

    /* Perform bitwise left shift operation */
    bitwise_left_shift(10, 2);

    /* Perform bitwise right shift operation */
    bitwise_right_shift(10, 2);

    return 0;
}