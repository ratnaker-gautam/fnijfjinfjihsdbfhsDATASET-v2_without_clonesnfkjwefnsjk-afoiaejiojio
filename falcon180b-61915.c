//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

// Function to set a bit at a given position in a number
void setBit(int *num, int pos) {
    *num |= (1 << pos);
}

// Function to clear a bit at a given position in a number
void clearBit(int *num, int pos) {
    *num &= ~(1 << pos);
}

// Function to toggle a bit at a given position in a number
void toggleBit(int *num, int pos) {
    *num ^= (1 << pos);
}

// Function to check if a bit is set at a given position in a number
int checkBit(int num, int pos) {
    return (num & (1 << pos))!= 0;
}

int main() {
    int num = 0b10101010; // Binary number: 170
    int pos = 3; // Position to set, clear or toggle bit

    printf("Original number: %d (binary: %b)\n", num, num);

    // Set a bit at position 3
    setBit(&num, pos);
    printf("Set bit at position %d: %d (binary: %b)\n", pos, num, num);

    // Clear a bit at position 3
    clearBit(&num, pos);
    printf("Cleared bit at position %d: %d (binary: %b)\n", pos, num, num);

    // Toggle a bit at position 3
    toggleBit(&num, pos);
    printf("Toggled bit at position %d: %d (binary: %b)\n", pos, num, num);

    // Check if a bit is set at position 3
    if (checkBit(num, pos)) {
        printf("Bit at position %d is set\n", pos);
    } else {
        printf("Bit at position %d is not set\n", pos);
    }

    return 0;
}