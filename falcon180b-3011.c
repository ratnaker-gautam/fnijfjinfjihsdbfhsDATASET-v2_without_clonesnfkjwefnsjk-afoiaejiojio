//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// function to print binary representation of a number
void print_binary(uint32_t num) {
    char binary[33];
    int i = 0;
    while (num > 0) {
        binary[i++] = (num & 1) + '0';
        num >>= 1;
    }
    printf("%s\n", &binary[i - 1]);
}

// function to perform bitwise AND operation on two numbers
void bitwise_and(uint32_t num1, uint32_t num2) {
    uint32_t result = num1 & num2;
    printf("Bitwise AND operation result: ");
    print_binary(result);
}

// function to perform bitwise OR operation on two numbers
void bitwise_or(uint32_t num1, uint32_t num2) {
    uint32_t result = num1 | num2;
    printf("Bitwise OR operation result: ");
    print_binary(result);
}

// function to perform bitwise XOR operation on two numbers
void bitwise_xor(uint32_t num1, uint32_t num2) {
    uint32_t result = num1 ^ num2;
    printf("Bitwise XOR operation result: ");
    print_binary(result);
}

// function to perform bitwise NOT operation on a number
void bitwise_not(uint32_t num) {
    uint32_t result = ~num;
    printf("Bitwise NOT operation result: ");
    print_binary(result);
}

// function to perform bitwise left shift operation on a number
void bitwise_left_shift(uint32_t num, int shift) {
    uint32_t result = num << shift;
    printf("Bitwise left shift operation result: ");
    print_binary(result);
}

// function to perform bitwise right shift operation on a number
void bitwise_right_shift(uint32_t num, int shift) {
    uint32_t result = num >> shift;
    printf("Bitwise right shift operation result: ");
    print_binary(result);
}

int main() {
    uint32_t num1 = 0b10101010;
    uint32_t num2 = 0b01010101;

    // perform bitwise AND operation
    bitwise_and(num1, num2);

    // perform bitwise OR operation
    bitwise_or(num1, num2);

    // perform bitwise XOR operation
    bitwise_xor(num1, num2);

    // perform bitwise NOT operation on num1
    bitwise_not(num1);

    // perform bitwise left shift operation on num1
    bitwise_left_shift(num1, 2);

    // perform bitwise right shift operation on num1
    bitwise_right_shift(num1, 2);

    return 0;
}