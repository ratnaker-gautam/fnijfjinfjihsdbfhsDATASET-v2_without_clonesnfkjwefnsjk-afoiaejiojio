//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: expert-level
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define NUM_BITS 32

// Function to print binary representation of a number
void printBinary(uint32_t num) {
    for (int i = 0; i < NUM_BITS; i++) {
        printf("%d", (num >> i) & 1);
    }
    printf("\n");
}

// Function to count the number of set bits in a number
int countSetBits(uint32_t num) {
    int count = 0;
    while (num) {
        count++;
        num &= num - 1;
    }
    return count;
}

// Function to find the highest set bit in a number
int findHighestSetBit(uint32_t num) {
    int highestBit = 0;
    while ((num >> highestBit) & 1) {
        highestBit++;
    }
    return highestBit;
}

// Function to set a specific bit in a number
uint32_t setBit(uint32_t num, int bit) {
    return num | (1 << bit);
}

// Function to clear a specific bit in a number
uint32_t clearBit(uint32_t num, int bit) {
    return num & ~(1 << bit);
}

// Function to toggle a specific bit in a number
uint32_t toggleBit(uint32_t num, int bit) {
    return num ^ (1 << bit);
}

int main() {
    // Example usage of bitwise operations
    uint32_t num = 0b10101010101010101010101010101010;
    printf("Original number: ");
    printBinary(num);

    printf("Number of set bits: %d\n", countSetBits(num));
    printf("Highest set bit: %d\n", findHighestSetBit(num));

    num = setBit(num, 2);
    printf("Number after setting bit 2: ");
    printBinary(num);

    num = clearBit(num, 5);
    printf("Number after clearing bit 5: ");
    printBinary(num);

    num = toggleBit(num, 7);
    printf("Number after toggling bit 7: ");
    printBinary(num);

    return 0;
}