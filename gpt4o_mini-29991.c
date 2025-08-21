//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: decentralized
#include <stdio.h>
#include <stdint.h>

// Function for bitwise AND operation
uint32_t bitwise_and(uint32_t a, uint32_t b) {
    return a & b;
}

// Function for bitwise OR operation
uint32_t bitwise_or(uint32_t a, uint32_t b) {
    return a | b;
}

// Function for bitwise XOR operation
uint32_t bitwise_xor(uint32_t a, uint32_t b) {
    return a ^ b;
}

// Function for bitwise NOT operation
uint32_t bitwise_not(uint32_t a) {
    return ~a;
}

// Function for left shift
uint32_t left_shift(uint32_t a, uint8_t shift) {
    return a << shift;
}

// Function for right shift
uint32_t right_shift(uint32_t a, uint8_t shift) {
    return a >> shift;
}

// Function to display binary representation of a number
void print_binary(uint32_t n) {
    for (int i = sizeof(n) * 8 - 1; i >= 0; i--) {
        printf("%d", (n >> i) & 1);
    }
    printf("\n");
}

// Main function to demonstrate bitwise operations
int main() {
    uint32_t num1 = 29; // 0001 1101
    uint32_t num2 = 15; // 0000 1111

    printf("Initial Values:\n");
    printf("num1: %u\tBinary: ", num1);
    print_binary(num1);
    printf("num2: %u\tBinary: ", num2);
    print_binary(num2);

    uint32_t and_result = bitwise_and(num1, num2);
    printf("Bitwise AND:\n");
    printf("%u\tBinary: ", and_result);
    print_binary(and_result);

    uint32_t or_result = bitwise_or(num1, num2);
    printf("Bitwise OR:\n");
    printf("%u\tBinary: ", or_result);
    print_binary(or_result);

    uint32_t xor_result = bitwise_xor(num1, num2);
    printf("Bitwise XOR:\n");
    printf("%u\tBinary: ", xor_result);
    print_binary(xor_result);

    uint32_t not_num1 = bitwise_not(num1);
    printf("Bitwise NOT of num1:\n");
    printf("%u\tBinary: ", not_num1);
    print_binary(not_num1);

    uint32_t not_num2 = bitwise_not(num2);
    printf("Bitwise NOT of num2:\n");
    printf("%u\tBinary: ", not_num2);
    print_binary(not_num2);

    uint32_t left_shift_result = left_shift(num1, 2);
    printf("Left Shift num1 by 2:\n");
    printf("%u\tBinary: ", left_shift_result);
    print_binary(left_shift_result);

    uint32_t right_shift_result = right_shift(num1, 2);
    printf("Right Shift num1 by 2:\n");
    printf("%u\tBinary: ", right_shift_result);
    print_binary(right_shift_result);

    printf("Decentralized Manipulation:\n");
    printf("Manipulating bits in a decentralized method:\n");
    for (int i = 0; i < 8; i++) {
        uint32_t shifted = left_shift(num1, i);
        printf("num1 left shifted by %d: %u\tBinary: ", i, shifted);
        print_binary(shifted);
        
        uint32_t combined = bitwise_or(num1, shifted);
        printf("Combined OR with shifted: %u\tBinary: ", combined);
        print_binary(combined);
        
        uint32_t masked = bitwise_and(combined, num2);
        printf("Masked with num2: %u\tBinary: ", masked);
        print_binary(masked);
        printf("-------------------------\n");
    }

    return 0;
}