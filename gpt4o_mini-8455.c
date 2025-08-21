//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 32

void displayBits(unsigned int num) {
    for (int i = MAX_SIZE - 1; i >= 0; i--) {
        if (num & (1u << i)) {
            printf("1");
        } else {
            printf("0");
        }
    }
    printf("\n");
}

unsigned int setBit(unsigned int num, int bitPosition) {
    return num | (1u << bitPosition);
}

unsigned int clearBit(unsigned int num, int bitPosition) {
    return num & ~(1u << bitPosition);
}

unsigned int toggleBit(unsigned int num, int bitPosition) {
    return num ^ (1u << bitPosition);
}

int isBitSet(unsigned int num, int bitPosition) {
    return (num & (1u << bitPosition)) != 0;
}

void demonstrateBitwiseOperations() {
    unsigned int number = 0b01010101; // initial number in binary
    printf("Initial number: ");
    displayBits(number);
    
    // Setting a bit
    number = setBit(number, 3);
    printf("After setting bit 3: ");
    displayBits(number);
    
    // Clearing a bit
    number = clearBit(number, 6);
    printf("After clearing bit 6: ");
    displayBits(number);
    
    // Toggling a bit
    number = toggleBit(number, 1);
    printf("After toggling bit 1: ");
    displayBits(number);
    
    // Checking if a bit is set
    for (int i = 0; i < MAX_SIZE; i++) {
        if (isBitSet(number, i)) {
            printf("Bit %d is set\n", i);
        } else {
            printf("Bit %d is not set\n", i);
        }
    }
}

int main() {
    printf("Bitwise Operations Demonstration\n");
    printf("-------------------------------\n");
    
    demonstrateBitwiseOperations();
    
    return 0;
}