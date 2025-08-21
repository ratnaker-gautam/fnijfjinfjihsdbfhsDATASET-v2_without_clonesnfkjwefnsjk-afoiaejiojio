//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Shift left operation
void shift_left(int *num, int shift) {
    *num = *num << shift;
}

// Shift right operation
void shift_right(int *num, int shift) {
    *num = *num >> shift;
}

// Bitwise AND operation
int bitwise_and(int num1, int num2) {
    return num1 & num2;
}

// Bitwise OR operation
int bitwise_or(int num1, int num2) {
    return num1 | num2;
}

// Bitwise XOR operation
int bitwise_xor(int num1, int num2) {
    return num1 ^ num2;
}

// Bitwise NOT operation
int bitwise_not(int num) {
    return ~num;
}

// Bitwise complement operation
int bitwise_complement(int num) {
    return ~num + 1;
}

int main() {
    int num1 = 0b11001100;
    int num2 = 0b10101010;
    int shift = 2;

    // Shift left operation
    printf("Shift left operation:\n");
    shift_left(&num1, shift);
    printf("Result: %d\n", num1);

    // Shift right operation
    printf("Shift right operation:\n");
    shift_right(&num2, shift);
    printf("Result: %d\n", num2);

    // Bitwise AND operation
    printf("Bitwise AND operation:\n");
    int and_result = bitwise_and(num1, num2);
    printf("Result: %d\n", and_result);

    // Bitwise OR operation
    printf("Bitwise OR operation:\n");
    int or_result = bitwise_or(num1, num2);
    printf("Result: %d\n", or_result);

    // Bitwise XOR operation
    printf("Bitwise XOR operation:\n");
    int xor_result = bitwise_xor(num1, num2);
    printf("Result: %d\n", xor_result);

    // Bitwise NOT operation
    printf("Bitwise NOT operation:\n");
    int not_result = bitwise_not(num1);
    printf("Result: %d\n", not_result);

    // Bitwise complement operation
    printf("Bitwise complement operation:\n");
    int complement_result = bitwise_complement(num1);
    printf("Result: %d\n", complement_result);

    return 0;
}