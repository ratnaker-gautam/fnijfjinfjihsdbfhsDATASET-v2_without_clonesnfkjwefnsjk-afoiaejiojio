//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: lively
#include <stdio.h>
#include <stdint.h>

void printBinary(uint32_t num);
void setBit(uint32_t *num, int bit);
void clearBit(uint32_t *num, int bit);
void toggleBit(uint32_t *num, int bit);
int checkBit(uint32_t num, int bit);

int main() {
    uint32_t number = 0; // Start with 0, let's see where this takes us!

    printf("Welcome to the Bitwise Operations Playground!\n");
    printf("===========================================\n");

    // Display initial number in binary
    printf("Initial number: %u\n", number);
    printf("In binary: ");
    printBinary(number);
    printf("\n");

    // Setting bits
    for (int i = 0; i < 5; i++) {
        printf("Setting bit %d...\n", i);
        setBit(&number, i);
        printf("Current number: %u\n", number);
        printf("In binary: ");
        printBinary(number);
        printf("\n");
    }

    // Clearing bits
    for (int i = 0; i < 3; i++) {
        printf("Clearing bit %d...\n", i);
        clearBit(&number, i);
        printf("Current number: %u\n", number);
        printf("In binary: ");
        printBinary(number);
        printf("\n");
    }

    // Toggling bits
    for (int i = 1; i < 5; i += 2) {
        printf("Toggling bit %d...\n", i);
        toggleBit(&number, i);
        printf("Current number: %u\n", number);
        printf("In binary: ");
        printBinary(number);
        printf("\n");
    }

    // Checking bits
    for (int i = 0; i < 5; i++) {
        printf("Checking bit %d: ", i);
        if (checkBit(number, i)) {
            printf("Bit %d is SET!\n", i);
        } else {
            printf("Bit %d is NOT SET!\n", i);
        }
    }

    printf("===========================================\n");
    printf("Thank you for visiting the Bitwise Operations Playground!\n");
    return 0;
}

void printBinary(uint32_t num) {
    for (int i = sizeof(num) * 8 - 1; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
}

void setBit(uint32_t *num, int bit) {
    *num |= (1 << bit);
}

void clearBit(uint32_t *num, int bit) {
    *num &= ~(1 << bit);
}

void toggleBit(uint32_t *num, int bit) {
    *num ^= (1 << bit);
}

int checkBit(uint32_t num, int bit) {
    return (num >> bit) & 1;
}