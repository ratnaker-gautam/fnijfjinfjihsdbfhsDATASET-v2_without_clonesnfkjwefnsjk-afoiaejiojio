//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to set a bit at a given position
void setBit(unsigned int *num, int pos) {
    *num |= (1 << pos);
}

// Function to clear a bit at a given position
void clearBit(unsigned int *num, int pos) {
    *num &= ~(1 << pos);
}

// Function to toggle a bit at a given position
void toggleBit(unsigned int *num, int pos) {
    *num ^= (1 << pos);
}

// Function to check if a bit is set at a given position
bool checkBit(unsigned int num, int pos) {
    return (num & (1 << pos))!= 0;
}

// Function to count the number of set bits in a number
int countSetBits(unsigned int num) {
    int count = 0;
    while (num!= 0) {
        count += num & 1;
        num >>= 1;
    }
    return count;
}

// Function to reverse the bits in a number
unsigned int reverseBits(unsigned int num) {
    unsigned int reversed = 0;
    for (int i = 0; i < 32; i++) {
        reversed <<= 1;
        reversed |= num & 1;
        num >>= 1;
    }
    return reversed;
}

int main() {
    unsigned int num = 0b10101010;
    printf("Original number: %u\n", num);

    // Set bit at position 3
    setBit(&num, 3);
    printf("After setting bit at position 3: %u\n", num);

    // Clear bit at position 5
    clearBit(&num, 5);
    printf("After clearing bit at position 5: %u\n", num);

    // Toggle bit at position 2
    toggleBit(&num, 2);
    printf("After toggling bit at position 2: %u\n", num);

    // Check if bit at position 4 is set
    if (checkBit(num, 4)) {
        printf("Bit at position 4 is set\n");
    } else {
        printf("Bit at position 4 is not set\n");
    }

    // Count the number of set bits
    int count = countSetBits(num);
    printf("Number of set bits: %d\n", count);

    // Reverse the bits
    unsigned int reversed = reverseBits(num);
    printf("Reversed bits: %u\n", reversed);

    return 0;
}