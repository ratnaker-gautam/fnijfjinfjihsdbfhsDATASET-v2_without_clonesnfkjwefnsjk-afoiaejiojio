//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define SIZE 100

// Function to set a bit at a given position
void setBit(int *bitArray, int position) {
    *bitArray |= (1 << position);
}

// Function to clear a bit at a given position
void clearBit(int *bitArray, int position) {
    *bitArray &= ~(1 << position);
}

// Function to check if a bit is set at a given position
int checkBit(int bitArray, int position) {
    return (bitArray & (1 << position))!= 0;
}

// Function to toggle a bit at a given position
void toggleBit(int *bitArray, int position) {
    *bitArray ^= (1 << position);
}

// Function to count the number of set bits in an array
int countSetBits(int bitArray, int size) {
    int count = 0;
    while (bitArray!= 0) {
        count++;
        bitArray &= bitArray - 1;
    }
    return count;
}

int main() {
    int bitArray[SIZE];

    // Initialize all bits to 0
    for (int i = 0; i < SIZE; i++) {
        bitArray[i] = 0;
    }

    // Set some bits
    setBit(&bitArray[0], 0);
    setBit(&bitArray[0], 2);
    setBit(&bitArray[0], 4);
    setBit(&bitArray[0], 7);

    // Print the bit array
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", bitArray[i]);
    }
    printf("\n");

    // Count the number of set bits
    int count = countSetBits(bitArray[0], SIZE);
    printf("Number of set bits: %d\n", count);

    // Toggle some bits
    toggleBit(&bitArray[0], 0);
    toggleBit(&bitArray[0], 2);
    toggleBit(&bitArray[0], 4);

    // Print the bit array
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", bitArray[i]);
    }
    printf("\n");

    // Check if some bits are set
    if (checkBit(bitArray[0], 0)) {
        printf("Bit 0 is set\n");
    } else {
        printf("Bit 0 is not set\n");
    }

    if (checkBit(bitArray[0], 2)) {
        printf("Bit 2 is set\n");
    } else {
        printf("Bit 2 is not set\n");
    }

    if (checkBit(bitArray[0], 4)) {
        printf("Bit 4 is set\n");
    } else {
        printf("Bit 4 is not set\n");
    }

    if (checkBit(bitArray[0], 7)) {
        printf("Bit 7 is set\n");
    } else {
        printf("Bit 7 is not set\n");
    }

    return 0;
}