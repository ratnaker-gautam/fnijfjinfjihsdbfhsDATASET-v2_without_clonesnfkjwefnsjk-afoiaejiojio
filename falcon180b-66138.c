//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Function to count the number of bits set in an integer
int count_bits(int n) {
    int count = 0;
    while (n) {
        if (n & 1) {
            count++;
        }
        n >>= 1;
    }
    return count;
}

// Function to reverse the bits in an integer
int reverse_bits(int n) {
    int reversed = 0;
    int mask = 1;
    while (n) {
        if (n & 1) {
            reversed |= mask;
        }
        mask <<= 1;
        n >>= 1;
    }
    return reversed;
}

// Function to toggle the nth bit of an integer
int toggle_bit(int n, int position) {
    int mask = 1 << position;
    return n ^ mask;
}

// Function to check if two integers have the same bit pattern
int same_bit_pattern(int a, int b) {
    return a ^ b == 0;
}

// Function to rotate the bits of an integer
int rotate_bits(int n, int positions) {
    return (n << positions) | (n >> (32 - positions));
}

int main() {
    // Example usage of bitwise functions
    int num1 = 0b11010101;
    int num2 = 0b10101010;
    int num3 = 0b00000000;

    printf("Number of bits set in %d: %d\n", num1, count_bits(num1));
    printf("Reversed bits of %d: %d\n", num1, reverse_bits(num1));
    printf("Toggled bit of %d at position 2: %d\n", num2, toggle_bit(num2, 2));
    printf("Same bit pattern of %d and %d: %s\n", num1, num2, same_bit_pattern(num1, num2)? "true" : "false");
    printf("Rotated bits of %d by 3 positions: %d\n", num3, rotate_bits(num3, 3));

    return 0;
}