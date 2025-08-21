//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: energetic
#include <stdio.h>

#define NUM_BITS 8

// Function to count the number of set bits in a given number
int count_set_bits(unsigned int num) {
    int count = 0;
    while (num > 0) {
        if (num & 1) {
            count++;
        }
        num >>= 1;
    }
    return count;
}

// Function to set a specific bit in a given number
unsigned int set_bit(unsigned int num, int bit_pos) {
    return num | (1 << bit_pos);
}

// Function to clear a specific bit in a given number
unsigned int clear_bit(unsigned int num, int bit_pos) {
    return num & ~(1 << bit_pos);
}

// Function to toggle a specific bit in a given number
unsigned int toggle_bit(unsigned int num, int bit_pos) {
    return num ^ (1 << bit_pos);
}

// Function to perform a bitwise AND operation on two numbers
unsigned int bitwise_and(unsigned int num1, unsigned int num2) {
    return num1 & num2;
}

// Function to perform a bitwise OR operation on two numbers
unsigned int bitwise_or(unsigned int num1, unsigned int num2) {
    return num1 | num2;
}

// Function to perform a bitwise XOR operation on two numbers
unsigned int bitwise_xor(unsigned int num1, unsigned int num2) {
    return num1 ^ num2;
}

// Function to perform a bitwise left shift operation on a number
unsigned int bitwise_left_shift(unsigned int num, int num_bits) {
    return num << num_bits;
}

// Function to perform a bitwise right shift operation on a number
unsigned int bitwise_right_shift(unsigned int num, int num_bits) {
    return num >> num_bits;
}

int main() {
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b11110000;

    printf("Original numbers:\n");
    printf("num1 = %u\n", num1);
    printf("num2 = %u\n", num2);

    printf("\nNumber of set bits in num1: %d\n", count_set_bits(num1));
    printf("Setting bit 3 in num1: %u\n", set_bit(num1, 3));
    printf("Clearing bit 4 in num1: %u\n", clear_bit(num1, 4));
    printf("Toggling bit 5 in num1: %u\n", toggle_bit(num1, 5));

    printf("\nBitwise AND of num1 and num2: %u\n", bitwise_and(num1, num2));
    printf("Bitwise OR of num1 and num2: %u\n", bitwise_or(num1, num2));
    printf("Bitwise XOR of num1 and num2: %u\n", bitwise_xor(num1, num2));

    printf("\nBitwise left shift of num1 by 3: %u\n", bitwise_left_shift(num1, 3));
    printf("Bitwise right shift of num1 by 3: %u\n", bitwise_right_shift(num1, 3));

    return 0;
}