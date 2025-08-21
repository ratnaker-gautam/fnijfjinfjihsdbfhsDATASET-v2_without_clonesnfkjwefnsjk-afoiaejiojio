//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: modular
#include <stdio.h>
#include <stdint.h>

// Custom bit manipulation library

// Flip bits in a given binary number
uint32_t flip_bits(uint32_t num) {
    return ~num;
}

// Count the number of set bits in a given binary number
uint32_t count_bits(uint32_t num) {
    num = num - ((num >> 1) & 0x55555555);
    num = (num & 0x33333333) + ((num >> 2) & 0x33333333);
    num = (num + (num >> 4)) & 0x0F0F0F0F;
    num = num + (num >> 8);
    return num;
}

// Extract a range of bits from a given binary number
uint32_t extract_bits(uint32_t num, uint32_t start, uint32_t end) {
    uint32_t mask = ((1 << (end + 1)) - 1) << start;
    return (num & mask) >> start;
}

// Set a range of bits in a given binary number
void set_bits(uint32_t* num, uint32_t start, uint32_t end, uint32_t value) {
    uint32_t mask = ~((1 << (start + 1)) - 1) << start;
    *num = (*num & ~mask) | ((value << start) & mask);
}

// Test the custom bit manipulation library functions
int main() {
    uint32_t num = 0x12345678;

    printf("Original number: %#010X\n", num);

    // Flip all bits
    num = flip_bits(num);
    printf("Number with all bits flipped: %#010X\n", num);

    // Count the number of set bits
    uint32_t set_bits_count = count_bits(num);
    printf("Number of set bits: %d\n", set_bits_count);

    // Extract a range of bits
    uint32_t start = 2;
    uint32_t end = 4;
    uint32_t extracted_bits = extract_bits(num, start, end);
    printf("Extracted bits (%d to %d): %#08X\n", start, end, extracted_bits);

    // Set a range of bits
    uint32_t value = 0x0F;
    set_bits(&num, start, end, value);
    printf("Number after setting bits (%d to %d): %#010X\n", start, end, num);

    return 0;
}