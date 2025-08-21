//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: intelligent
#include <stdio.h>
#include <stdint.h>

// Function to check if a number is a power of 2
int is_power_of_2(uint32_t n) {
    return (n && !(n & (n - 1)));
}

// Function to count the number of set bits in a number
int count_set_bits(uint32_t n) {
    int count = 0;
    while (n) {
        count += n & 1;
        n >>= 1;
    }
    return count;
}

// Function to swap two numbers using bitwise XOR
void swap_numbers(uint32_t *a, uint32_t *b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to reverse the bits of a number
uint32_t reverse_bits(uint32_t n) {
    uint32_t reversed = 0;
    for (int i = 0; i < 32; i++) {
        reversed <<= 1;
        reversed |= (n & 1);
        n >>= 1;
    }
    return reversed;
}

int main() {
    // Example 1: Check if a number is a power of 2
    uint32_t n1 = 16;
    printf("%d is a power of 2: %d\n", n1, is_power_of_2(n1));

    // Example 2: Count the number of set bits in a number
    uint32_t n2 = 15;
    printf("Number of set bits in %d: %d\n", n2, count_set_bits(n2));

    // Example 3: Swap two numbers using bitwise XOR
    uint32_t a = 5, b = 10;
    printf("Before swap: a = %d, b = %d\n", a, b);
    swap_numbers(&a, &b);
    printf("After swap: a = %d, b = %d\n", a, b);

    // Example 4: Reverse the bits of a number
    uint32_t n3 = 12345;
    printf("Original number: %d\n", n3);
    printf("Reversed number: %d\n", reverse_bits(n3));

    return 0;
}